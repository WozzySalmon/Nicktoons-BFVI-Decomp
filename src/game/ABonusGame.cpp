// Unit 0x7F0AF39C-0x7F0B070C: ABonusGame, the bonus game.
#include <new>
#include "game/AApplication.h"
#include "game/AAssetStreaming.h"
#include "game/ABonusLevelFailMenuState.h"
#include "game/ABonusLevelPlayerReadyState.h"
#include "game/ABonusLevelResultsMenuState.h"
#include "game/ABonusLevelSucceedTimeMenuState.h"
#include "game/ACountdownState.h"
#include "game/AEntityComponents.h"
#include "game/AGameCamera.h"
#include "game/AInGameState.h"
#include "game/APlayerEntity.h"
#include "game/APropTurret.h"
#include "game/GUICommon.h"
#include "game/PoolBlocks.h"
#include "game/AVibrationManager.h"
#include "game/AMenuBackground.h"
#include "game/AFontManager.h"
#include "game/APlayerHud.h"
#include "game/AGameEventManager.h"
#include "game/ACharacterEffects.h"
#include "game/ASaveFile.h"
#include "game/ABonusGame.h"
#include "game/AEntityFactory.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"
#include "toshi/TMath.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"

void MovePlayersToEntity(ABaseEntity *a_pEntity);


ABonusGame *ABonusGame::ms_pSingleton = TNULL;
// Stops the time of a round.
static TBOOL s_bStopTime = TFALSE;

ABonusGame::ABonusGame()
    : m_pLoadJob(TNULL), m_pTRB(TNULL), m_pMain(TNULL), m_pLevel(TNULL), m_iRound(0), m_iFrames(0), m_bKeepRound(TFALSE), m_bRoundOver(TFALSE),
      m_iPlayer(0), m_fTime(0.0f), m_fTimeLimit(0.0f), m_iUnused4C(0), m_iNumKills(0), m_eState(STATE_None)
{
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);

    TStringManager::String16Copy(m_wszText1, TS16_LITERAL("\000"), -1);
    m_oText1.SetFont(g_pRekordFont, 0.0f);
    m_oText1.SetText(m_wszText1);
    m_oText1.SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPRIGHT);
    m_oText1.GetTransform().SetTranslation(0.0f, 20.0f);
    m_oText1.SetScale(1.0f);
    m_oText1.SetAlign(2);
    m_oText1.SetWidth(fWidth);
    m_oText1.SetHeight(fHeight);
    m_oText1.SetColour(0xffffffff);
    m_oText1.Show();

    TStringManager::String16Copy(m_wszText2, TS16_LITERAL("\000"), -1);
    m_oText2.SetFont(g_pRekordFont, 0.0f);
    m_oText2.SetText(m_wszText2);
    m_oText2.SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPRIGHT);
    m_oText2.GetTransform().SetTranslation(0.0f, 20.0f);
    m_oText2.SetScale(1.0f);
    m_oText2.SetAlign(2);
    m_oText2.SetWidth(fWidth);
    m_oText2.SetHeight(fHeight);
    m_oText2.SetColour(0xffffffff);
    m_oText2.Show();
}

ABonusGame::~ABonusGame() { Stop(); }

void ABonusGame::Load(const TCHAR *a_szPath)
{
    ATRBLoaderJob *pJob = static_cast<ATRBLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_TRB));
    m_pLoadJob = pJob;
    pJob->InitJob(new TTRB(), a_szPath);
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pLoadJob);
}

TBOOL ABonusGame::IsLoaded()
{
    if (m_pLoadJob && m_pLoadJob->IsFinished()) {
        m_pTRB = m_pLoadJob->GetTRB();
        m_pMain = static_cast<ABonusGameData *>(m_pTRB->GetSymbolAddress("Main"));
        if (!m_pMain)
            return TFALSE;
        AAssetStreaming::ms_pSingleton->FreeJob(m_pLoadJob);
        m_pLoadJob = TNULL;
        return TTRUE;
    }
    return TFALSE;
}

void ABonusGame::SetLevel(TINT a_iLevel)
{
    if (a_iLevel == -1 || m_pMain == TNULL) {
        m_pLevel = TNULL;
        return;
    }
    m_pLevel = &m_pMain->m_aRecords[a_iLevel];
    m_iBonusLevel = AGameEventManager::ms_pSingleton->m_iLevel - 13;
    if (m_iBonusLevel >= 0) {
        ABonusLevelRecord &rBest = g_oTheApp.m_pCurrentGame->m_aoBonusRecords[m_iBonusLevel];
        rBest.m_iFound = 1;
    }
}

