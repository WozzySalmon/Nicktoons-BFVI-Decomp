// The game's progress.
#include <new>
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/GUICommon.h"
#include "toshi/T2Locale.h"
#include "toshi/TStringManager.h"
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "game/AAutosaveWaitState.h"
#include "game/ABaseEntity.h"
#include "game/AEndLevelMenuState.h"
#include "game/AEndLevelSaveState.h"
#include "game/AEndLevelWaitState.h"
#include "game/AFlythroughState.h"
#include "game/AGameCamera.h"
#include "game/AInGamePopUpState.h"
#include "game/AInGameState.h"
#include "game/ALoadLevelState.h"
#include "game/AMovieState.h"
#include "game/APickupManager.h"
#include "game/APlayerEntity.h"
#include "game/ASimpleVOManager.h"
#include "game/ASoundManager.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AMenuBackground.h"
#include "game/ALoadingText.h"
#include "game/AGameEventManager.h"
#include "game/APlayer.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AMenuVortex.h"
#include "game/APlayerManager.h"
#include "toshi/T2GUI.h"
#include "toshi/TResetMonitor.h"
#include "game/ATerrainInterface.h"
#include "game/AGameStateController.h"
#include "toshi/T2GlobalAllocator.h"

void MovePlayersTo(const TVector4 &a_rcPosition);

extern T2MemoryAllocator g_aPoolAllocators[2];

template <> void T2Vector<TINT, 11>::PushBack(const TINT &a_rItem);

// How often the players lost (at most 4), kept for each level.
extern TINT g_iNumLosses;

struct ActionName {
    const TCHAR *m_szName;
    TINT m_iAction;
};

extern const ActionName g_aActionNames[] = {
    { "NOT_SET", AGameEventManager::ACTION_NotSet },
    { "PLAY_MOVIE", AGameEventManager::ACTION_PlayMovie },
    { "GREYBOX_FLYTHROUGH", AGameEventManager::ACTION_GreyboxFlythrough },
    { "LOAD_LEVEL", AGameEventManager::ACTION_LoadLevel },
    { "END_LEVEL", AGameEventManager::ACTION_EndLevel },
    { "SPAWN_ENEMIES", AGameEventManager::ACTION_SpawnEnemies },
    { "PUZZLE_START", AGameEventManager::ACTION_PuzzleStart },
    { "QUICK_SAVE", AGameEventManager::ACTION_QuickSave },
    { "HUB_LOAD", AGameEventManager::ACTION_HubLoad },
    { "POPUP_SCREEN", AGameEventManager::ACTION_PopupScreen },
    { "PLAY_VO", AGameEventManager::ACTION_PlayVO }
};

// A removed function.
static TSTRIPPED const TCHAR *GetActionName(TINT a_iAction) { return g_aActionNames[a_iAction].m_szName; }

inline void AGameEventManager::LevelFlags::Set(TUINT32 a_uiFlags) { m_uiFlags |= a_uiFlags; }
inline void AGameEventManager::LevelFlags::Clear(TUINT32 a_uiFlags) { m_uiFlags &= ~a_uiFlags; }
inline TBOOL AGameEventManager::LevelFlags::IsSet(TUINT32 a_uiFlags) const { return (m_uiFlags & a_uiFlags) ? TTRUE : TFALSE; }

inline void AGameEventManager::DeleteLoadingText()
{
    if (m_pLoadingText) {
        m_pLoadingText->RemoveSelf();
        delete m_pLoadingText;
        m_pLoadingText = TNULL;
    }
}

AGameEventManager *AGameEventManager::ms_pSingleton = TNULL;

void AGameEventManager::SubQuestData::Reset()
{
    for (TINT i = 0; i < m_iNumSubQuests; i++)
        m_pSubQuests[i].Reset();
}

void AGameEventManager::SubQuestData::ClearEntities()
{
    for (TINT i = 0; i < m_iNumSubQuests; i++)
        m_pSubQuests[i].ClearEntities();
}

void AGameEventManager::SubQuest::Reset()
{
    for (TINT i = 0; i < m_iNumEvents; i++) {
        m_pEvents[i].m_bDone = TFALSE;
        m_pEvents[i].m_pEntity = TNULL;
    }
}

void AGameEventManager::SubQuest::ClearEntities()
{
    for (TINT i = 0; i < m_iNumEvents; i++)
        m_pEvents[i].m_pEntity = TNULL;
}

AGameEventManager::AGameEventManager()
    : m_pGameData(TNULL), m_pLevelData(TNULL), m_pBonusTRB(TNULL), m_pBonusData(TNULL), m_iLevel(-1), m_bQuiet(TFALSE),
      m_iUnused3E0(0), m_iContinuing(0), m_iSecretBonus(0), m_iInLevel(0), m_pLoadingText(TNULL), m_bShowLoading(TFALSE), m_iOldGroups(0)
{
    Load();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Game);
}

AGameEventManager::~AGameEventManager()
{
    Free();
    FreeLevel();
    m_oLevelNames.Destroy();
    m_oSubQuestNames.Destroy();
    DeleteLoadingText();
}

void AGameEventManager::Update(TFLOAT a_fDeltaTime)
{
    if (m_iPaused != 0)
        return;
    ShowOnlyLoading();
    if (m_strNextEvent.Length() <= 0)
        return;
    if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass)) {
        DoEvent(m_strNextEvent, TFALSE);
        m_strNextEvent = "";
    }
}

// Whether the file could be loaded. An inline: comparing its result with TTRUE
// is what keeps the first load's 0 out of Load's second TNULL.
static inline TBOOL LoadTRB(TTRB &a_rTRB, const TCHAR *a_szFileName)
{
    return a_rTRB.Load(a_szFileName, 0) == TTRB::ERROR_OK;
}

void AGameEventManager::Load()
{
    if (LoadTRB(m_oGameTRB, "Data/GEMData/LevelData.trb") != TTRUE) {
        delete m_pGameData;
        m_pGameData = TNULL;
        return;
    }
    m_pGameData = (GameData *)m_oGameTRB.GetSymbolAddress("GameData");
    if (LoadTRB(m_oSubQuestTRB, "Data/GEMData/SubQuestData.trb") != TTRUE) {
        delete m_pSubQuestData;
        m_pSubQuestData = TNULL;
        return;
    }
    m_pSubQuestData = (SubQuestData *)m_oSubQuestTRB.GetSymbolAddress("GameSubQuestData");

    TString8 strBonusData("data/GEMData/GEMBonusData.trb");
    m_pBonusTRB = new TTRB();
    if (LoadTRB(*m_pBonusTRB, strBonusData.GetBuffer()) != TTRUE)
        return;
    m_pBonusData = (BonusData *)m_pBonusTRB->GetSymbolAddress("Main");
    CreateNameTables();
}

void AGameEventManager::Free()
{
    m_pGameData = TNULL;
    m_oGameTRB.Close();
    m_pSubQuestData = TNULL;
    m_oSubQuestTRB.Close();
    delete m_pBonusTRB;
    m_pBonusTRB = TNULL;
    m_iLevel = -1;
    m_pBonusData = TNULL;
}

// The level's data is in the first pool.
static void *AllocLevelData(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData)
{
    return g_aPoolAllocators[0].Malloc(a_uiSize, a_iAlignment);
}

static void FreeLevelData(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnused, void *a_pUserData)
{
    g_aPoolAllocators[0].Free(a_pMem);
}

