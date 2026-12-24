// Unit 0x7F043448-0x7F043934: APlayerDeathState, which fades out when the
// players have died and waits for the level to start again.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APlayerDeathState.h"
#include "game/GameWorld.h"
#include "game/TUnk7F06FFA8.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/ATerrainInterface.h"

extern TINT lbl_80135304 __asm__("lbl_80135304");

TDEFINE_CLASS(APlayerDeathState, AGameState, 0x10000, 4);

APlayerDeathState::APlayerDeathState(TFLOAT a_fFadeTime)
    : m_iState(State_Done), m_fTime(0.0f), m_fFadeTime(a_fFadeTime)
{
}

APlayerDeathState::~APlayerDeathState() {}

void APlayerDeathState::OnInsertion()
{
    AGameStateController::ms_pSingleton->EnableFade(TTRUE);
    AGameStateController::ms_pSingleton->FadeToBlack(m_fFadeTime);
    m_iState = State_FadingOut;
    m_fTime = 0.0f;
    AGameState::OnInsertion();
}

void APlayerDeathState::OnRemoval()
{
    AGameStateController::ms_pSingleton->EnableFade(TFALSE);
    m_iState = State_Done;
    AGameState::OnRemoval();
}

TBOOL APlayerDeathState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    switch (m_iState) {
    case State_FadingOut:
        if (m_fTime >= m_fFadeTime) {
            m_iState = State_Restarting;
            m_fTime = 0.0f;
            lbl_80135304 = 3;
        }
        break;
    case State_Restarting:
        if (m_fTime > 0.55f) {
            m_iState = State_Loading;
            m_fTime = 0.0f;
            if (lbl_801352EC->HasAnyLODsLoading() == TTRUE || lbl_801352EC->HasAnyLODsQueued() == TTRUE)
                AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
        }
        break;
    case State_Loading:
        if (!lbl_801352EC->HasAnyLODsLoading() && !lbl_801352EC->HasAnyLODsQueued()) {
            m_iState = State_FadingIn;
            m_fTime = 0.0f;
            m_oText.RemoveSelf();
            AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
            lbl_80135304 = 2;
        }
        break;
    case State_FadingIn:
        if (m_fTime >= 1.0f)
            m_iState = State_Done;
        break;
    case State_Done:
        return TTRUE;
    }
    if (m_iState == State_FadingOut || m_iState == State_FadingIn) {
        lbl_8013552C->Tick(a_fDeltaTime, 0);
        lbl_8013558C->Unk7F10E558(a_fDeltaTime);
        AProjectileManager::GetSingleton()->Tick(a_fDeltaTime);
        AEnemyManager::ms_pSingleton->Tick(a_fDeltaTime);
        lbl_8013530C->Unk7F090230(a_fDeltaTime);
        lbl_801355B0->Update(a_fDeltaTime);
        lbl_801355BC->Unk7F14500C(a_fDeltaTime);
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TFLOAT APlayerDeathState::UnkStripped() { return -1.0f; }