void ABonusGame::Start(TBOOL a_bFirst)
{
    m_oTimer.Init();
    m_oTimes.Init();
    m_oTimer.SetGroups(1);
    m_oTimes.SetGroups(1);
    m_fTime = 0.0f;
    m_iUnused4C = 0;
    m_iNumKills = 0;
    m_bRoundOver = TFALSE;
    m_iPlayer = 0;
    if (a_bFirst == TTRUE && !m_bKeepRound) {
        m_iRound = 0;
        for (TINT i = 0; i < NUM_PLAYERS; i++)
            for (TINT j = 0; j < NUM_ROUNDS; j++)
                m_aafTimes[i][j] = -1.0f;
    }
    if (m_pLevel && m_pLevel->m_bBonusLevel) {
        AGameEventManager::ms_pSingleton->ClearSaved();
        if (a_bFirst == TTRUE && APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
            m_iPlayer = 1;
            ChangePlayer();
        }
        m_iPlayer = 0;
        ChangePlayer();
        if (a_bFirst == TTRUE && !m_bKeepRound) {
            m_iFrames = 0;
            m_eState = STATE_WaitFirst;
        } else if (m_bKeepRound == TTRUE) {
            m_eState = STATE_SkipToRound;
            m_bKeepRound = TFALSE;
        } else {
            m_eState = STATE_Wait;
            m_iFrames = 0;
        }
    } else {
        m_eState = STATE_None;
    }
}

void ABonusGame::AddTime(TFLOAT a_fTime) { m_fTimeLimit += a_fTime; }

void ABonusGame::Stop()
{
    m_oTimer.Deinit();
    m_oTimer.RemoveSelf();
    m_oTimes.RemoveSelf();
    m_oText1.RemoveSelf();
    m_oText2.RemoveSelf();
    m_eState = STATE_None;
    m_pMain = TNULL;
    m_pLevel = TNULL;
    delete m_pTRB;
    m_pTRB = TNULL;
    if (AVibrationManager::IsSingletonCreated())
        AVibrationManager::ms_pSingleton->m_iPlayers = 2;
}

void ABonusGame::Update(TFLOAT a_fDeltaTime)
{
    if (m_pLevel == TNULL || m_eState == STATE_None)
        return;
    switch (m_eState) {
    case STATE_WaitFirst:
        m_iFrames++;
        if (m_iFrames > 4) {
            m_eState = STATE_ChangePlayer;
            m_iFrames = 0;
        }
        break;
    case STATE_ChangePlayer:
        ChangePlayer();
        PushMenuState(new (g_apPoolBlocks[0]) ABonusLevelPlayerReadyState(m_iRound, m_iPlayer), 0x35);
        m_eState = STATE_WaitReady;
        break;
    case STATE_SkipToRound:
        for (TINT i = 0; i < m_iRound; i++)
            AGameEventManager::ms_pSingleton->SkipToEvent(6);
        m_eState = STATE_Wait;
        m_iFrames = 0;
        break;
    case STATE_Wait:
        m_iFrames++;
        if (m_iFrames > 4) {
            m_eState = STATE_Ready;
            m_iFrames = 0;
        }
        break;
    case STATE_Ready:
        PushMenuState(new (g_apPoolBlocks[0]) ABonusLevelPlayerReadyState(m_iRound, m_iPlayer), 0x35);
        m_eState = STATE_WaitReady;
        break;
    case STATE_WaitReady:
        if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass)) {
            m_eState = STATE_Countdown;
            AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) ACountdownState(3.0f));
        }
        break;
    case STATE_Countdown:
        if (!AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&ACountdownState::ms_oClass)) {
            AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
            m_oTimer.Update(m_pLevel->m_fTimeLimit, TTRUE, a_fDeltaTime, 15.0f);
            T2GUIElement *pRoot = AGUIManager::ms_pSingleton->GetSafeArea();
            if (m_iPlayer == 0) {
                m_oTimer.SetAnchors(T2GUIATTACHMENT_TOPRIGHT, T2GUIATTACHMENT_TOPRIGHT);
                m_oTimer.GetTransform().SetTranslation(-pData->m_vBonusTimer.x, pData->m_vBonusTimer.y);
            } else {
                m_oTimer.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
                m_oTimer.GetTransform().SetTranslation(pData->m_vBonusTimer.x, pData->m_vBonusTimer.y);
            }
            pRoot->AddChildTail(&m_oTimer);
            m_fTime = 0.0f;
            m_fTimeLimit = m_pLevel->m_fTimeLimit;
            m_oTimes.SetAnchors(T2GUIATTACHMENT_BOTTOMLEFT, T2GUIATTACHMENT_BOTTOMLEFT);
            m_oTimes.GetTransform().SetTranslation(pData->m_vBonusTimesPosition.x, -pData->m_vBonusTimesPosition.y);
            m_oTimes.ShowTimes();
            pRoot->AddChildTail(&m_oTimes);
            m_eState = STATE_Playing;
        }
        break;
    default:
        if (AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGameState::ms_oClass)) {
            if (!s_bStopTime)
                m_fTime += a_fDeltaTime;
            m_oTimer.Update(m_fTimeLimit - m_fTime, TTRUE, a_fDeltaTime, 15.0f);
            if (m_fTime > m_fTimeLimit) {
                m_oTimer.RemoveSelf();
                m_oTimes.RemoveSelf();
                m_eState = STATE_None;
                PushMenuState(new (g_apPoolBlocks[0]) ABonusLevelFailMenuState(m_iRound, m_iPlayer), 0x36);
            }
        }
        break;
    }
}