void AGameEventManager::LoadLevel(const TString8 &a_rcLevel)
{
    TResetMonitor::ms_pSingleton->ExitOnReset(1);
    FreeLevel();
    m_pSubQuestData->ClearEntities();

    TString8 strFile("data/GEMData/");
    strFile.Concat(a_rcLevel);
    strFile.Concat(".trb");
    m_oLevelTRB.SetMemoryFunctions(AllocLevelData, FreeLevelData, TNULL);
    if (m_oLevelTRB.Load(strFile, 0) != TTRB::ERROR_OK) {
        delete m_pLevelData;
        m_pLevelData = TNULL;
        return;
    }
    TResetMonitor::ms_pSingleton->ExitOnReset(1);
    m_pLevelData = (LevelData *)m_oLevelTRB.GetSymbolAddress("LevelData");
    m_iLevel = GetLevelIndex(a_rcLevel);
    Level &rLevel = m_pGameData->m_pLevels[m_iLevel];
    for (TINT i = 0; i < m_pGameData->m_iNumLevels; i++)
        m_pGameData->m_pLevels[i].m_oFlags.Clear(LevelFlags::FLAG_Finished);
    rLevel.m_oFlags.Set(LevelFlags::FLAG_Current);
    SaveLevel(m_iLevel, TNULL, TTRUE, TFALSE);
    TResetMonitor::ms_pSingleton->ExitOnReset(1);
}

void AGameEventManager::FreeLevel()
{
    m_pLevelData = TNULL;
    m_oLevelTRB.Close();
}

void AGameEventManager::LeaveLevel()
{
    m_oSaved.Clear();
    m_iLevel = -1;
    FreeLevel();
    for (TINT i = 0; i < m_pGameData->m_iNumLevels; i++)
        m_pGameData->m_pLevels[i].m_oFlags.Clear(LevelFlags::FLAG_Finished);
}

void AGameEventManager::ClearSaved()
{
    m_oSaved.Clear();
}

void AGameEventManager::Reset()
{
    for (TINT i = 0; i < m_pGameData->m_iNumLevels; i++) {
        m_pGameData->m_pLevels[i].m_oFlags.Clear(LevelFlags::FLAG_Done);
        m_pGameData->m_pLevels[i].m_oFlags.Clear(LevelFlags::FLAG_Finished);
        m_pGameData->m_pLevels[i].m_oFlags.Clear(LevelFlags::FLAG_Current);
    }
    m_pSubQuestData->Reset();
    m_iLevel = -1;
}

void AGameEventManager::SetEventEntity(const TCHAR *a_szEvent, ABaseEntity *a_pEntity)
{
    TString8 strName(a_szEvent);
    TINT iId = SplitEventName(strName);
    if (m_iLevel > -1) {
        if (strName.CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName) == 0) {
            for (TINT i = 0; i < m_pLevelData->m_iNumEvents; i++) {
                Event &rEvent = m_pLevelData->m_pEvents[i];
                if (rEvent.m_iId == iId)
                    rEvent.m_pEntity = a_pEntity;
            }
        } else if (strName.CompareNoCase("ITEM") == 0) {
            TINT iSubQuest = GetSubQuestIndex(TString8("ITEM"));
            SubQuest &rSubQuest = m_pSubQuestData->m_pSubQuests[iSubQuest];
            for (TINT i = 0; i < rSubQuest.m_iNumEvents; i++) {
                Event &rEvent = rSubQuest.m_pEvents[i];
                if (rEvent.m_iId == iId)
                    rEvent.m_pEntity = a_pEntity;
            }
        }
    }
}

// Only a loop is left of what it did (a print?).
void AGameEventManager::WalkEvents()
{
    const TCHAR *szLevel = GetCurrentLevelName();
    if (IsInBaseCamp() || IsSubQuest(TString8(szLevel)) || !m_pLevelData)
        return;
    for (TINT i = 2; i < m_pLevelData->m_iNumEvents - 2; i++) {
        Event &rEvent = m_pLevelData->m_pEvents[i];
    }
}

void AGameEventManager::DoNextEvent()
{
    if (m_iLevel > -1 && m_pLevelData->m_iCurrent > -1 && m_pLevelData->m_iCurrent < m_pLevelData->m_iNumEvents - 1) {
        Event *pEvent = &m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent];
        if (pEvent->m_iAction != ACTION_PlayMovie)
            SetEventDone(pEvent);
        // The next one.
        pEvent = &m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent + 1];
        if (pEvent) {
            TString8 strNext;
            if (m_pLevelData->m_iCurrent < m_pLevelData->m_iNumEvents - 1)
                strNext.Format("%s-%s", m_pGameData->m_pLevels[m_iLevel].m_szName, FormatEventId(pEvent->m_iId).m_pBuffer);
            else
                strNext = "";
            if (m_pLevelData->m_iCurrent < m_pLevelData->m_iNumEvents - 1)
                DoEvent(strNext, TFALSE);
            if (m_pLevelData->m_iCurrent < m_pLevelData->m_iNumEvents - 2)
                MoveToEntity(m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent].m_pEntity);
        }
    }
}

void AGameEventManager::GoToLevel(TString8 &a_rLevel, TBOOL a_bQuiet)
{
    ReplaceBaseCampName(a_rLevel);
    if (ATerrainInterface::ms_pSingleton->IsLoaded() == 0) {
        AEndLevelWaitState *pState = new (g_apPoolBlocks[0]) AEndLevelWaitState();
        pState->SetAction(AEndLevelWaitState::ACTION_EnterLevel);
        pState->SetLevel(a_rLevel.m_pBuffer, a_bQuiet);
        AGameStateController::ms_pSingleton->PushState(pState);
    } else {
        EnterLevel(a_rLevel.m_pBuffer, a_bQuiet);
    }
}

TBOOL AGameEventManager::DoLastEvent()
{
    Event *pEvent = GetCurrentEvent();
    if (pEvent) {
        TString8 strLevel(pEvent->m_szArgument);
        if (pEvent->m_iAction == ACTION_LoadLevel) {
            AGameState *pState = new (g_apPoolBlocks[0]) ALoadLevelState(strLevel);
            AGameStateController::ms_pSingleton->PushState(pState);
            return TTRUE;
        }
        if (pEvent->m_iAction == ACTION_EndLevel) {
            if (strLevel.Length() > 0) {
                GoToLevel(strLevel, TFALSE);
                return TTRUE;
            }
            AMainMenuState *pState = new (g_apPoolBlocks[0]) AMainMenuState();
            pState->Enter(MENU_Main);
        }
    }
    LeaveLevel();
    return TFALSE;
}

void AGameEventManager::StartLevel()
{
    if (m_pLevelData->m_pEvents[1].m_iAction == ACTION_PlayMovie) {
        DoNextEvent();
    } else {
        AGameState *pState = new (g_apPoolBlocks[0]) AInGameState();
        AGameStateController::ms_pSingleton->PushState(pState);
        DoNextEvent();
    }
}

void AGameEventManager::SkipToEvent(TINT a_iAction)
{
    if (m_iLevel > -1 && m_pLevelData->m_iCurrent < m_pLevelData->m_iNumEvents - 2) {
        TINT iLast = 0;
        for (TINT i = m_pLevelData->m_iCurrent + 1; i < m_pLevelData->m_iNumEvents - 1; i++) {
            if (m_pLevelData->m_pEvents[i].m_pEntity)
                iLast = i;
            if (m_pLevelData->m_pEvents[i].m_iAction == a_iAction)
                break;
        }
        SetEventDone(&m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent]);
        for (TINT i = m_pLevelData->m_iCurrent + 1; i < m_pLevelData->m_iNumEvents - 1; i++) {
            if (m_pLevelData->m_pEvents[i].m_iAction == a_iAction || i == m_pLevelData->m_iNumEvents - 2) {
                TString8 strEvent;
                strEvent.Format("%s-%s", m_pGameData->m_pLevels[m_iLevel].m_szName, FormatEventId(m_pLevelData->m_pEvents[i].m_iId).m_pBuffer);
                DoEvent(strEvent, TFALSE);
                break;
            }
            m_pLevelData->m_iCurrent = i;
            SetEventDone(&m_pLevelData->m_pEvents[i]);
        }
        MoveToEntity(m_pLevelData->m_pEvents[iLast].m_pEntity);
    }
}

