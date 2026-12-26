// The players: who has which controller and which character.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AInputMap.h"
#include "game/APlayerManager.h"
#include "game/AConsoleVar.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerDeathState.h"
#include "game/APlayerEntity.h"
#include "game/PoolBlocks.h"
#include "game/AGameEventManager.h"
#include "game/AEntityFlags.h"
#include "game/APlayerSettings.h"
#include "game/AGameStateController.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TThread.h"

// The controller of the first player when there are no pads.
extern void *g_pLastButtonController;

void APlayerSchedule_InitialiseStatic() __asm__("InitialiseStatic__15APlayerSchedule");

APlayerManager *APlayerManager::ms_pSingleton = TNULL;

// How far apart the characters are put.
static TVector4 s_avOffsets[APlayerManager::MAX_CHARACTERS] = {
    TVector4(-1.0f, 0.0f, 1.0f, 1.0f),
    TVector4(-1.0f, 0.0f, -1.0f, 1.0f),
    TVector4(1.0f, 0.0f, 1.0f, 1.0f),
    TVector4(1.0f, 0.0f, -1.0f, 1.0f),
};
static AConsoleVar s_cvShowFollowArc("player_show_followarc", false);

APlayerManager::APlayerManager()
    : m_oPlayers(&g_oGlobalAllocator, 4, 0), m_oCharacters(&g_oGlobalAllocator, 4, 0), m_bAllDead(TFALSE), m_fRestartTime(0.0f), m_fNearNodesTime(0.0f), m_iNearNodesPlayer(0),
      m_iLastEnvironment(0), m_iMainPlayer(0)
{
    for (TINT i = 0; i < MAX_PLAYERS; i++)
        m_oUnusedPlayers.PushBack(new APlayer());
    APlayerSchedule_InitialiseStatic();
}

APlayerManager::~APlayerManager()
{
    for (TINT i = 0; i < m_oPlayers.Size(); i++)
        delete m_oPlayers.At(i);
    m_oPlayers.Clear();
    while ((TINT)m_oUnusedPlayers.Size() > 0)
        delete m_oUnusedPlayers.PopFront();
    m_oCharacters.Clear();
}

void APlayerManager::AddCharacter(APlayerEntity *a_pCharacter)
{
    if (a_pCharacter->GetCharacter() == 0) {
        m_oCharacters.Insert(m_oCharacters.Begin(), a_pCharacter);
    } else if (a_pCharacter->GetCharacter() == 1) {
        if (m_oCharacters.Size() > 0 && m_oCharacters[0]->GetCharacter() == 0)
            m_oCharacters.InsertAfter(m_oCharacters.Begin(), a_pCharacter);
        else
            m_oCharacters.Insert(m_oCharacters.Begin(), a_pCharacter);
    } else {
        m_oCharacters.PushBack(a_pCharacter);
    }
}

void APlayerManager::SetPosition(const TVector4 &a_rcPosition)
{
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        m_oCharacters.At(i)->SetPosition(a_rcPosition + s_avOffsets[i]);
    }
}

void APlayerManager::TeleportToStart()
{
    APlayerEntity *apCharacters[MAX_CHARACTERS];
    GetCharacters(apCharacters);
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        if (apCharacters[i]->IsClimbState(apCharacters[i]->m_iEntityState))
            apCharacters[i]->StopMoving();
        apCharacters[i]->Teleport(apCharacters[i]->m_vStartPosition);
    }
}

