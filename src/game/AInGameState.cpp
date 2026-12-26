// A running level.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRenderInterface.h"
#include "game/AInputMap.h"
#include "game/AAINetwork.h"
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "game/AEndLevelMenuState.h"
#include "game/AEnemyManager.h"
#include "game/AFXCompositionManager.h"
#include "game/AGameCamera.h"
#include "game/AInGameState.h"
#include "game/AJobQueue.h"
#include "game/ALight.h"
#include "game/AMovieState.h"
#include "game/APickupData.h"
#include "game/APickupManager.h"
#include "game/AProjectileManager.h"
#include "game/ARenderer.h"
#include "game/ASimpleVOManager.h"
#include "game/AStaticCVars.h"
#include "game/InGameMenuStates.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/SoundFunctions.h"
#include "game/AVibrationManager.h"
#include "game/ACheatManager.h"
#include "game/AWorldLight.h"
#include "game/AMenuBackground.h"
#include "game/APlayerHud.h"
#include "game/ACollisionManager2.h"
#include "game/AGameEventManager.h"
#include "game/ALevelEffects.h"
#include "game/ABonusGame.h"
#include "game/AEntityFactory.h"
#include "game/APlayerDebugDisplay.h"
#include "game/ACharacterLoader.h"
#include "game/ACharacterStreamer.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "game/AMenuVortex.h"
#include "game/AMessageBox.h"
#include "game/AUsePromptManager.h"
#include "game/AEntityIconManager.h"
#include "game/ATerrainInterface.h"
#include "game/AGndMotorManager.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"
#include "game/AEntityFramework.h"



TDEFINE_CLASS(AInGameState, AGameState, 0x0, 16);

AInGameState::AInGameState()
    : m_bEnd(TFALSE), m_iUnused30(0), m_iUnused34(0), m_iState(STATE_Start), m_strLevel(AGameEventManager::ms_pSingleton->GetCurrentLevelName()), m_bHasTarget(TFALSE),
      m_vTarget(TVector4::VEC_ZERO), m_bToMainMenu(TFALSE), m_bLastMovie(TFALSE), m_bFadedIn(TFALSE)
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Game);
    if (!AGameEventManager::ms_pSingleton->IsInBonusLevel() || APlayerManager::ms_pSingleton->m_oPlayers.Size() == 0 || AGameEventManager::ms_pSingleton->IsInSecretBonusLevel())
        APlayerManager::ms_pSingleton->AssignCharacters();
}

AInGameState::~AInGameState() {}

TBOOL AInGameState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_bWaiting) {
        m_fWait -= a_fDeltaTime;
        if (m_fWait <= 0.0f && ATerrainInterface::ms_pSingleton->IsLoaded()) {
            m_bWaiting = TFALSE;
            if (AGameStateController::ms_pSingleton->GetFade() >= 0.98f)
                AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
        }
    } else if (!AGameStateController::ms_pSingleton->IsFading()) {
        m_bFadedIn = TTRUE;
    }

    TBOOL bResult;
    if (AStaticCVars::cvPauseGame.GetBool()) {
        ACheatManager::ms_pSingleton->Update();
        bResult = AGameState::OnUpdate(a_fDeltaTime);
    } else {
        switch (m_iState) {
        case STATE_Start:
            m_iState = STATE_Start2;
            break;
        case STATE_Start2:
            m_iState = STATE_Running;
            break;
        case STATE_Running:
            if (UpdateRunning(a_fDeltaTime) == TTRUE) {
                AGameStateController::ms_pSingleton->FadeToBlack(0.5f);
                m_iState = STATE_FadeOut;
                return TFALSE;
            }
            break;
        case STATE_FadeOut:
            if (AGameStateController::ms_pSingleton->IsFading() == TTRUE)
                return TFALSE;
            AGameStateController::ms_pSingleton->EnableFade(TFALSE);
            AGameStateController::ms_pSingleton->SetFade(0.0f);
            return TTRUE;
        }

        if (!AGameStateController::ms_pSingleton->GetCurrentState()->IsA(&AInGamePauseState::ms_oClass)) {
            AEntityFactory::ms_pSingleton->Tick(a_fDeltaTime, 0);
            APlayerManager::ms_pSingleton->Update(a_fDeltaTime);
            TSingleton<AProjectileManager>::ms_pSingleton->Tick(a_fDeltaTime);
            AEnemyManager::ms_pSingleton->Tick(a_fDeltaTime);
            g_pLevelEffects->Update(a_fDeltaTime);
            APickupManager::ms_pSingleton->Update(a_fDeltaTime);
            g_pLightManager->UpdateNextLight(a_fDeltaTime);
            AGndMotorManager::ms_pSingleton->Update(a_fDeltaTime);
            AJobQueue::ms_Instance->Update(a_fDeltaTime);
            ACheatManager::ms_pSingleton->Update();
            APlayerHud::ms_pSingleton->Update(a_fDeltaTime);
            AMessageBox::ms_pSingleton->Update(a_fDeltaTime);
            AEntityIconManager::ms_pSingleton->Update(a_fDeltaTime);
            AUsePromptManager::ms_pSingleton->Update(a_fDeltaTime);
            bResult = AGameState::OnUpdate(a_fDeltaTime);
        } else {
            bResult = TFALSE;
        }
    }
    return bResult;
}