void AGameEventManager::SkipToEndLevel()
{
    for (TINT i = m_pLevelData->m_iCurrent + 1; i < m_pLevelData->m_iNumEvents; i++) {
        if (m_pLevelData->m_pEvents[i].m_iAction == ACTION_EndLevel) {
            TString8 strEvent;
            strEvent.Format("%s-%s", m_pGameData->m_pLevels[m_iLevel].m_szName, FormatEventId(m_pLevelData->m_pEvents[i].m_iId).m_pBuffer);
            DoEvent(strEvent, TFALSE);
            break;
        }
        SetEventDone(&m_pLevelData->m_pEvents[i]);
    }
}

void AGameEventManager::SetFinished(LevelFlags &a_rFlags)
{
    a_rFlags.Set(LevelFlags::FLAG_Finished | LevelFlags::FLAG_Done);
    a_rFlags.Clear(LevelFlags::FLAG_Current);
}

void AGameEventManager::OnEventStarted(Event *a_pEvent)
{
    if (a_pEvent->m_pEntity && a_pEvent->m_iAction != ACTION_EndLevel) {
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EventStarted, TNULL);
        a_pEvent->m_pEntity->HandleEntityIO(TNULL, oPacket);
    }
}

void AGameEventManager::SetEventDone(Event *a_pEvent)
{
    a_pEvent->m_bDone = TTRUE;
    if (a_pEvent->m_pEntity) {
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_EventDone, TNULL);
        a_pEvent->m_pEntity->HandleEntityIO(TNULL, oPacket);
    }
}

void AGameEventManager::SetEventNotDone(Event *a_pEvent)
{
    a_pEvent->m_bDone = TFALSE;
    if (a_pEvent->m_pEntity) {
        AEntityIOPacket oPacket(AEntityIOPacket::MESSAGE_Reset, TNULL);
        a_pEvent->m_pEntity->HandleEntityIO(TNULL, oPacket);
    }
}

TINT AGameEventManager::GetEventIndex(TINT a_iId)
{
    if (m_iLevel < 0)
        return -1;
    for (TINT i = 0; m_pLevelData->m_iNumEvents > 0; i++) {
        if (m_pLevelData->m_pEvents[i].m_iId == a_iId)
            return i;
    }
    return -1;
}

const TCHAR *AGameEventManager::GetCurrentLevelName()
{
    return m_pGameData->m_pLevels[m_iLevel].m_szName;
}

const TCHAR *AGameEventManager::GetLevelFile(TINT a_iLevel)
{
    return m_pGameData->m_pLevels[a_iLevel].m_szName;
}

// Removed functions: only their strings and a number are left.
static TSTRIPPED TBOOL AGameEventManager_Stripped(const TString8 &a_rcName)
{
    return a_rcName.Find("-") > 0 || a_rcName == "HUB1" || a_rcName == "HUB2" || a_rcName == "HUB3";
}
static TSTRIPPED TFLOAT AGameEventManager_Stripped0() { return 0.0f; }

const TWCHAR *AGameEventManager::GetLevelName(TINT a_iLevel)
{
    switch (a_iLevel) {
    case LEVEL_A1L1:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A1L1);
    case LEVEL_A1L2:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A1L2);
    case LEVEL_A1L3:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A1L3);
    case LEVEL_A1L4:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A1L4);
    case LEVEL_A1L5:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A1L5);
    case LEVEL_A2L1:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A2L1);
    case LEVEL_A2L2:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A2L2);
    case LEVEL_A2L4:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A2L4);
    case LEVEL_A3L2:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A3L2);
    case LEVEL_A3L3:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_A3L3);
    case LEVEL_BaseCamp1:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_HUB);
    case LEVEL_BaseCamp2:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_HUB);
    case LEVEL_BaseCamp3:
        return T2Locale::ms_pSingleton->GetString(ALocaleString::LevelName_HUB);
    }
    return TS16_LITERAL("\000");
}

TBOOL AGameEventManager::IsSubQuest(const TString8 &a_rcName)
{
    if (!m_pSubQuestData)
        return TFALSE;
    return GetSubQuestIndex(a_rcName) != -1 ? TTRUE : TFALSE;
}

TBOOL AGameEventManager::DoSubQuestEvent(const TString8 &a_rcSubQuest, TINT a_iEvent)
{
    TINT iSubQuest = GetSubQuestIndex(a_rcSubQuest);
    if (iSubQuest != -1) {
        SubQuest &rSubQuest = m_pSubQuestData->m_pSubQuests[iSubQuest];
        for (TINT i = 0; i < rSubQuest.m_iNumEvents; i++) {
            if (rSubQuest.m_pEvents[i].m_iId == a_iEvent) {
                Event *pEvent = &rSubQuest.m_pEvents[i];
                if (pEvent->m_bDone)
                    return TFALSE;
                pEvent = &rSubQuest.m_pEvents[i];
                pEvent->m_bDone = TTRUE;
                UpdateBonusLevels();
                StartEvent(pEvent);
                OnEventStarted(pEvent);
                return TTRUE;
            }
        }
    }
    return TFALSE;
}

TBOOL AGameEventManager::HasLevelFlags(const TString8 &a_rcLevel, TUINT32 a_uiFlags)
{
    TINT iSubQuest = GetSubQuestIndex(a_rcLevel);
    TINT iLevel = GetLevelIndex(a_rcLevel);
    if (iSubQuest != -1)
        return m_pSubQuestData->m_pSubQuests[iSubQuest].m_pLevel->m_oFlags.IsSet(a_uiFlags);
    if (iLevel != -1)
        return m_pGameData->m_pLevels[iLevel].m_oFlags.IsSet(a_uiFlags);
    return TFALSE;
}

TBOOL AGameEventManager::IsLevelOpen(const TString8 &a_rcLevel)
{
    TINT iSubQuest = GetSubQuestIndex(a_rcLevel);
    Level *pLevel = TNULL;
    TINT iLevel = GetLevelIndex(a_rcLevel);
    if (iSubQuest != -1)
        pLevel = m_pSubQuestData->m_pSubQuests[iSubQuest].m_pLevel;
    else if (iLevel != -1)
        pLevel = &m_pGameData->m_pLevels[iLevel];
    TINT iNumRequired = pLevel->m_iNumRequired;
    for (TINT i = 0; i < iNumRequired; i++) {
        if (!IsLevelDone(TString8(pLevel->m_aszRequired[i])))
            return TFALSE;
    }
    return TTRUE;
}

void AGameEventManager::MoveToEntity(ABaseEntity *a_pEntity)
{
    if (a_pEntity)
        MoveTo(a_pEntity->GetPosition());
}

void AGameEventManager::MoveTo(const TVector4 &a_rcPosition)
{
    if (!IsInBaseCamp()) {
        MovePlayersTo(a_rcPosition);
        if (TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsA(&AGameCamera::ms_oClass))
            ((AGameCamera *)TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera())->m_bReset = TTRUE;
    }
}

TString8 AGameEventManager::FormatEventId(TINT a_iId)
{
    TString8 strId("");
    if (a_iId <= 99)
        strId.Concat("0");
    if (a_iId <= 9)
        strId.Concat("0");
    TString8 strNumber;
    strNumber.Format("%d", a_iId);
    strId.Concat(strNumber);
    return strId;
}

TINT AGameEventManager::SplitEventName(TString8 &a_rName)
{
    TINT iLength = a_rName.Length();
    TString8 strName(a_rName);
    TString8 strId(a_rName);
    strName.Truncate(iLength - 4);
    strId.Remove(0, iLength - 3);
    a_rName.Truncate(iLength - 4);
    return strId.ToInt();
}

TBOOL AGameEventManager::GoToBaseCamp()
{
    TString8 strEvent = GetCurrentEventName();
    IsInBaseCamp();
    GetLastBaseCamp();
    TString8 strLevel("BASE");
    GoToLevel(strLevel, TFALSE);
    return TTRUE;
}