void APlayerManager::AssignCharacters()
{
    AInputManager2::ms_pSingleton->RemoveAllInGameControllers();
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    pInput->Update(0.1f);
    TINT iNumPads = pInput->GetConnectedDeviceCount();
    if (iNumPads == 0) {
        TThread::Sleep(100);
        pInput->Update(0.1f);
        iNumPads = pInput->GetConnectedDeviceCount();
    }

    while (m_oPlayers.Size() > TMath::Max(iNumPads, 1)) {
        m_oUnusedPlayers.PushBack(m_oPlayers.Back());
        m_oPlayers.PopBack();
    }
    if (m_oPlayers.Size() == 0)
        m_oPlayers.PushBack(m_oUnusedPlayers.PopBack());

    if (iNumPads == 0) {
        AInputDeviceHandle oController = *pInput->GetControllerHandle(0);
        oController.m_pDevice = g_pLastButtonController;
        AddPlayer(0, oController);
    } else {
        TINT iNumPlayers = m_oPlayers.Size();
        TINT iController = 0;
        m_oCharacters.Size();
        for (TINT i = 0; i < iNumPlayers; i++) {
            if (m_oPlayers.At(i)->m_oController.IsUsed()) {
                for (TINT j = 0; j < m_oCharacters.Size(); j++) {
                    if (m_oCharacters.At(j)->GetCharacter() == m_oPlayers.At(i)->m_iCharacter && m_oCharacters.At(j)->m_pEntry == TNULL) {
                        m_oPlayers.At(i)->SetCharacter(m_oCharacters.At(j));
                        m_oCharacters.At(j)->SetPlayer(m_oPlayers.At(i), TFALSE);
                        break;
                    }
                }
            }
        }
        for (TINT i = 0; i < iNumPlayers; i++) {
            if (m_oPlayers.At(i)->m_oController.IsUsed()) {
                if (m_oPlayers.At(i)->m_pPlayer == TNULL) {
                    for (TINT j = 0; j < m_oCharacters.Size(); j++) {
                        if (!m_oCharacters.At(j)->m_bHuman) {
                            m_oPlayers.At(i)->SetCharacter(m_oCharacters.At(j));
                            m_oCharacters.At(j)->SetPlayer(m_oPlayers.At(i), TFALSE);
                            break;
                        }
                    }
                }
                AInputManager2::ms_pSingleton->AddInGameController(m_oPlayers.At(i)->GetController());
            } else {
                AInputDeviceHandle oController = *pInput->GetControllerHandle(iController++);
                while (HasController(oController) == TTRUE)
                    oController = *pInput->GetControllerHandle(iController++);
                AddPlayer(i, oController);
            }
        }
    }
}

void APlayerManager::AddPlayer(TINT a_iPlayer, const AInputDeviceHandle &a_rcController)
{
    m_oPlayers.At(a_iPlayer)->Reset();
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        if (!m_oCharacters.At(i)->m_bHuman) {
            m_oPlayers.At(a_iPlayer)->SetCharacter(m_oCharacters.At(i));
            m_oCharacters.At(i)->SetPlayer(m_oPlayers.At(a_iPlayer), TFALSE);
            break;
        }
    }
    m_oPlayers.At(a_iPlayer)->SetController(a_rcController);
    AInputManager2::ms_pSingleton->AddInGameController(a_rcController);
}

void APlayerManager::ClearCharacters()
{
    m_oCharacters.Clear();
    for (TINT i = 0; i < m_oPlayers.Size(); i++)
        m_oPlayers.At(i)->Reset();
}

TBOOL APlayerManager::HasController(const AInputDeviceHandle &a_rcController)
{
    for (TINT i = 0; i < m_oPlayers.Size(); i++) {
        if (a_rcController == m_oPlayers.At(i)->m_oController)
            return TTRUE;
    }
    return TFALSE;
}

APlayerEntity *APlayerManager::GetFreeCharacter()
{
    for (CharacterIterator it = m_oCharacters.Begin(); it != m_oCharacters.End(); ++it) {
        if (it.Value()->m_pEntry == TNULL)
            return it.Value();
    }
    return TNULL;
}

void APlayerManager::ChangeCharacter(APlayerEntity *a_pFrom, APlayerEntity *a_pTo)
{
    APlayer *pPlayer = a_pFrom->m_pEntry;
    a_pFrom->SetPlayer(TNULL, TFALSE);
    pPlayer->SetCharacter(a_pTo);
    if (pPlayer->m_oFollowPositions.Contains(a_pTo))
        pPlayer->m_oFollowPositions.Remove(a_pTo);
    a_pTo->SetPlayer(pPlayer, TFALSE);
}

