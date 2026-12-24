// The players: who has which controller and which character.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/TUnk8013558C.h"
#include "game/AConsoleVar.h"
#include "game/APlayerBehaviour.h"
#include "game/APlayerDeathState.h"
#include "game/APlayerEntity.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk80135580.h"
#include "game/AGameStateController.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TThread.h"

extern T2GlobalAllocator lbl_80136388;
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk80135580 *lbl_80135580 __asm__("lbl_80135580");
// The controller of the first player when there are no pads.
extern void *lbl_80135238;

void Unk7F10F594() __asm__("InitialiseStatic__15APlayerSchedule");

TUnk8013558C *TUnk8013558C::ms_pSingleton = TNULL;

// How far apart the characters are put.
static TVector4 s_avOffsets[TUnk8013558C::MAX_CHARACTERS] = {
    TVector4(-1.0f, 0.0f, 1.0f, 1.0f),
    TVector4(-1.0f, 0.0f, -1.0f, 1.0f),
    TVector4(1.0f, 0.0f, 1.0f, 1.0f),
    TVector4(1.0f, 0.0f, -1.0f, 1.0f),
};
static AConsoleVar s_cvShowFollowArc("player_show_followarc", false);

TUnk8013558C::TUnk8013558C()
    : m_oUnk04(&lbl_80136388, 4, 0), m_oUnk24(&lbl_80136388, 4, 0), m_bUnk3C(TFALSE), m_fUnk40(0.0f), m_fUnk44(0.0f), m_iUnk48(0),
      m_iUnk4C(0), m_iUnk50(0)
{
    for (TINT i = 0; i < MAX_PLAYERS; i++)
        m_oUnk1C.PushBack(new TUnk7F10E30CEntry());
    Unk7F10F594();
}

TUnk8013558C::~TUnk8013558C()
{
    for (TINT i = 0; i < m_oUnk04.Size(); i++)
        delete m_oUnk04.At(i);
    m_oUnk04.Clear();
    while ((TINT)m_oUnk1C.Size() > 0)
        delete m_oUnk1C.PopFront();
    m_oUnk24.Clear();
}

void TUnk8013558C::AddCharacter(APlayerEntity *a_pCharacter)
{
    if (a_pCharacter->GetCharacter() == 0) {
        m_oUnk24.Insert(m_oUnk24.Begin(), a_pCharacter);
    } else if (a_pCharacter->GetCharacter() == 1) {
        if (m_oUnk24.Size() > 0 && m_oUnk24[0]->GetCharacter() == 0)
            m_oUnk24.InsertAfter(m_oUnk24.Begin(), a_pCharacter);
        else
            m_oUnk24.Insert(m_oUnk24.Begin(), a_pCharacter);
    } else {
        m_oUnk24.PushBack(a_pCharacter);
    }
}

void TUnk8013558C::SetPosition(const TVector4 &a_rcPosition)
{
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        m_oUnk24.At(i)->SetPosition(a_rcPosition + s_avOffsets[i]);
    }
}

void TUnk8013558C::TeleportToStart()
{
    APlayerEntity *apCharacters[MAX_CHARACTERS];
    GetCharacters(apCharacters);
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        if (apCharacters[i]->IsClimbState(apCharacters[i]->m_iUnk0C))
            apCharacters[i]->StopMoving();
        apCharacters[i]->Teleport(apCharacters[i]->m_vStartPosition);
    }
}