TBOOL AGameEventManager::DoEvent(const TString8 &a_rcEvent, TBOOL a_bQuiet)
{
    TString8 strLevel(a_rcEvent);
    TBOOL bStart = TFALSE;
    TINT iId = SplitEventName(strLevel);
    m_bQuiet = a_bQuiet;
    if (strLevel.CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName) != 0 && !IsSubQuest(strLevel)) {
        GoToLevel(strLevel, a_bQuiet);
        return TTRUE;
    }
    if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AMovieState::ms_oClass) &&
        GetEventIndex(iId) != m_pLevelData->m_iNumEvents - 1) {
        m_strNextEvent = a_rcEvent;
        return TTRUE;
    }
    if (IsSubQuest(strLevel))
        return DoSubQuestEvent(strLevel, iId);

    if (m_iLevel > -1 && strLevel.CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName) == 0) {
        if (!HasLevelFlags(strLevel, LevelFlags::FLAG_Finished) && CanStartEvent(iId)) {
            m_pLevelData->m_iCurrent = GetEventIndex(iId);
            if (m_pLevelData->m_iCurrent == m_pLevelData->m_iNumEvents - 1)
                SetFinished(m_pGameData->m_pLevels[m_iLevel].m_oFlags);
            bStart = TTRUE;
        }
    } else if (IsLevelOpen(strLevel)) {
        if (m_iLevel < 0 || HasLevelFlags(TString8(m_pGameData->m_pLevels[m_iLevel].m_szName), LevelFlags::FLAG_Finished)) {
            LoadLevel(strLevel);
            if (m_pLevelData->m_pEvents[0].m_iId == iId) {
                m_pLevelData->m_iCurrent = 0;
                bStart = TTRUE;
            }
        }
    }
    if (bStart) {
        StartEvent(&m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent]);
        if (!m_bQuiet)
            OnEventStarted(&m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent]);
    }
    m_bQuiet = TFALSE;
    return bStart;
}

void AGameEventManager::EndInGame()
{
    ((AInGameState *)AGameStateController::ms_pSingleton->GetCurrentState())->m_bEnd = TTRUE;
    if (AAutosaveManager::ms_pSingleton->m_eState != AAutosaveManager::STATE_Idle)
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AAutosaveWaitState());
}

void AGameEventManager::StartEvent(Event *a_pEvent)
{
    TString8 strArgument(a_pEvent->m_szArgument);
    a_pEvent->m_bDone = TTRUE;
    switch (a_pEvent->m_iAction) {
    case ACTION_PlayMovie:
        if (IsLastEvent()) {
            if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass))
                EndInGame();
        } else {
            if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass) == TTRUE)
                g_oTheApp.SetPaused(TTRUE);
            m_strMovie1 = a_pEvent->m_szArgument;
            TINT iComma = m_strMovie1.Find(',', 0);
            AGameState *pNext = m_pLevelData->m_iCurrent == 1 ? new (g_apPoolBlocks[0]) AInGameState() : TNULL;
            if (iComma < 0) {
                AGameState *pState = new (g_apPoolBlocks[0]) AMovieState(m_strMovie1.m_pBuffer, TTRUE, TFALSE, pNext);
                AGameStateController::ms_pSingleton->PushState(pState);
            } else {
                m_strMovie2 = m_strMovie1;
                TINT iLength = m_strMovie1.Length() - iComma;
                m_strMovie1.Truncate(iLength - 1);
                m_strMovie2.Remove(0, iLength);
                static const TCHAR *s_aszMovies[2] = { m_strMovie1.m_pBuffer, m_strMovie2.m_pBuffer };
                AGameState *pState = new (g_apPoolBlocks[0]) AMovieState(s_aszMovies, 2, TTRUE, TFALSE, pNext);
                AGameStateController::ms_pSingleton->PushState(pState);
            }
        }
        break;
    case ACTION_LoadLevel:
        if (!ATerrainInterface::ms_pSingleton->IsLoaded()) {
            AEndLevelWaitState *pState = new (g_apPoolBlocks[0]) AEndLevelWaitState();
            pState->SetAction(AEndLevelWaitState::ACTION_LoadNextLevel);
            pState->SetNextLevel(a_pEvent, m_bQuiet);
            AGameStateController::ms_pSingleton->PushState(pState);
        } else {
            LoadNextLevel(a_pEvent, m_bQuiet);
        }
        break;
    case ACTION_EndLevel:
        if (!ATerrainInterface::ms_pSingleton->IsLoaded()) {
            AEndLevelWaitState *pState = new (g_apPoolBlocks[0]) AEndLevelWaitState();
            pState->SetAction(AEndLevelWaitState::ACTION_EndLevel);
            pState->SetEvent(a_pEvent);
            AGameStateController::ms_pSingleton->PushState(pState);
        } else {
            EndLevel(a_pEvent);
        }
        break;
    case ACTION_QuickSave:
        QuickSave();
        break;
    case ACTION_GreyboxFlythrough:
        if (strArgument.Length() > 0) {
            AGameState *pState = new (g_apPoolBlocks[0]) AFlythroughState(strArgument.m_pBuffer);
            AGameStateController::ms_pSingleton->PushState(pState);
        }
        break;
    case ACTION_PopupScreen: {
        AGameState *pState = new (g_apPoolBlocks[0]) AInGamePopUpState();
        AGameStateController::ms_pSingleton->PushState(pState);
    }
    // It goes on with the next one.
    case ACTION_PlayVO: {
        ASoundData *pSounds = GetSoundData();
        TINT iSound = pSounds->FindSound(strArgument);
        pSounds->GetCategory(iSound);
        ASimpleVOManager::ms_pSingleton->Play(iSound);
        break;
    }
    case ACTION_NotSet:
    case ACTION_SpawnEnemies:
    case ACTION_PuzzleStart:
    case ACTION_HubLoad:
        break;
    }
}

AGameEventManager::Event *AGameEventManager::GetCurrentEvent()
{
    if (m_iLevel >= 0)
        return &m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent];
    return TNULL;
}

void AGameEventManager::SetCurrentEvent(TINT a_iEvent)
{
    IsInBonusLevel();
    m_pLevelData->m_iCurrent = a_iEvent;
}

TString8 AGameEventManager::GetCurrentEventName()
{
    TString8 strName;
    if (m_iLevel >= 0) {
        Event &rEvent = m_pLevelData->m_pEvents[m_pLevelData->m_iCurrent];
        strName = m_pGameData->m_pLevels[m_iLevel].m_szName;
        strName.Concat("-");
        strName.Concat(FormatEventId(rEvent.m_iId));
    } else {
        strName = "N / A";
    }
    return strName;
}