void APlayerManager::ReplaceCharacter(APlayerEntity *a_pOld, APlayerEntity *a_pNew)
{
    CharacterIterator it = m_oCharacters.Find(a_pOld);
    m_oCharacters.Erase(it);
    AddCharacter(a_pNew);
    ChangeCharacter(a_pOld, a_pNew);
}

void APlayerManager::RemovePlayer(APlayerEntity *a_pCharacter)
{
    APlayer *pPlayer = a_pCharacter->m_pEntry;
    AInputManager2::ms_pSingleton->RemoveInGameController(pPlayer->GetController());
    a_pCharacter->SetPlayer(TNULL, TTRUE);
    pPlayer->SetController(AInputDeviceHandle());
    pPlayer->SetCharacter(TNULL);
    pPlayer->Reset();
    m_oUnusedPlayers.PushBack(pPlayer);
    Players::Iterator it = m_oPlayers.Find(pPlayer);
    m_oPlayers.Erase(it);
    m_iMainPlayer = 0;
}

void APlayerManager::RemoveAllPlayers()
{
    AInputDeviceHandle oNone = g_oNoController;
    while (m_oPlayers.Size() > 0) {
        APlayer *pPlayer = m_oPlayers.Back();
        AInputManager2::ms_pSingleton->RemoveInGameController(pPlayer->GetController());
        pPlayer->SetController(oNone);
        m_oUnusedPlayers.PushBack(pPlayer);
        m_oPlayers.PopBack();
    }
    m_iMainPlayer = 0;
}

APlayerEntity *APlayerManager::GetClosestCharacter(const TVector4 &a_rcPosition, TBOOL a_bHuman)
{
    TFLOAT fClosest = 3.4028235e38f;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        if (!a_bHuman || m_oCharacters.At(i)->m_bHuman == TTRUE || (m_oCharacters.At(i)->m_bMoved == 1 && m_oCharacters.At(i)->m_pEntry != TNULL)) {
            TFLOAT fDistanceSq = TVector4::DistanceSq(m_oCharacters.At(i)->GetPosition(), a_rcPosition);
            if (fDistanceSq < fClosest) {
                fClosest = fDistanceSq;
                pClosest = m_oCharacters.At(i);
            }
        }
    }
    return pClosest;
}

APlayerEntity *APlayerManager::GetCharacterInRange(const TVector4 &a_rcPosition, TFLOAT a_fRange, TBOOL a_bHuman)
{
    TFLOAT fRangeSq = a_fRange * a_fRange;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        if (!a_bHuman || m_oCharacters.At(i)->m_bHuman == TTRUE || (m_oCharacters.At(i)->m_bMoved == 1 && m_oCharacters.At(i)->m_pEntry != TNULL)) {
            TFLOAT fDistanceSq = TVector4::DistanceSq(m_oCharacters.At(i)->GetPosition(), a_rcPosition);
            if (fDistanceSq < fRangeSq)
                pClosest = m_oCharacters.At(i);
        }
    }
    return pClosest;
}

APlayer *APlayerManager::GetPlayerAt(TINT a_iPlayer)
{
    if (a_iPlayer >= 0 && a_iPlayer < m_oPlayers.Size())
        return m_oPlayers.At(a_iPlayer);
    return TNULL;
}

APlayer *APlayerManager::FindPlayer(AInputDeviceHandle *a_pController)
{
    for (TINT i = 0; i < m_oPlayers.Size(); i++) {
        if (*a_pController == m_oPlayers.At(i)->m_oController)
            return m_oPlayers.At(i);
    }
    return TNULL;
}

APlayerEntity *APlayerManager::FindCharacter(TINT a_iCharacter)
{
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        if (m_oCharacters.At(i)->GetCharacter() == a_iCharacter)
            return m_oCharacters.At(i);
    }
    return TNULL;
}