void TUnk8013558C::AssignCharacters()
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

    while (m_oUnk04.Size() > TMath::Max(iNumPads, 1)) {
        m_oUnk1C.PushBack(m_oUnk04.Back());
        m_oUnk04.PopBack();
    }
    if (m_oUnk04.Size() == 0)
        m_oUnk04.PushBack(m_oUnk1C.PopBack());

    if (iNumPads == 0) {
        AInputDeviceHandle oController = *pInput->GetControllerHandle(0);
        oController.m_pUnk0 = lbl_80135238;
        AddPlayer(0, oController);
    } else {
        TINT iNumPlayers = m_oUnk04.Size();
        TINT iController = 0;
        m_oUnk24.Size();
        for (TINT i = 0; i < iNumPlayers; i++) {
            if (m_oUnk04.At(i)->m_oController.IsUsed()) {
                for (TINT j = 0; j < m_oUnk24.Size(); j++) {
                    if (m_oUnk24.At(j)->GetCharacter() == m_oUnk04.At(i)->m_iUnk14 && m_oUnk24.At(j)->m_pEntry == TNULL) {
                        m_oUnk04.At(i)->SetCharacter(m_oUnk24.At(j));
                        m_oUnk24.At(j)->SetPlayer(m_oUnk04.At(i), TFALSE);
                        break;
                    }
                }
            }
        }
        for (TINT i = 0; i < iNumPlayers; i++) {
            if (m_oUnk04.At(i)->m_oController.IsUsed()) {
                if (m_oUnk04.At(i)->m_pPlayer == TNULL) {
                    for (TINT j = 0; j < m_oUnk24.Size(); j++) {
                        if (!m_oUnk24.At(j)->m_iUnk120) {
                            m_oUnk04.At(i)->SetCharacter(m_oUnk24.At(j));
                            m_oUnk24.At(j)->SetPlayer(m_oUnk04.At(i), TFALSE);
                            break;
                        }
                    }
                }
                AInputManager2::ms_pSingleton->AddInGameController(m_oUnk04.At(i)->GetController());
            } else {
                AInputDeviceHandle oController = *pInput->GetControllerHandle(iController++);
                while (HasController(oController) == TTRUE)
                    oController = *pInput->GetControllerHandle(iController++);
                AddPlayer(i, oController);
            }
        }
    }
}

void TUnk8013558C::AddPlayer(TINT a_iPlayer, const AInputDeviceHandle &a_rcController)
{
    m_oUnk04.At(a_iPlayer)->Reset();
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        if (!m_oUnk24.At(i)->m_iUnk120) {
            m_oUnk04.At(a_iPlayer)->SetCharacter(m_oUnk24.At(i));
            m_oUnk24.At(i)->SetPlayer(m_oUnk04.At(a_iPlayer), TFALSE);
            break;
        }
    }
    m_oUnk04.At(a_iPlayer)->SetController(a_rcController);
    AInputManager2::ms_pSingleton->AddInGameController(a_rcController);
}

void TUnk8013558C::ClearCharacters()
{
    m_oUnk24.Clear();
    for (TINT i = 0; i < m_oUnk04.Size(); i++)
        m_oUnk04.At(i)->Reset();
}

TBOOL TUnk8013558C::HasController(const AInputDeviceHandle &a_rcController)
{
    for (TINT i = 0; i < m_oUnk04.Size(); i++) {
        if (a_rcController == m_oUnk04.At(i)->m_oController)
            return TTRUE;
    }
    return TFALSE;
}

APlayerEntity *TUnk8013558C::GetFreeCharacter()
{
    for (CharacterIterator it = m_oUnk24.Begin(); it != m_oUnk24.End(); ++it) {
        if (it.Value()->m_pEntry == TNULL)
            return it.Value();
    }
    return TNULL;
}

void TUnk8013558C::ChangeCharacter(APlayerEntity *a_pFrom, APlayerEntity *a_pTo)
{
    TUnk7F10E30CEntry *pPlayer = a_pFrom->m_pEntry;
    a_pFrom->SetPlayer(TNULL, TFALSE);
    pPlayer->SetCharacter(a_pTo);
    if (pPlayer->m_oUnk30.Contains(a_pTo))
        pPlayer->m_oUnk30.Remove(a_pTo);
    a_pTo->SetPlayer(pPlayer, TFALSE);
}