TBOOL AGameEventManager::IsLastEvent()
{
    if (m_pLevelData) {
        if (m_pLevelData->m_iCurrent == 0 || m_pLevelData->m_iCurrent == 1)
            return TFALSE;
        if (m_pLevelData->m_iCurrent == m_pLevelData->m_iNumEvents - 2)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL AGameEventManager::PlayLastMovie()
{
    if (!IsInBaseCamp() && IsLastEvent()) {
        Event *pEvent = GetCurrentEvent();
        if (pEvent && pEvent->m_iAction == ACTION_PlayMovie) {
            TBOOL bCredits = TStringManager::String8CompareNoCase("A03L03Bossvortex_130", pEvent->m_szArgument) == 0;
            AGameState *pNext = TNULL;
            if (!bCredits)
                pNext = new (g_apPoolBlocks[0]) AEndLevelMenuState(TString8(GetCurrentLevelName()));
            AMovieState *pState = new (g_apPoolBlocks[0]) AMovieState(pEvent->m_szArgument, TTRUE, TFALSE, pNext);
            if (bCredits == TTRUE)
                pState->m_bCredits = TTRUE;
            AGameStateController::ms_pSingleton->PushState(pState);
            DoNextEvent();
            return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL AGameEventManager::IsInBaseCamp()
{
    if (m_pGameData && m_iLevel >= 0 &&
        (TStringManager::String8CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName, "HUB1") == 0 ||
         TStringManager::String8CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName, "HUB2") == 0 ||
         TStringManager::String8CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName, "HUB3") == 0))
        return TTRUE;
    return TFALSE;
}

void AGameEventManager::SetSecretBonus(TINT a_iSecretBonus) { m_iSecretBonus = a_iSecretBonus; }

TBOOL AGameEventManager::IsInSpecialLevel()
{
    TBOOL bResult = TFALSE;
    if (IsInBaseCamp() == TTRUE || IsInBonusLevel() == TTRUE || m_iLevel == 5)
        bResult = TTRUE;
    return bResult;
}

TINT AGameEventManager::GetSecretBonus() { return m_iSecretBonus; }

TBOOL AGameEventManager::IsInSecretBonusLevel()
{
    if (!m_pGameData || m_iLevel < 0)
        return TFALSE;
    return TStringManager::String8CompareNoCase(m_pGameData->m_pLevels[m_iLevel].m_szName, "BON9") == 0;
}

TBOOL AGameEventManager::IsInBonusLevel()
{
    if (m_pGameData && m_iLevel >= 0) {
        const TCHAR *szLevel = m_pGameData->m_pLevels[m_iLevel].m_szName;
        if (TStringManager::String8CompareNoCase(szLevel, "BON1") == 0 || TStringManager::String8CompareNoCase(szLevel, "BON2") == 0 ||
            TStringManager::String8CompareNoCase(szLevel, "BON3") == 0 || TStringManager::String8CompareNoCase(szLevel, "BON4") == 0 ||
            TStringManager::String8CompareNoCase(szLevel, "BON5") == 0 || TStringManager::String8CompareNoCase(szLevel, "BON6") == 0 ||
            TStringManager::String8CompareNoCase(szLevel, "BON7") == 0 || TStringManager::String8CompareNoCase(szLevel, "BON8") == 0 ||
            TStringManager::String8CompareNoCase(szLevel, "BON9") == 0)
            return TTRUE;
    }
    return TFALSE;
}

TBOOL AGameEventManager::IsBaseCamp(const TCHAR *a_szLevel)
{
    TBOOL bBaseCamp = TFALSE;
    if (TStringManager::String8CompareNoCase(a_szLevel, "HUB1") == 0 || TStringManager::String8CompareNoCase(a_szLevel, "HUB2") == 0 ||
        TStringManager::String8CompareNoCase(a_szLevel, "HUB3") == 0)
        bBaseCamp = TTRUE;
    return bBaseCamp;
}

TBOOL AGameEventManager::IsBaseCamp(TINT a_iLevel)
{
    return a_iLevel >= LEVEL_BaseCamp1 && a_iLevel <= LEVEL_BaseCamp3;
}

void AGameEventManager::RestoreAfterRestart()
{
    RestoreSaved();
}

TINT AGameEventManager::GetCurrentLevelNumber()
{
    if (m_iLevel < 0)
        return -1;
    return m_pGameData->m_pLevels[m_iLevel].m_iNumber;
}

TBOOL AGameEventManager::CanStartEvent(TINT a_iId)
{
    if (m_iLevel < 0)
        return TFALSE;
    TBOOL bPreviousDone = TTRUE;
    for (TINT i = 0; i < m_pLevelData->m_iNumEvents; i++) {
        if (m_pLevelData->m_pEvents[i].m_iId == a_iId) {
            if (!m_pLevelData->m_pEvents[i].m_bInOrder)
                return TTRUE;
            return bPreviousDone;
            break; // the loop is only compiled like the original's with it
        }
        bPreviousDone = m_pLevelData->m_pEvents[i].m_bDone == TTRUE;
    }
    return TFALSE;
}

void AGameEventManager::RestoreAfterLoad()
{
    RestoreSaved();
    m_iContinuing = 0;
}

void AGameEventManager::ContinueGame()
{
    m_iContinuing = 1;
    m_oSaved = *g_oTheApp.m_pCurrentGame;
    for (TINT i = 0; i < m_pGameData->m_iNumLevels; i++) {
        TUINT32 uiFlag = 1 << i;
        if (m_oSaved.m_iLevelsDone & uiFlag)
            m_pGameData->m_pLevels[i].m_oFlags.Set(LevelFlags::FLAG_Done);
        else
            m_pGameData->m_pLevels[i].m_oFlags.Clear(LevelFlags::FLAG_Done);
    }
    if (m_oSaved.m_iEvent > -1 && m_oSaved.m_iLevel > -1) {
        TString8 strEvent(m_pGameData->m_pLevels[m_oSaved.m_iLevel].m_szName);
        strEvent.Concat("-001");
        DoEvent(strEvent, TFALSE);
    }
    RestoreSubQuests();
}

void AGameEventManager::SaveNextLevel()
{
    Event *pEvent = GetCurrentEvent();
    if (pEvent->m_iAction == ACTION_LoadLevel || pEvent->m_iAction == ACTION_EndLevel) {
        TString8 strLevel(pEvent->m_szArgument);
        ReplaceBaseCampName(strLevel);
        TINT iLevel = GetLevelIndex(strLevel);
        if (iLevel != -1) {
            if (IsBaseCamp(iLevel) == TTRUE)
                SaveLevel(iLevel, TNULL, TTRUE, TFALSE);
            else
                SaveLevel(iLevel, TNULL, TFALSE, TFALSE);
        }
    }
}

void AGameEventManager::SaveLevel(TINT a_iLevel, ASavedGame *a_pGame, TBOOL a_bEvents, TBOOL a_bAlways)
{
    if (!a_pGame)
        a_pGame = &g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_oGame;
    if (a_iLevel != -1) {
        Level &rLevel = m_pGameData->m_pLevels[a_iLevel];
        TBOOL bNew = TTRUE;
        if (a_iLevel == a_pGame->m_iLevel)
            bNew = TFALSE;
        if (!ALoadLevelState::IsBonusLevel(TString8(rLevel.m_szFile))) {
            if (m_iLevel != -1) {
                TINT iLosses = g_iNumLosses;
                a_pGame->m_auiLosses[m_iLevel] = iLosses;
            }
            if (bNew == TTRUE || a_bAlways == TTRUE) {
                a_pGame->m_iEvent = 1;
                a_pGame->m_iLevel = a_iLevel;
                a_pGame->m_iEventsDone1 = 0;
                a_pGame->m_iEventsDone2 = 0;
                APickupManager::ms_pSingleton->SaveCounts(a_pGame);
                APickupManager::ms_pSingleton->SaveDemolitionCounts(a_pGame);
                m_oSaved = *a_pGame;
                a_pGame->m_iTerrainGroup = 0;
                ASavedGame *pCurrent = g_oTheApp.m_pCurrentGame;
                pCurrent->m_iEvent = 1;
                pCurrent->m_iLevel = a_iLevel;
                pCurrent->m_iEventsDone1 = 0;
                pCurrent->m_iEventsDone2 = 0;
                pCurrent->m_iTerrainGroup = 0;
            }
        }
        TBOOL bEvents = TFALSE;
        if (!bNew && a_bEvents)
            bEvents = TTRUE;
        SaveProgress(a_pGame, bEvents);
    }
}

void AGameEventManager::SaveProgress(AGameProgress *a_pGame, TBOOL a_bEvents)
{
    for (TINT i = 0; i < m_pGameData->m_iNumLevels; i++) {
        if (m_pGameData->m_pLevels[i].m_oFlags.IsSet(LevelFlags::FLAG_Done))
            a_pGame->m_iLevelsDone |= 1 << i;
    }
    if (m_pLevelData && a_bEvents == TTRUE) {
        for (TINT i = 0; i < m_pLevelData->m_iNumEvents; i++) {
            if (m_pLevelData->m_pEvents[i].m_bDone == TTRUE) {
                if (i < 32)
                    a_pGame->m_iEventsDone1 |= 1 << i;
                else
                    a_pGame->m_iEventsDone2 |= 1 << (i - 32);
            }
        }
    }
    SaveSubQuests(a_pGame);
}

void AGameEventManager::SaveSubQuests(AGameProgress *a_pGame)
{
    static const TCHAR *s_szSubQuest = "ITEM";
    if (!a_pGame)
        a_pGame = &g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_oGame;
    if (m_pSubQuestData) {
        TINT iSubQuest = GetSubQuestIndex(TString8(s_szSubQuest));
        SubQuest oSubQuest = m_pSubQuestData->m_pSubQuests[iSubQuest];
        for (TINT i = 0; i < oSubQuest.m_iNumEvents; i++) {
            Event oEvent = oSubQuest.m_pEvents[i];
            if (oEvent.m_bDone == TTRUE) {
                if (i < 32)
                    a_pGame->m_iSubQuestEvents1 |= 1 << i;
                else
                    a_pGame->m_iSubQuestEvents2 |= 1 << (i - 32);
            }
        }
    }
}

void AGameEventManager::QuickSave()
{
    TINT iEvent = m_pLevelData->m_iCurrent;
    m_oSaved.m_iLevel = m_iLevel;
    m_oSaved.m_iEvent = iEvent;
    m_oSaved.m_iLevelsDone = 0;
    m_oSaved.m_iEventsDone1 = 0;
    m_oSaved.m_iEventsDone2 = 0;
    m_oSaved.m_iSubQuestEvents1 = 0;
    m_oSaved.m_iSubQuestEvents2 = 0;
    SaveProgress(&m_oSaved, TTRUE);
    ASavedGame *pGame = g_oTheApp.m_pCurrentGame;
    static_cast<AGameProgress &>(*pGame) = m_oSaved;
    pGame->m_iTerrainGroup = ATerrainInterface::ms_pSingleton->m_iCurrentGroup;
    if (!IsInBonusLevel()) {
        TINT iLosses = g_iNumLosses;
        pGame->m_auiLosses[m_iLevel] = iLosses;
    }
    APickupManager::ms_pSingleton->SaveCounts(TNULL);
    APickupManager::ms_pSingleton->SaveDemolitionCounts(TNULL);
    AAutosaveManager::ms_pSingleton->Save();
}

void AGameEventManager::SaveAndAutosave()
{
    m_oSaved.m_iSubQuestEvents1 = 0;
    m_oSaved.m_iSubQuestEvents2 = 0;
    SaveSubQuests(&m_oSaved);
    static_cast<AGameProgress &>(*g_oTheApp.m_pCurrentGame) = m_oSaved;
    AAutosaveManager::ms_pSingleton->Save();
}

void AGameEventManager::RestoreSaved()
{
    if (m_oSaved.m_iEvent > -1 && m_oSaved.m_iLevel > -1) {
        for (TINT i = 0; i < m_pLevelData->m_iNumEvents; i++) {
            TINT iDone;
            if (i < 32)
                iDone = m_oSaved.m_iEventsDone1 & (1 << i);
            else
                iDone = m_oSaved.m_iEventsDone2 & (1 << (i - 32));
            if (iDone) {
                if (!m_pLevelData->m_pEvents[i].m_bDone)
                    SetEventDone(&m_pLevelData->m_pEvents[i]);
            } else {
                if (m_pLevelData->m_pEvents[i].m_bDone == TTRUE)
                    SetEventNotDone(&m_pLevelData->m_pEvents[i]);
            }
        }
        m_pLevelData->m_iCurrent = m_oSaved.m_iEvent;
        RestoreSubQuests();
        ABaseEntity *pEntity = m_pLevelData->m_pEvents[m_oSaved.m_iEvent].m_pEntity;
        if (pEntity)
            MoveToEntity(pEntity);
        else
            MoveToStart();
    } else if (m_iLevel > -1) {
        MoveToStart();
    }
}

void AGameEventManager::MoveToStart()
{
    APlayerManager::ms_pSingleton->TeleportToStart();
    if (TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsA(&AGameCamera::ms_oClass))
        ((AGameCamera *)TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera())->m_bReset = TTRUE;
}

const TVector4 &AGameEventManager::GetStartPosition()
{
    if (m_oSaved.m_iEvent > -1 && m_oSaved.m_iLevel > -1) {
        ABaseEntity *pEntity = m_pLevelData->m_pEvents[m_oSaved.m_iEvent].m_pEntity;
        if (pEntity)
            return pEntity->GetPosition();
        else
            return APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_pPlayer->m_vStartPosition;
    } else {
        if (m_iLevel > -1)
            return APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_pPlayer->m_vStartPosition;
        else
            return APlayerManager::ms_pSingleton->GetPlayerAt(0)->m_pPlayer->GetPosition();
    }
}

void AGameEventManager::RestoreSubQuests()
{
    static const TCHAR *s_szSubQuest = "ITEM";
    if (m_pSubQuestData) {
        TINT iSubQuest = GetSubQuestIndex(TString8(s_szSubQuest));
        SubQuest oSubQuest = m_pSubQuestData->m_pSubQuests[iSubQuest];
        for (TINT i = 0; i < oSubQuest.m_iNumEvents; i++) {
            TINT iDone;
            if (i < 32)
                iDone = m_oSaved.m_iSubQuestEvents1 & (1 << i);
            else
                iDone = m_oSaved.m_iSubQuestEvents2 & (1 << (i - 32));
            if (iDone) {
                if (!oSubQuest.m_pEvents[i].m_bDone)
                    SetEventDone(&oSubQuest.m_pEvents[i]);
            } else {
                if (oSubQuest.m_pEvents[i].m_bDone == TTRUE)
                    SetEventNotDone(&oSubQuest.m_pEvents[i]);
            }
        }
    }
}

TBOOL AGameEventManager::IsSubQuestDone(const TCHAR *a_szEvent)
{
    TString8 strName(a_szEvent);
    TINT iId = SplitEventName(strName);
    TINT iSubQuest = GetSubQuestIndex(strName);
    if (iSubQuest != -1) {
        SubQuest &rSubQuest = m_pSubQuestData->m_pSubQuests[iSubQuest];
        for (TINT i = 0; i < rSubQuest.m_iNumEvents; i++) {
            if (rSubQuest.m_pEvents[i].m_iId == iId)
                return rSubQuest.m_pEvents[i].m_bDone == TTRUE;
        }
    }
    return TFALSE;
}

static TBOOL CompareNames(void *a_pFirst, void *a_pSecond, TINT a_iSize);

void AGameEventManager::CreateNameTables()
{
    TINT iNumLevels = m_pGameData->m_iNumLevels;
    m_oLevelNames.Create(iNumLevels, MAX_NAME, iNumLevels, iNumLevels);
    m_oLevelNames.SetItemCompareFunction(CompareNames);
    for (TINT i = 0; i < iNumLevels; i++) {
        TCHAR szName[MAX_NAME];
        TStringManager::String8Copy(szName, m_pGameData->m_pLevels[i].m_szName, MAX_NAME);
        m_oLevelNames.Insert(szName);
    }

    TINT iNumSubQuests = m_pSubQuestData->m_iNumSubQuests;
    m_oSubQuestNames.Create(iNumSubQuests, MAX_NAME, iNumSubQuests, iNumSubQuests);
    m_oSubQuestNames.SetItemCompareFunction(CompareNames);
    for (TINT i = 0; i < iNumSubQuests; i++) {
        TCHAR szName[MAX_NAME];
        TStringManager::String8Copy(szName, m_pSubQuestData->m_pSubQuests[i].m_pLevel->m_szName, MAX_NAME);
        m_oSubQuestNames.Insert(szName);
    }
}

static TBOOL CompareNames(void *a_pFirst, void *a_pSecond, TINT a_iSize)
{
    return TStringManager::String8Compare((const TCHAR *)a_pFirst, (const TCHAR *)a_pSecond) == 0;
}

TINT AGameEventManager::GetSubQuestIndex(const TString8 &a_rcName)
{
    TCHAR szName[MAX_NAME];
    TStringManager::String8Copy(szName, a_rcName, MAX_NAME);
    THashTable::HashNode *pNode = m_oSubQuestNames.Find(szName);
    if (pNode)
        return pNode->iItemIndex;
    return -1;
}

TINT AGameEventManager::GetLevelIndex(const TString8 &a_rcLevel)
{
    TCHAR szName[MAX_NAME];
    TStringManager::String8Copy(szName, a_rcLevel, MAX_NAME);
    THashTable::HashNode *pNode = m_oLevelNames.Find(szName);
    if (pNode)
        return pNode->iItemIndex;
    return -1;
}

void AGameEventManager::SetBaseCampsDone(TINT a_iLevel)
{
    if (IsRequired(a_iLevel, LEVEL_BaseCamp3, TTRUE) == TTRUE)
        m_pGameData->m_pLevels[LEVEL_BaseCamp3].m_oFlags.Set(LevelFlags::FLAG_Done);
    if (IsRequired(a_iLevel, LEVEL_BaseCamp2, TTRUE) == TTRUE)
        m_pGameData->m_pLevels[LEVEL_BaseCamp2].m_oFlags.Set(LevelFlags::FLAG_Done);
    if (IsRequired(a_iLevel, LEVEL_BaseCamp1, TTRUE) == TTRUE)
        m_pGameData->m_pLevels[LEVEL_BaseCamp1].m_oFlags.Set(LevelFlags::FLAG_Done);
}

void AGameEventManager::SetRequiredDone(const TString8 &a_rcLevel)
{
    TINT iSubQuest = GetSubQuestIndex(a_rcLevel);
    Level *pLevel = TNULL;
    TINT iLevel = GetLevelIndex(a_rcLevel);
    if (iSubQuest != -1)
        pLevel = m_pSubQuestData->m_pSubQuests[iSubQuest].m_pLevel;
    else if (iLevel != -1)
        pLevel = &m_pGameData->m_pLevels[iLevel];
    SetBaseCampsDone(iLevel);
    TINT iNumRequired = pLevel->m_iNumRequired;
    for (TINT i = 0; i < iNumRequired; i++)
        SetLevelDone(TString8(pLevel->m_aszRequired[i]));
}

void AGameEventManager::SetLevelDone(const TString8 &a_rcLevel)
{
    TINT iSubQuest = GetSubQuestIndex(a_rcLevel);
    Level *pLevel = TNULL;
    TINT iLevel = GetLevelIndex(a_rcLevel);
    if (iSubQuest != -1)
        pLevel = m_pSubQuestData->m_pSubQuests[iSubQuest].m_pLevel;
    else if (iLevel != -1)
        pLevel = &m_pGameData->m_pLevels[iLevel];
    pLevel->m_oFlags.Set(LevelFlags::FLAG_Done);
    TINT iNumRequired = pLevel->m_iNumRequired;
    for (TINT i = 0; i < iNumRequired; i++)
        SetLevelDone(TString8(pLevel->m_aszRequired[i]));
}

TBOOL AGameEventManager::IsRequired(TINT a_iLevel, TINT a_iRequired, TBOOL a_bBaseCamp)
{
    if (a_iLevel == a_iRequired)
        return TFALSE;
    if (a_iRequired == -1)
        return TTRUE;
    Level *pLevel;
    if (a_bBaseCamp == TTRUE && IsBaseCamp(a_iRequired) == TTRUE)
        pLevel = &m_pGameData->m_pLevels[a_iRequired];
    else
        pLevel = &m_pGameData->m_pLevels[a_iLevel];
    TINT iNumRequired = pLevel->m_iNumRequired;
    TBOOL bRequired = TFALSE;
    for (TINT i = 0; i < iNumRequired; i++) {
        TINT iLevel = GetLevelIndex(TString8(pLevel->m_aszRequired[i]));
        if (iLevel == a_iRequired)
            return TTRUE;
        if (a_bBaseCamp == TTRUE && IsBaseCamp(a_iRequired) == TTRUE)
            bRequired = bRequired || IsRequired(a_iLevel, iLevel, TFALSE);
        else
            bRequired = bRequired || IsRequired(iLevel, a_iRequired, TFALSE);
    }
    return bRequired;
}

TINT AGameEventManager::GetNumDone(const ASavedGame &a_rcGame)
{
    TINT iNumDone = 0;
    TINT iNumLevels = m_pGameData->m_iNumLevels - NUM_LEVELS_NOT_COUNTED;
    for (TINT i = 0; i < iNumLevels; i++) {
        TUINT32 uiFlag = 1 << i;
        if (a_rcGame.m_iLevelsDone & uiFlag)
            iNumDone++;
    }
    return iNumDone;
}

TINT AGameEventManager::GetNumFound(const ASavedGame &a_rcGame)
{
    TINT iNumFound = 0;
    for (TINT i = 0; i < 6; i++) {
        if (a_rcGame.m_aoBonusRecords[i].m_iFound)
            iNumFound++;
    }
    return iNumFound;
}

void AGameEventManager::UpdateBonusLevels()
{
    for (TINT i = 0; i < BonusData::NUM_LEVELS; i++) {
        if (IsBonusLevelOpen(i) == TTRUE) {
            ABonusLevelRecord &rBonus = g_oTheApp.m_pCurrentGame->m_aoBonusRecords[i];
            rBonus.m_iFound = TTRUE;
        }
    }
}

TBOOL AGameEventManager::IsBonusLevelOpen(TINT a_iLevel)
{
    TBOOL bOpen = TTRUE;
    for (TINT i = 0; i < BonusData::NUM_LEVELS; i++) {
        if (m_pBonusData->m_aLevels[i].m_iLevel == a_iLevel) {
            bOpen = bOpen && IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[0]);
            bOpen = bOpen && IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[1]);
            bOpen = bOpen && IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[2]);
            bOpen = bOpen && IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[3]);
            return bOpen;
        }
    }
    return TFALSE;
}