APlayerEntity *APlayerManager::GetCharacterAt(TINT a_iIndex)
{
    return m_oCharacters.At(a_iIndex);
}

void APlayerManager::GetPlayerEntities(APlayerEntity **a_ppOut)
{
    for (TINT i = 0; i < MAX_PLAYERS; i++) {
        if (i < m_oPlayers.Size())
            a_ppOut[i] = m_oPlayers.At(i)->m_pPlayer;
        else
            a_ppOut[i] = TNULL;
    }
}

void APlayerManager::GetCharacters(APlayerEntity **a_ppOut)
{
    for (TINT i = 0; i < MAX_CHARACTERS; i++) {
        if (i < m_oCharacters.Size())
            a_ppOut[i] = m_oCharacters.At(i);
        else
            a_ppOut[i] = TNULL;
    }
}

void APlayerManager::SetTrapped(TINT a_iTrapped)
{
    for (TINT i = 0; i < m_oCharacters.Size(); i++) {
        APlayerEntity *pCharacter = m_oCharacters.At(i);
        if (pCharacter != TNULL)
            pCharacter->SetTrapped(a_iTrapped);
    }
}

void APlayerManager::Update(TFLOAT a_fDeltaTime)
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    if (!AGameEventManager::ms_pSingleton->IsInBonusLevel()) {
        for (TINT i = 0; i < pInput->GetConnectedDeviceCount(); i++) {
            AInputDeviceHandle *pController = pInput->GetControllerHandle(i);
            if (!HasController(*pController) && pInput->GetButtonDown(AInputMap::ACTION_Join, *pController)) {
                APlayerEntity *pCharacter = GetFreeCharacter();
                if (pCharacter != TNULL) {
                    for (TINT j = 0; j < m_oPlayers.Size(); j++) {
                        if (m_oPlayers.At(j)->m_oFollowPositions.Contains(pCharacter))
                            m_oPlayers.At(j)->m_oFollowPositions.Remove(pCharacter);
                    }
                    APlayer *pPlayer = m_oUnusedPlayers.PopBack();
                    pPlayer->Reset();
                    pPlayer->SetController(*pController);
                    pPlayer->SetCharacter(pCharacter);
                    pCharacter->SetPlayer(pPlayer, TFALSE);
                    pInput->AddInGameController(*pController);
                    m_oPlayers.PushBack(pPlayer);
                    if (m_oPlayers.Size() > 1 && (pCharacter->GetFlags() & AEntityFlags::LOD_Mask) != AEntityFlags::LOD_High)
                        pCharacter->TeleportTo(m_oPlayers.At(m_iMainPlayer)->m_pPlayer, 0);
                }
            }
        }
    }

    if (m_fRestartTime > 0.0f) {
        m_fRestartTime -= a_fDeltaTime;
        if (m_fRestartTime <= 0.0f) {
            for (TINT i = 0; i < m_oPlayers.Size(); i++)
                m_oPlayers.At(i)->m_pPlayer->Restart();
            AGameEventManager::ms_pSingleton->RestoreAfterRestart();
        }
    } else {
        m_bAllDead = TTRUE;
        for (TINT i = 0; i < m_oPlayers.Size(); i++) {
            m_bAllDead = m_bAllDead && m_oPlayers.At(i)->m_pPlayer->IsDead98State();
        }
        if (m_bAllDead == TTRUE && m_oPlayers.Size() > 0) {
            m_fRestartTime = 3.0f;
            APlayerDeathState *pState = new (g_apPoolBlocks[0]) APlayerDeathState(m_fRestartTime);
            AGameStateController::ms_pSingleton->PushState(pState);
        }
    }

    for (TINT i = 0; i < m_oPlayers.Size(); i++) {
        m_oPlayers.At(i)->Update(a_fDeltaTime);
        if (s_cvShowFollowArc.GetInt() == 1)
            m_oPlayers.At(i)->m_oFollowPositions.Unk7F10D020();
    }
    UpdateNearNodes(a_fDeltaTime);
    UpdateNextEnvironment();
}