TBOOL AInGameState::UpdateRunning(TFLOAT a_fDeltaTime)
{
    if (m_bEnd == TTRUE || m_oButtons.Update(a_fDeltaTime) == TTRUE)
        return TTRUE;
    if (AStaticCVars::cvPlayerFollowMouseClick.GetBool())
        UpdateMouseClick();
    TSingleton<AAINetwork>::ms_pSingleton->Unk7F150830(a_fDeltaTime);
    return TFALSE;
}

void AInGameState::OnInsertion()
{
    AMenuVortex::ms_pSingleton->ShowInFront();
    AGameState::OnInsertion();
    if (TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->IsA(&AGameCamera::ms_oClass)) {
        AGameCamera *pCamera = (AGameCamera *)TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
        pCamera->LookAt(TVector4(0.0f, -5.0f, 13.0f, 1.0f), TVector4(0.0f, 0.0f, 0.0f, 1.0f));
        pCamera->Lock(TFALSE);
        pCamera->m_bReset = TTRUE;
    }
    m_oButtons.Start();
    m_pPlayerDebug = new (g_apPoolBlocks[0]) APlayerDebugDisplay();
    m_pPlayerDebug->SetVisible(TFALSE);
    m_pPlayerDebug->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pPlayerDebug);
    APickupData::ms_pSingleton->CreatePickups();
    ACheatManager::ms_pSingleton->Enable(TTRUE, TTRUE);
    APlayerHud::ms_pSingleton->Show();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(APlayerHud::ms_pSingleton);
    ABonusGame::ms_pSingleton->SetLevel(AGameEventManager::ms_pSingleton->m_iLevel);
    ABonusGame::ms_pSingleton->Start(1);
    new AMessageBox();
    APickupManager::ms_pSingleton->ClearLevelCounts();
    AGameEventManager::ms_pSingleton->WalkEvents();
    if (AGameEventManager::ms_pSingleton->IsInBonusLevel() == TTRUE) {
        AGameStateController::ms_pSingleton->FadeFromBlack(1.0f);
        m_bWaiting = TFALSE;
    } else {
        AGameStateController::ms_pSingleton->FadeToBlack(0.0f);
        AGameStateController::ms_pSingleton->SetFade(1.0f);
        m_bWaiting = TTRUE;
        m_fWait = 0.2f;
    }
}