void TUnk8013558C::ReplaceCharacter(APlayerEntity *a_pOld, APlayerEntity *a_pNew)
{
    CharacterIterator it = m_oUnk24.Find(a_pOld);
    m_oUnk24.Erase(it);
    AddCharacter(a_pNew);
    ChangeCharacter(a_pOld, a_pNew);
}

void TUnk8013558C::RemovePlayer(APlayerEntity *a_pCharacter)
{
    TUnk7F10E30CEntry *pPlayer = a_pCharacter->m_pEntry;
    AInputManager2::ms_pSingleton->RemoveInGameController(pPlayer->GetController());
    a_pCharacter->SetPlayer(TNULL, TTRUE);
    pPlayer->SetController(AInputDeviceHandle());
    pPlayer->SetCharacter(TNULL);
    pPlayer->Reset();
    m_oUnk1C.PushBack(pPlayer);
    Players::Iterator it = m_oUnk04.Find(pPlayer);
    m_oUnk04.Erase(it);
    m_iUnk50 = 0;
}

void TUnk8013558C::RemoveAllPlayers()
{
    AInputDeviceHandle oNone = g_oNoController;
    while (m_oUnk04.Size() > 0) {
        TUnk7F10E30CEntry *pPlayer = m_oUnk04.Back();
        AInputManager2::ms_pSingleton->RemoveInGameController(pPlayer->GetController());
        pPlayer->SetController(oNone);
        m_oUnk1C.PushBack(pPlayer);
        m_oUnk04.PopBack();
    }
    m_iUnk50 = 0;
}

APlayerEntity *TUnk8013558C::GetClosestCharacter(const TVector4 &a_rcPosition, TBOOL a_bHuman)
{
    TFLOAT fClosest = 3.4028235e38f;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        if (!a_bHuman || m_oUnk24.At(i)->m_iUnk120 == TTRUE || (m_oUnk24.At(i)->m_bMoved == 1 && m_oUnk24.At(i)->m_pEntry != TNULL)) {
            TFLOAT fDistanceSq = TVector4::DistanceSq(m_oUnk24.At(i)->GetPosition(), a_rcPosition);
            if (fDistanceSq < fClosest) {
                fClosest = fDistanceSq;
                pClosest = m_oUnk24.At(i);
            }
        }
    }
    return pClosest;
}

APlayerEntity *TUnk8013558C::GetCharacterInRange(const TVector4 &a_rcPosition, TFLOAT a_fRange, TBOOL a_bHuman)
{
    TFLOAT fRangeSq = a_fRange * a_fRange;
    APlayerEntity *pClosest = TNULL;
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        if (!a_bHuman || m_oUnk24.At(i)->m_iUnk120 == TTRUE || (m_oUnk24.At(i)->m_bMoved == 1 && m_oUnk24.At(i)->m_pEntry != TNULL)) {
            TFLOAT fDistanceSq = TVector4::DistanceSq(m_oUnk24.At(i)->GetPosition(), a_rcPosition);
            if (fDistanceSq < fRangeSq)
                pClosest = m_oUnk24.At(i);
        }
    }
    return pClosest;
}

TUnk7F10E30CEntry *TUnk8013558C::GetPlayerAt(TINT a_iPlayer)
{
    if (a_iPlayer >= 0 && a_iPlayer < m_oUnk04.Size())
        return m_oUnk04.At(a_iPlayer);
    return TNULL;
}

TUnk7F10E30CEntry *TUnk8013558C::FindPlayer(AInputDeviceHandle *a_pController)
{
    for (TINT i = 0; i < m_oUnk04.Size(); i++) {
        if (*a_pController == m_oUnk04.At(i)->m_oController)
            return m_oUnk04.At(i);
    }
    return TNULL;
}

APlayerEntity *TUnk8013558C::FindCharacter(TINT a_iCharacter)
{
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        if (m_oUnk24.At(i)->GetCharacter() == a_iCharacter)
            return m_oUnk24.At(i);
    }
    return TNULL;
}