TINT AGameEventManager::GetBonusLevel(TINT a_iTrophy)
{
    for (TINT i = 0; i < BonusData::NUM_LEVELS; i++) {
        if (m_pBonusData->m_aLevels[i].m_iTrophy == a_iTrophy)
            return m_pBonusData->m_aLevels[i].m_iLevel;
    }
    return -1;
}

void AGameEventManager::GetFinds(const TString8 &a_rcLevel, Finds &a_rFinds)
{
    static const TCHAR *s_szSubQuest = "ITEM";
    TINT iSubQuest = GetSubQuestIndex(TString8(s_szSubQuest));
    TINT iNumEvents = m_pSubQuestData->m_pSubQuests[iSubQuest].m_iNumEvents;
    for (TINT i = 0; i < iNumEvents; i++) {
        if (a_rcLevel.Compare(m_pSubQuestData->m_pSubQuests[iSubQuest].m_pEvents[i].m_szArgument) == 0)
            a_rFinds.PushBack(m_pSubQuestData->m_pSubQuests[iSubQuest].m_pEvents[i].m_iId);
    }
}

TBOOL AGameEventManager::IsFound(TINT a_iFind)
{
    static const TCHAR *s_szSubQuest = "ITEM";
    TINT iSubQuest = GetSubQuestIndex(TString8(s_szSubQuest));
    TINT iNumEvents = m_pSubQuestData->m_pSubQuests[iSubQuest].m_iNumEvents;
    for (TINT i = 0; i < iNumEvents; i++) {
        if (m_pSubQuestData->m_pSubQuests[iSubQuest].m_pEvents[i].m_iId == a_iFind)
            return m_pSubQuestData->m_pSubQuests[iSubQuest].m_pEvents[i].m_bDone == TTRUE;
    }
    return TFALSE;
}