void AInGameState::OnRemoval()
{
    AVibrationManager::ms_pSingleton->Reset();
    APlayerManager::ms_pSingleton->ClearCharacters();
    AGameStateController::ms_pSingleton->EnableFade(TFALSE);
    AGameStateController::ms_pSingleton->SetFade(0.0f);
    AMenuVortex::ms_pSingleton->m_bBehindWorld = TTRUE;
    AMenuVortex::ms_pSingleton->m_fAlpha = 1.0f;
    delete AMessageBox::ms_pSingleton;
    ACheatManager::ms_pSingleton->Enable(TFALSE, TTRUE);
    AMusicManager::ms_pSingleton->StopAll();
    ASimpleVOManager::ms_pSingleton->Stop();
    UnloadLevelSounds();
    delete AGndMotorManager::ms_pSingleton;
    TParticleSystem::s_pSingleton->StopAllParticles();
    AEnemyManager::ms_pSingleton->DestroyPools();
    AEntityFactory::ms_pSingleton->DestroyAllEntities();
    TSingleton<ACameraManager>::ms_pSingleton->Unload();
    TSingleton<AProjectileManager>::ms_pSingleton->DeletePools();
    g_pLevelEffects->DestroyEffects();
    g_pLevelCharacters->ReleaseAll();
    delete g_pLevelCharacters;
    if (g_pLevelStreamer) {
        g_pLevelStreamer->Unload();
        delete g_pLevelStreamer;
    }
    AEntityFramework::Shutdown();
    TSingleton<AFXCompositionManager>::ms_pSingleton->UnLoad();
    ABonusGame::ms_pSingleton->Stop();
    AGameState::OnRemoval();
    m_pPlayerDebug->RemoveSelf();
    delete m_pPlayerDebug;
    TParticleSystem::s_pSingleton->Destroy();
    ATerrainInterface::ms_pSingleton->Destroy();
    delete AWorldLight::ms_pSingleton;
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    AGUIManager::ms_pSingleton->UnloadLibrary(2);
    AGUIManager::ms_pSingleton->UnloadLibrary(3);
    AGUIManager::ms_pSingleton->UnloadLibrary(4);
    AGUIManager::ms_pSingleton->UnloadLibrary(5);
    AGameEventManager::ms_pSingleton->ShowLoading(0);

    AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
    if (pGame->PlayLastMovie()) {
        ARenderer::ms_pSingleton->m_bSkipFrame = TTRUE;
        m_bLastMovie = TTRUE;
    } else if (TSingleton<AMenuBackground>::ms_pSingleton->m_oEndLevel.m_iShow == 1) {
        AEndLevelMenuState *pState = new (g_apPoolBlocks[0]) AEndLevelMenuState(m_strLevel);
        if (m_bToMainMenu == TTRUE)
            pState->SetToMainMenu();
        AGameStateController::ms_pSingleton->PushState(pState);
    } else if (!pGame->DoLastEvent()) {
        m_bToMainMenu = TTRUE;
        AMainMenuState *pState = new (g_apPoolBlocks[0]) AMainMenuState();
        pState->Enter(MENU_Main);
    }

    if (m_bEnd && !m_bToMainMenu && !ABonusGame::ms_pSingleton->m_bKeepRound) {
        pGame->SaveNextLevel();
        TINT iSecretBonus = pGame->GetSecretBonus();
        if (TSingleton<AAutosaveManager>::ms_pSingleton->m_bEnabled && !iSecretBonus) {
            if (!m_bLastMovie)
                pGame->ShowEndLevelSave();
            else
                ((AMovieState *)AGameStateController::ms_pSingleton->GetCurrentState())->m_bAutosaves = 1;
        }
    }
    ARenderer::ms_pSingleton->SetBackgroundColour(0, 0, 0);
    g_oTheApp.SetPaused(TFALSE);
    m_oButtons.Stop();
}

void AInGameState::OnActivate()
{
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_Game);
    m_oButtons.Reset();
    g_oTheApp.SetRenderWorld(TTRUE);
    g_oTheApp.SetPaused(AStaticCVars::cvPauseGame.GetBool());
    AGameState::OnActivate();
    AWorldLight *pLight = AWorldLight::ms_pSingleton;
    ARenderer::ms_pSingleton->SetBackgroundColour(TMath::Round(pLight->m_pMain->m_pBackground[0] * 255.0f), TMath::Round(pLight->m_pMain->m_pBackground[1] * 255.0f), TMath::Round(pLight->m_pMain->m_pBackground[2] * 255.0f));
    APlayerManager::ms_pSingleton->MarkButtonsUsed();
    ARenderer::ms_pSingleton->m_oAmbientColour = *(ARenderer::Colour *)pLight->m_pMain->m_pColour;
}

void AInGameState::OnDeactivate()
{
    AVibrationManager::ms_pSingleton->Reset();
    AGameState::OnDeactivate();
}

void AInGameState::UpdateMouseClick()
{
    if (AInputManager2::ms_pSingleton->Unk7F00A9E4()) {
        TVector2 vScreen;
        TVector4 vOrigin(TVector4::VEC_ZERO);
        TVector4 vDirection(TVector4::VEC_ZERO);
        TINT iX, iY;
        AInputManager2::ms_pSingleton->GetCursorXY(&iX, &iY);
        vScreen.x = iX;
        vScreen.y = iY;
        ARenderer::ms_pSingleton->GetScreenRay(TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera(), vScreen, vOrigin.AsVector3(), vDirection.AsVector3());
        TFLOAT fDistance = 1000.0f;
        if (ACollisionManager2::ms_pSingleton->CollideRaySolidFast(vOrigin, vDirection, fDistance, TNULL, TNULL, 0, -177, 0x27)) {
            m_vTarget = vOrigin + vDirection * fDistance;
            m_bHasTarget = TTRUE;
        } else {
            m_bHasTarget = TFALSE;
        }
    }
}

TBOOL AInGameState::WasControllerRemoved()
{
    return AStaticCVars::cvPauseGame.GetBool();
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT AInGameState_Stripped() { return -1.0f; }