void APlayerManager::UpdateNearNodes(TFLOAT a_fDeltaTime)
{
    m_fNearNodesTime -= a_fDeltaTime;
    if (m_fNearNodesTime <= 0.0f) {
        APlayer *pPlayer = GetPlayerAt(m_iNearNodesPlayer);
        if (pPlayer != TNULL) {
            pPlayer->m_pPlayer->MarkNearNodes();
            m_fNearNodesTime = APlayerEntity::ms_pData->m_fNearNodesTime;
        }
        m_iNearNodesPlayer++;
        if (m_iNearNodesPlayer > 1)
            m_iNearNodesPlayer = 0;
    }
}

void APlayerManager::UpdateNextEnvironment()
{
    TINT iNext = 0;
    TINT iCount = m_oCharacters.Size();
    TBOOL bFound = TFALSE;
    for (TINT i = 1; i < iCount; i++) {
        iNext = (m_iLastEnvironment + i) % iCount;
        if (m_oCharacters.At(iNext) != TNULL && !m_oCharacters.At(iNext)->m_bHuman) {
            bFound = TTRUE;
            break;
        }
    }
    if (bFound) {
        m_oCharacters.At(iNext)->GetBehaviour()->UpdateEnvironment();
        m_iLastEnvironment = iNext;
    }
}

TFLOAT APlayerManager::UnkStripped() { return -1.0f; }

TVector4 APlayerManager::GetFollowPosition(APlayerEntity *a_pPlayer, APlayerEntity *a_pFollower)
{
    APlayer *pPlayer = TNULL;
    for (TINT i = 0; i < m_oPlayers.Size(); i++) {
        APlayer *pEntry = m_oPlayers.At(i);
        if (a_pPlayer == pEntry->m_pPlayer)
            pPlayer = pEntry;
    }

    if (pPlayer->m_oFollowPositions.Contains(a_pFollower)) {
        return pPlayer->m_oFollowPositions.GetPosition(a_pFollower);
    } else {
        for (TINT i = 0; i < m_oPlayers.Size(); i++) {
            if (m_oPlayers.At(i)->m_oFollowPositions.Contains(a_pFollower))
                m_oPlayers.At(i)->m_oFollowPositions.Remove(a_pFollower);
        }
        pPlayer->m_oFollowPositions.Add(a_pFollower);
    }
    return pPlayer->m_oFollowPositions.GetPosition(a_pFollower);
}

TINT APlayerManager::GetPlayerIndex(void *a_pEntity)
{
    for (TINT i = 0; i < m_oPlayers.Size(); i++) {
        APlayer *pPlayer = m_oPlayers.At(i);
        if (pPlayer != TNULL && a_pEntity == pPlayer->m_pPlayer)
            return i;
    }
    return -1;
}

TINT APlayerManager::GetOtherPlayer()
{
    TINT iPlayer = !m_iMainPlayer;
    APlayer *pPlayer = m_oPlayers.At(iPlayer);
    if (pPlayer != TNULL && pPlayer->m_pPlayer != TNULL)
        return iPlayer;
    return -1;
}

void APlayerManager::SwapPlayers()
{
    m_iMainPlayer = !m_iMainPlayer;
}

TBOOL APlayerManager::IsAnyPlayerCelebrating()
{
    TINT iCount = m_oPlayers.Size();
    for (TINT i = 0; i < iCount; i++) {
        APlayer *pPlayer = GetPlayerAt(i);
        if (pPlayer != TNULL && ((APlayerBehaviour *)pPlayer->m_pPlayer->GetBehaviour())->m_eForced == APlayerBehaviour::FORCED_Celebrate)
            return TTRUE;
    }
    return TFALSE;
}

void APlayerManager::MarkButtonsUsed()
{
    for (TINT i = 0; i < m_oPlayers.Size(); i++)
        m_oPlayers.At(i)->m_pPlayer->m_uiButtons = -1;
}