TINT AGameEventManager::FindBonusItem(const TCHAR *a_szName, TINT *a_piItem)
{
    *a_piItem = -1;
    for (TINT i = 0; i < BonusData::NUM_LEVELS; i++) {
        if (TStringManager::String8Compare(a_szName, m_pBonusData->m_aLevels[i].m_aszItems[0]) == 0) {
            *a_piItem = 0;
            return m_pBonusData->m_aLevels[i].m_iTrophy;
        }
        if (TStringManager::String8Compare(a_szName, m_pBonusData->m_aLevels[i].m_aszItems[1]) == 0) {
            *a_piItem = 1;
            return m_pBonusData->m_aLevels[i].m_iTrophy;
        }
        if (TStringManager::String8Compare(a_szName, m_pBonusData->m_aLevels[i].m_aszItems[2]) == 0) {
            *a_piItem = 2;
            return m_pBonusData->m_aLevels[i].m_iTrophy;
        }
        if (TStringManager::String8Compare(a_szName, m_pBonusData->m_aLevels[i].m_aszItems[3]) == 0) {
            *a_piItem = 3;
            return m_pBonusData->m_aLevels[i].m_iTrophy;
        }
    }
    return -1;
}

const TCHAR *AGameEventManager::GetBonusPicture(TINT a_iTrophy, TINT a_iItem, TBOOL *a_pbFound)
{
    for (TINT i = 0; i < BonusData::NUM_LEVELS; i++) {
        if (m_pBonusData->m_aLevels[i].m_iTrophy == a_iTrophy) {
            switch (a_iItem) {
            case 0:
                *a_pbFound = IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[0]);
                return m_pBonusData->m_aLevels[i].m_aszPictures[0];
            case 1:
                *a_pbFound = IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[1]);
                return m_pBonusData->m_aLevels[i].m_aszPictures[1];
            case 2:
                *a_pbFound = IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[2]);
                return m_pBonusData->m_aLevels[i].m_aszPictures[2];
            case 3:
                *a_pbFound = IsSubQuestDone(m_pBonusData->m_aLevels[i].m_aszItems[3]);
                return m_pBonusData->m_aLevels[i].m_aszPictures[3];
            }
        }
    }
    *a_pbFound = TFALSE;
    return TNULL;
}

