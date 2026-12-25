// Unit 0x7F043448-0x7F043934: APlayerDeathState, which fades out when the
// players have died and waits for the level to start again.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/APlayerDeathState.h"
#include "game/GameWorld.h"
#include "game/ALoadingText.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/ATerrainInterface.h"

extern TINT g_iTerrainPositionSource;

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
            g_iTerrainPositionSource = 3;
        }
        break;
    case State_Restarting:
        if (m_fTime > 0.55f) {
            m_iState = State_Loading;
            m_fTime = 0.0f;
            if (ATerrainInterface::ms_pSingleton->HasAnyLODsLoading() == TTRUE || ATerrainInterface::ms_pSingleton->HasAnyLODsQueued() == TTRUE)
                AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
        }
        break;
    case State_Loading:
        if (!ATerrainInterface::ms_pSingleton->HasAnyLODsLoading() && !ATerrainInterface::ms_pSingleton->HasAnyLODsQueued()) {
            m_iState = State_FadingIn;
            m_fTime = 0.0f;
            m_oText.RemoveSelf();
            AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
            g_iTerrainPositionSource = 2;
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
        AEntityFactory::ms_pSingleton->Tick(a_fDeltaTime, 0);
        APlayerManager::ms_pSingleton->Update(a_fDeltaTime);
        AProjectileManager::GetSingleton()->Tick(a_fDeltaTime);
        AEnemyManager::ms_pSingleton->Tick(a_fDeltaTime);
        g_pLevelEffects->Update(a_fDeltaTime);
        APickupManager::ms_pSingleton->Update(a_fDeltaTime);
        g_pLightManager->UpdateNextLight(a_fDeltaTime);
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

TFLOAT APlayerDeathState::UnkStripped() { return -1.0f; }
