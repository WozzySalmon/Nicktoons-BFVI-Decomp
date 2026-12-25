// Registers class AFlythroughState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AFlythroughState.h"
#include "toshi/TString8.h"
#include "game/AJobQueue.h"
#include "game/AGameState.h"
#include "game/AInputManager2.h"
#include "game/GameWorld.h"
#include "game/AGameStateController.h"
#include "game/AMessageBox.h"
#include "game/ACameraManager.h"
#include "game/AScriptedCamera.h"



extern TINT g_iRenderMask;

void SetRenderMask(TINT a_iValue) __asm__("SetRenderMask__Fi");

TDEFINE_CLASS(AFlythroughState, AGameState, 0x10000, 4);

AFlythroughState::AFlythroughState(const TCHAR *a_szAnimation)
    : m_oAnimation(a_szAnimation), m_iState(0), m_iSkip(0)
{
}

AFlythroughState::~AFlythroughState() {}

TBOOL AFlythroughState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        if (!static_cast<AScriptedCamera *>(TSingleton<ACameraManager>::ms_pSingleton->m_apCameras[ACameraManager::CAMERA_Scripted])->IsAnimating()) {
            m_iState = 1;
            AGameStateController::ms_pSingleton->FadeToBlack(1.0f);
        }
        break;
    case 1:
        if (!AGameStateController::ms_pSingleton->IsFading()) {
            m_iState = 2;
            return TTRUE;
        }
        break;
    case 2:
        return TTRUE;
    }

    if ((AInputManager2::ms_pSingleton->GetButtonDown(0x20) == 1 && !AGameStateController::ms_pSingleton->IsFading()) ||
        (m_iState != 1 && m_iSkip == 1)) {
        static_cast<AScriptedCamera *>(TSingleton<ACameraManager>::ms_pSingleton->m_apCameras[ACameraManager::CAMERA_Scripted])->StopAnimation();
        AGameStateController::ms_pSingleton->FadeToBlack(1.0f);
        m_iState = 1;
        m_iSkip = 0;
    }

    AEntityFactory::ms_pSingleton->Tick(a_fDeltaTime, 0);
    APlayerManager::ms_pSingleton->Update(a_fDeltaTime);
    AProjectileManager::GetSingleton()->Tick(a_fDeltaTime);
    AEnemyManager::ms_pSingleton->Tick(a_fDeltaTime);
    g_pLevelEffects->Update(a_fDeltaTime);
    APickupManager::ms_pSingleton->Update(a_fDeltaTime);
    g_pLightManager->UpdateNextLight(a_fDeltaTime);
    AJobQueue::GetInstance()->Update(a_fDeltaTime);
    AMessageBox::ms_pSingleton->Update(a_fDeltaTime);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFlythroughState::OnInsertion()
{
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(ACameraManager::CAMERA_Scripted);
    static_cast<AScriptedCamera *>(TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera())->PlayAnimation(m_oAnimation.m_pBuffer);
    AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
    AEnemyManager::ms_pSingleton->PauseForCutscene(1);
    AInputManager2::ms_pSingleton->SetContext(3);
    SetRenderMask(g_iRenderMask & ~1);
    AGameStateController::ms_pSingleton->SetWidescreen(1, 0.0f);
    AGameState::OnInsertion();
}

void AFlythroughState::OnRemoval()
{
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(ACameraManager::CAMERA_Game);
    AEnemyManager::ms_pSingleton->PauseForCutscene(0);
    AInputManager2::ms_pSingleton->SetContext(2);
    SetRenderMask(g_iRenderMask | 1);
    AGameStateController::ms_pSingleton->SetWidescreen(0, 0.0f);
    AGameStateController::ms_pSingleton->FadeFromBlack(0.5f);
    AGameState::OnRemoval();
}

void AFlythroughState::OnActivate()
{
    AGameState::OnActivate();
}

void AFlythroughState::OnDeactivate()
{
    AGameState::OnDeactivate();
}

TFLOAT AFlythroughState::UnkStripped() { return -1.0f; }