// Removed functions: only their pointers to the sub quest's name are left.
static TSTRIPPED const TCHAR *AGameEventManager_Stripped1()
{
    static const TCHAR *s_szSubQuest = "ITEM";
    return s_szSubQuest;
}
static TSTRIPPED const TCHAR *AGameEventManager_Stripped2()
{
    static const TCHAR *s_szSubQuest = "ITEM";
    return s_szSubQuest;
}
static TSTRIPPED const TCHAR *AGameEventManager_Stripped3()
{
    static const TCHAR *s_szSubQuest = "ITEM";
    return s_szSubQuest;
}

void AGameEventManager::OnLevelInputStart()
{
    SetSecretBonus(IsInSecretBonusLevel());
    m_iInLevel = 1;
}

void AGameEventManager::OnLevelInputStop()
{
    SetSecretBonus(0);
    m_iInLevel = 0;
}

void AGameEventManager::ShowEndLevelSave()
{
    AEndLevelSaveState *pState = new (g_apPoolBlocks[0]) AEndLevelSaveState();
    pState->StartEndLevelSave();
    AGameStateController::ms_pSingleton->PushState(pState);
}

void AGameEventManager::EndLevel(Event *a_pEvent)
{
    if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass)) {
        TSingleton<AMenuBackground>::ms_pSingleton->SetShowEndLevel(1);
        EndInGame();
    }
    TString8 strLevel(a_pEvent->m_szArgument);
    SaveLevel(GetLevelIndex(strLevel), TNULL, TTRUE, TFALSE);
}

void AGameEventManager::EnterLevel(const TCHAR *a_szLevel, TBOOL a_bQuiet)
{
    TStringManager::String8Compare("", a_szLevel);
    if (IsLevelOpen(TString8(a_szLevel))) {
        if (IsBaseCamp(a_szLevel) == TTRUE)
            SetLevelDone(TString8(a_szLevel));
        LoadLevel(TString8(a_szLevel));
        Event *pEvents = m_pLevelData->m_pEvents;
        TString8 strLevel(a_szLevel);
        DoEvent(strLevel + "-" + FormatEventId(pEvents->m_iId), a_bQuiet);
    }
}

void AGameEventManager::LoadNextLevel(Event *a_pEvent, TBOOL a_bQuiet)
{
    if (a_bQuiet == TTRUE) {
        if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass)) {
            EndInGame();
            return;
        }
    }
    AGameState *pState = new (g_apPoolBlocks[0]) ALoadLevelState(a_pEvent->m_szArgument);
    AGameStateController::ms_pSingleton->PushState(pState);
}

TINT AGameEventManager::GetLastDoneLevel()
{
    TINT iNumLevels = m_pGameData->m_iNumLevels - NUM_LEVELS_NOT_COUNTED;
    TINT iLevel;
    for (iLevel = 0; iLevel < iNumLevels; iLevel++) {
        if (!m_pGameData->m_pLevels[iLevel].m_oFlags.IsSet(LevelFlags::FLAG_Done))
            break;
    }
    return iLevel - 1;
}

TINT AGameEventManager::GetLastBaseCamp()
{
    if (IsLevelOpen(TString8("HUB3")) == TTRUE)
        return LEVEL_BaseCamp3;
    else if (IsLevelOpen(TString8("HUB2")) == TTRUE)
        return LEVEL_BaseCamp2;
    else if (IsLevelOpen(TString8("HUB1")) == TTRUE)
        return LEVEL_BaseCamp1;
    return -1;
}

void AGameEventManager::ReplaceBaseCampName(TString8 &a_rLevel)
{
    if (TStringManager::String8Compare(a_rLevel.m_pBuffer, "BASE") == 0) {
        TINT iLevel = GetLastBaseCamp();
        if (iLevel == -1)
            iLevel = LEVEL_BaseCamp1;
        a_rLevel = GetLevelFile(iLevel);
    }
}

void AGameEventManager::CreateLoadingText()
{
    m_pLoadingText = new (g_apPoolBlocks[0]) ALoadingText();
    TFLOAT fWidth, fHeight;
    m_pLoadingText->GetDimensions(fWidth, fHeight);
    m_pLoadingText->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLELEFT);
    m_pLoadingText->SetTransform(-fWidth * 0.5f, 0.0f, 0.0f);
    m_pLoadingText->SetGroups(0x80);
}

void AGameEventManager::ShowLoading(TBOOL a_bShow)
{
    AMenuBackground *pBackground = TSingleton<AMenuBackground>::ms_pSingleton;
    if (a_bShow == TTRUE) {
        AMenuVortex::ms_pSingleton->m_bBehindWorld = TFALSE;
        AMenuVortex::ms_pSingleton->m_fAlpha = 1.0f;
        CreateLoadingText();
        pBackground->SetType(1);
        pBackground->Show();
        AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pLoadingText);
        m_iOldGroups = g_iRenderMask;
        SetRenderMask(0x80);
        m_bShowLoading = TTRUE;
    } else {
        if (m_bShowLoading == TTRUE) {
            SetRenderMask(m_iOldGroups);
            m_bShowLoading = TFALSE;
        }
        DeleteLoadingText();
    }
}

void AGameEventManager::ShowOnlyLoading()
{
    if (m_bShowLoading == TTRUE)
        SetRenderMask(0x80);
}

template <>
void T2Vector<TINT, 11>::PushBack(const TINT &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT AGameEventManager_Stripped4() { return -1.0f; }