void ABonusGame::EndRound(ABaseEntity *a_pEntity, TINT a_iMessage)
{
    m_oTimer.RemoveSelf();
    m_oTimes.RemoveSelf();
    m_oText1.RemoveSelf();
    m_oText2.RemoveSelf();
    m_eState = STATE_None;
    m_bRoundOver = TTRUE;
    m_aafTimes[m_iPlayer][m_iRound] = m_fTime;
    if (m_iRound == NUM_ROUNDS - 1 && (APlayerManager::ms_pSingleton->m_oPlayers.Size() == 1 || m_iPlayer == 1))
        SaveTime();
    PushMenuState(new (g_apPoolBlocks[0]) ABonusLevelSucceedTimeMenuState(m_iRound, m_iPlayer, m_fTime), 0x37);
}

void ABonusGame::Next()
{
    if ((APlayerManager::ms_pSingleton->m_oPlayers.Size() == 1 || m_iPlayer == 1) && m_bRoundOver) {
        m_bRoundOver = TFALSE;
        m_iRound++;
        ResetPlayers();
        AGameEventManager::ms_pSingleton->SkipToEvent(6);
        if (ACameraManager::ms_pSingleton->m_iCurrentCamera == ACameraManager::CAMERA_Game)
            ((AGameCamera *)ACameraManager::ms_pSingleton->GetCurrentCamera())->m_bReset = TTRUE;
        if (m_iRound < NUM_ROUNDS) {
            Start(TFALSE);
        } else {
            m_bRoundOver = TTRUE;
            if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
                PushMenuState(new (g_apPoolBlocks[0]) ABonusLevelResultsMenuState(), 0x37);
            } else {
                AGameEventManager::ms_pSingleton->SkipToEndLevel();
                AMenuBackground::ms_pSingleton->SetEndLevel(0, 1);
            }
        }
    } else {
        NextPlayer();
    }
}

void ABonusGame::NextPlayer()
{
    if (APlayerManager::ms_pSingleton->m_oPlayers.Size() > 1) {
        TINT iPlayer = 1;
        if (m_iPlayer == 1)
            iPlayer = 0;
        m_iPlayer = iPlayer;
        ChangePlayer();
    }
    m_eState = STATE_Wait;
    m_fTime = 0.0f;
    ResetRound();
}

void ABonusGame::ResetRound()
{
    MovePlayersToEntity(AGameEventManager::ms_pSingleton->GetCurrentEvent()->m_pEntity);
    if (ACameraManager::ms_pSingleton->GetCurrentCamera()->IsA(&AGameCamera::ms_oClass))
        ((AGameCamera *)ACameraManager::ms_pSingleton->GetCurrentCamera())->m_bReset = TTRUE;
    AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
    ResetPlayers();
    AEntityFactory::ms_pSingleton->SendReset();
    T2DList<ABaseEntity> &rEntities = AEntityFactory::ms_pSingleton->m_oEntities;
    for (T2DList<ABaseEntity>::Iterator it = rEntities.Begin(); it != rEntities.End(); it++) {
        ABaseEntity *pEntity = it;
        if (pEntity->IsA(&APropTurret::ms_oClass))
            ((APropTurret *)pEntity)->Reset();
    }
}

void ABonusGame::SaveTime()
{
    if (m_iBonusLevel > -1 && m_bRoundOver == TTRUE) {
        ABonusLevelRecord &rBest = g_oTheApp.m_pCurrentGame->m_aoBonusRecords[m_iBonusLevel];
        // The best time of each round.
        TFLOAT fTotal = 0.0f;
        for (TINT i = 0; i < NUM_ROUNDS; i++) {
            if (m_aafTimes[0][i] < 0.0f || m_aafTimes[1][i] < 0.0f) {
                if (m_aafTimes[0][i] > 0.0f)
                    fTotal += m_aafTimes[0][i];
                else
                    fTotal += m_aafTimes[1][i];
            } else {
                fTotal += m_aafTimes[1][i] > m_aafTimes[0][i] ? m_aafTimes[0][i] : m_aafTimes[1][i];
            }
        }
        if (rBest.m_fBestTime > fTotal || rBest.m_fBestTime < 0.0f)
            rBest.m_fBestTime = fTotal;
        ASaveSlot &rSlot = g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex);
        rSlot.m_iUsed = 1;
        TUtil::MemCopy(&rSlot.m_oGame, g_oTheApp.m_pCurrentGame, sizeof(ASavedGame));
    }
}

