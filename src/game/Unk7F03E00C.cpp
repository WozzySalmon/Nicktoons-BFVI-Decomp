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
#include "game/TUnk80135248.h"

class AScriptedCamera {
public:
    TBOOL IsAnimating();
    void StopAnimation();
    void PlayAnimation(const TCHAR *a_szName);
};

class TUnkCameraManager {
public:
    void SetCurrentCamera(TINT a_iIndex) __asm__("SetCurrentCamera__14ACameraManageri");
    AScriptedCamera *GetCurrentCamera() __asm__("GetCurrentCamera__14ACameraManager");

    TUINT8 m_aUnk[0xC];
    AScriptedCamera *m_pCamera;
};

extern TUnkCameraManager *lbl_80135134 __asm__("lbl_80135134");
extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");


extern TINT lbl_80135764 __asm__("lbl_80135764");

void SetRenderMask(TINT a_iValue) __asm__("SetRenderMask__Fi");

TDEFINE_CLASS(AFlythroughState, AGameState, 0x10000, 4);

AFlythroughState::AFlythroughState(const TCHAR *a_szAnimation)
    : m_oAnimation(a_szAnimation), m_iState(0), m_iUnk3C(0)
{
}

AFlythroughState::~AFlythroughState() {}

TBOOL AFlythroughState::OnUpdate(TFLOAT a_fDeltaTime)
{
    switch (m_iState) {
    case 0:
        if (!lbl_80135134->m_pCamera->IsAnimating()) {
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

    if ((lbl_80135098->GetButtonDown(0x20) == 1 && !AGameStateController::ms_pSingleton->IsFading()) ||
        (m_iState != 1 && m_iUnk3C == 1)) {
        lbl_80135134->m_pCamera->StopAnimation();
        AGameStateController::ms_pSingleton->FadeToBlack(1.0f);
        m_iState = 1;
        m_iUnk3C = 0;
    }

    lbl_8013552C->Tick(a_fDeltaTime, 0);
    lbl_8013558C->Update(a_fDeltaTime);
    AProjectileManager::GetSingleton()->Tick(a_fDeltaTime);
    AEnemyManager::ms_pSingleton->Tick(a_fDeltaTime);
    lbl_8013530C->Update(a_fDeltaTime);
    lbl_801355B0->Update(a_fDeltaTime);
    lbl_801355BC->UpdateNextLight(a_fDeltaTime);
    AJobQueue::GetInstance()->Update(a_fDeltaTime);
    lbl_80135248->Update(a_fDeltaTime);
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AFlythroughState::OnInsertion()
{
    lbl_80135134->SetCurrentCamera(1);
    lbl_80135134->GetCurrentCamera()->PlayAnimation(m_oAnimation.m_pBuffer);
    AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
    AEnemyManager::ms_pSingleton->PauseForCutscene(1);
    lbl_80135098->SetContext(3);
    SetRenderMask(lbl_80135764 & ~1);
    AGameStateController::ms_pSingleton->SetWidescreen(1, 0.0f);
    AGameState::OnInsertion();
}

void AFlythroughState::OnRemoval()
{
    lbl_80135134->SetCurrentCamera(0);
    AEnemyManager::ms_pSingleton->PauseForCutscene(0);
    lbl_80135098->SetContext(2);
    SetRenderMask(lbl_80135764 | 1);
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