APlayerEntity *TUnk8013558C::GetCharacterAt(TINT a_iIndex)
{
    return m_oUnk24.At(a_iIndex);
}

void TUnk8013558C::GetPlayerEntities(APlayerEntity **a_ppOut)
{
    for (TINT i = 0; i < MAX_PLAYERS; i++) {
        if (i < m_oUnk04.Size())
            a_ppOut[i] = m_oUnk04.At(i)->m_pPlayer;
        else
            a_ppOut[i] = TNULL;
    }
}

void TUnk8013558C::GetCharacters(APlayerEntity **a_ppOut)
{
    for (TINT i = 0; i < MAX_CHARACTERS; i++) {
        if (i < m_oUnk24.Size())
            a_ppOut[i] = m_oUnk24.At(i);
        else
            a_ppOut[i] = TNULL;
    }
}

void TUnk8013558C::SetTrapped(TINT a_iUnk)
{
    for (TINT i = 0; i < m_oUnk24.Size(); i++) {
        APlayerEntity *pCharacter = m_oUnk24.At(i);
        if (pCharacter != TNULL)
            pCharacter->SetTrapped(a_iUnk);
    }
}

void TUnk8013558C::Update(TFLOAT a_fDeltaTime)
{
    AInputManager2 *pInput = AInputManager2::ms_pSingleton;
    if (!lbl_801352C8->IsInBonusLevel()) {
        for (TINT i = 0; i < pInput->GetConnectedDeviceCount(); i++) {
            AInputDeviceHandle *pController = pInput->GetControllerHandle(i);
            if (!HasController(*pController) && pInput->GetButtonDown(0x10, *pController)) {
                APlayerEntity *pCharacter = GetFreeCharacter();
                if (pCharacter != TNULL) {
                    for (TINT j = 0; j < m_oUnk04.Size(); j++) {
                        if (m_oUnk04.At(j)->m_oUnk30.Contains(pCharacter))
                            m_oUnk04.At(j)->m_oUnk30.Remove(pCharacter);
                    }
                    TUnk7F10E30CEntry *pPlayer = m_oUnk1C.PopBack();
                    pPlayer->Reset();
                    pPlayer->SetController(*pController);
                    pPlayer->SetCharacter(pCharacter);
                    pCharacter->SetPlayer(pPlayer, TFALSE);
                    pInput->AddInGameController(*pController);
                    m_oUnk04.PushBack(pPlayer);
                    if (m_oUnk04.Size() > 1 && (pCharacter->GetFlags() & 0xE00) != 0x800)
                        pCharacter->TeleportTo(m_oUnk04.At(m_iUnk50)->m_pPlayer, 0);
                }
            }
        }
    }

    if (m_fUnk40 > 0.0f) {
        m_fUnk40 -= a_fDeltaTime;
        if (m_fUnk40 <= 0.0f) {
            for (TINT i = 0; i < m_oUnk04.Size(); i++)
                m_oUnk04.At(i)->m_pPlayer->Restart();
            lbl_801352C8->Unk7F08A230();
        }
    } else {
        m_bUnk3C = TTRUE;
        for (TINT i = 0; i < m_oUnk04.Size(); i++) {
            m_bUnk3C = m_bUnk3C && m_oUnk04.At(i)->m_pPlayer->IsDead98State();
        }
        if (m_bUnk3C == TTRUE && m_oUnk04.Size() > 0) {
            m_fUnk40 = 3.0f;
            APlayerDeathState *pState = new (g_apPoolBlocks[0]) APlayerDeathState(m_fUnk40);
            AGameStateController::ms_pSingleton->PushState(pState);
        }
    }

    for (TINT i = 0; i < m_oUnk04.Size(); i++) {
        m_oUnk04.At(i)->Update(a_fDeltaTime);
        if (s_cvShowFollowArc.GetInt() == 1)
            m_oUnk04.At(i)->m_oUnk30.Unk7F10D020();
    }
    UpdateNearNodes(a_fDeltaTime);
    UpdateNextEnvironment();
}