void ABonusGame::GetBestTime(TINT a_iTrophy, TINT &a_riMinutes, TINT &a_riSeconds)
{
    TINT iLevel = AGameEventManager::ms_pSingleton->GetBonusLevel(a_iTrophy);
    TFLOAT fTime = g_oTheApp.m_pSaveFile->m_pData->GetSlot(g_oTheApp.m_iIndex).m_oGame.m_aoBonusRecords[iLevel].m_fBestTime;
    a_riMinutes = fTime / 60.0f;
    a_riSeconds = fTime - a_riMinutes * 60.0f;
}

void ABonusGame::PushMenuState(ABaseMenuState *a_pState, TINT a_iValue)
{
    g_oTheApp.SetPaused(TTRUE);
    a_pState->Enter(a_iValue);
}

void ABonusGame::ChangePlayer()
{
    APlayer *pPlayer = APlayerManager::ms_pSingleton->GetPlayerAt(m_iPlayer);
    APlayerEntity *pCharacter = APlayerManager::ms_pSingleton->GetCharacterAt(0);
    pPlayer->SetCharacter(pCharacter);
    pCharacter->SetPlayer(pPlayer, TFALSE);
    if (m_iPlayer == 0)
        AVibrationManager::ms_pSingleton->m_iPlayers = 0;
    else if (m_iPlayer == 1)
        AVibrationManager::ms_pSingleton->m_iPlayers = 1;
    APlayerHud::ms_pSingleton->m_aPanels[m_iPlayer == 0].SetVisible(TFALSE);
    APlayerHud::ms_pSingleton->m_aPanels[m_iPlayer].SetVisible(TTRUE);
}

TFLOAT ABonusGame::GetTime(TINT a_iPlayer, TINT a_iRound) { return m_aafTimes[a_iPlayer][a_iRound]; }

TBOOL ABonusGame::HasTime(TINT a_iPlayer, TINT a_iRound) { return m_aafTimes[a_iPlayer][a_iRound] != -1.0f; }

TBOOL ABonusGame::HaveOthersTime(TINT a_iPlayer, TINT a_iRound)
{
    for (TINT i = 0; i < NUM_PLAYERS; i++) {
        if (a_iPlayer != i && !HasTime(i, a_iRound))
            return TFALSE;
    }
    return TTRUE;
}

TINT ABonusGame::GetRoundWinner(TINT a_iRound)
{
    TINT iPlayer;
    if (m_aafTimes[0][a_iRound] == -1.0f)
        iPlayer = 1;
    else if (m_aafTimes[1][a_iRound] == -1.0f)
        iPlayer = 0;
    else
        iPlayer = m_aafTimes[0][a_iRound] > m_aafTimes[1][a_iRound];

    if (m_aafTimes[iPlayer][a_iRound] == -1.0f)
        return -1;
    return iPlayer;
}

TBOOL ABonusGame::GetWinner()
{
    TINT iWon1 = 0;
    TINT iWon2 = 0;
    for (TINT i = 0; i < NUM_ROUNDS; i++) {
        TINT iWinner = GetRoundWinner(i);
        if (iWinner != -1) {
            if (iWinner == 0)
                iWon1++;
            else
                iWon2++;
        }
    }
    return iWon1 < iWon2;
}

void ABonusGame::Restart()
{
    AGameEventManager::ms_pSingleton->SetCurrentEvent(1);
    Start(TTRUE);
    ResetRound();
}

static inline TINT GetNumPlayers() { return APlayerManager::GetSingleton()->m_oPlayers.Size(); }

// The most health a character has.
static inline TINT GetMaxHealth() { return APlayerEntity::ms_pData->m_iMaxHealth; }

// Gives a player all of the health.
static inline void Heal(APlayer *a_pPlayer) { a_pPlayer->AddHealth(GetMaxHealth()); }
// Its next pose doesn't fade in.
static inline void SnapPose(APlayerEntity *a_pCharacter) { a_pCharacter->GetPoseController()->SetNoBlend(TTRUE); }

void ABonusGame::ResetPlayers()
{
    for (TINT i = 0; i < GetNumPlayers(); i++) {
        APlayer *pPlayer = APlayerManager::GetSingleton()->GetPlayerAt(i);
        Heal(pPlayer);
        ACharacterEffects::GetSingleton()->StopEffects(pPlayer->GetCharacter());
        pPlayer->GetCharacter()->StopMoving();
        SnapPose(pPlayer->GetCharacter());
        pPlayer->ResetPickups();
        pPlayer->GetCharacter()->SetInDeathZone(TFALSE);
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ABonusGame_Stripped()
{
    return -1.0f;
}