void TUnk8013558C::UpdateNearNodes(TFLOAT a_fDeltaTime)
{
    m_fUnk44 -= a_fDeltaTime;
    if (m_fUnk44 <= 0.0f) {
        TUnk7F10E30CEntry *pPlayer = GetPlayerAt(m_iUnk48);
        if (pPlayer != TNULL) {
            pPlayer->m_pPlayer->MarkNearNodes();
            m_fUnk44 = lbl_80135580->m_fUnkF0;
        }
        m_iUnk48++;
        if (m_iUnk48 > 1)
            m_iUnk48 = 0;
    }
}

void TUnk8013558C::UpdateNextEnvironment()
{
    TINT iNext = 0;
    TINT iCount = m_oUnk24.Size();
    TBOOL bFound = TFALSE;
    for (TINT i = 1; i < iCount; i++) {
        iNext = (m_iUnk4C + i) % iCount;
        if (m_oUnk24.At(iNext) != TNULL && !m_oUnk24.At(iNext)->m_iUnk120) {
            bFound = TTRUE;
            break;
        }
    }
    if (bFound) {
        m_oUnk24.At(iNext)->GetBehaviour()->UpdateEnvironment();
        m_iUnk4C = iNext;
    }
}

TFLOAT TUnk8013558C::UnkStripped() { return -1.0f; }

TVector4 TUnk8013558C::GetFollowPosition(APlayerEntity *a_pPlayer, APlayerEntity *a_pFollower)
{
    TUnk7F10E30CEntry *pPlayer = TNULL;
    for (TINT i = 0; i < m_oUnk04.Size(); i++) {
        TUnk7F10E30CEntry *pEntry = m_oUnk04.At(i);
        if (a_pPlayer == pEntry->m_pPlayer)
            pPlayer = pEntry;
    }

    if (pPlayer->m_oUnk30.Contains(a_pFollower)) {
        return pPlayer->m_oUnk30.GetPosition(a_pFollower);
    } else {
        for (TINT i = 0; i < m_oUnk04.Size(); i++) {
            if (m_oUnk04.At(i)->m_oUnk30.Contains(a_pFollower))
                m_oUnk04.At(i)->m_oUnk30.Remove(a_pFollower);
        }
        pPlayer->m_oUnk30.Add(a_pFollower);
    }
    return pPlayer->m_oUnk30.GetPosition(a_pFollower);
}

TINT TUnk8013558C::GetPlayerIndex(void *a_pEntity)
{
    for (TINT i = 0; i < m_oUnk04.Size(); i++) {
        TUnk7F10E30CEntry *pPlayer = m_oUnk04.At(i);
        if (pPlayer != TNULL && a_pEntity == pPlayer->m_pPlayer)
            return i;
    }
    return -1;
}

TINT TUnk8013558C::GetOtherPlayer()
{
    TINT iPlayer = !m_iUnk50;
    TUnk7F10E30CEntry *pPlayer = m_oUnk04.At(iPlayer);
    if (pPlayer != TNULL && pPlayer->m_pPlayer != TNULL)
        return iPlayer;
    return -1;
}

void TUnk8013558C::SwapPlayers()
{
    m_iUnk50 = !m_iUnk50;
}

TBOOL TUnk8013558C::Unk7F10EC08()
{
    TINT iCount = m_oUnk04.Size();
    for (TINT i = 0; i < iCount; i++) {
        TUnk7F10E30CEntry *pPlayer = GetPlayerAt(i);
        if (pPlayer != TNULL && ((APlayerBehaviour *)pPlayer->m_pPlayer->GetBehaviour())->m_eForced == 3)
            return TTRUE;
    }
    return TFALSE;
}

void TUnk8013558C::MarkButtonsUsed()
{
    for (TINT i = 0; i < m_oUnk04.Size(); i++)
        m_oUnk04.At(i)->m_pPlayer->m_uiButtons = -1;
}
