// The buttons that work in a level.
#include <new>
#include "game/AInputMap.h"
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "game/AAutosaveWaitState.h"
#include "game/APlayerEntity.h"
#include "game/ATrophyViewerState.h"
#include "game/GUICommon.h"
#include "game/InGameMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/ALevelInput.h"
#include "game/AGameEventManager.h"
#include "game/AInputManager2.h"
#include "game/APlayerManager.h"
#include "game/AGameStateController.h"


ALevelInput::ALevelInput() {}

ALevelInput::~ALevelInput() {}

TBOOL ALevelInput::Update(TFLOAT a_fDeltaTime)
{
    if (AGameEventManager::ms_pSingleton->m_bShowLoading)
        return TFALSE;
    m_oInput.Update(a_fDeltaTime);

    AInputHelperResult oPause = m_oInput.IsJustDownWithResult(6);
    if (oPause.m_iPressed == TTRUE) {
        APlayer *pPlayer = APlayerManager::ms_pSingleton->FindPlayer(&oPause.m_oController);
        if (pPlayer && pPlayer->m_pPlayer->m_bHuman == TTRUE && !APlayerManager::ms_pSingleton->IsAnyPlayerCelebrating()) {
            g_oTheApp.SetPaused(TTRUE);
            AInGamePauseState *pState = new (g_apPoolBlocks[0]) AInGamePauseState();
            pState->Enter(MENU_Pause);
            AInputManager2::ms_pSingleton->m_oActiveDevice = oPause.m_oController;
            if (TSingleton<AAutosaveManager>::ms_pSingleton->m_eState != AAutosaveManager::STATE_Idle)
                AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AAutosaveWaitState());
        }
    }

    AInputHelperResult oTrophies = m_oInput.IsJustDownWithResult(7);
    if (oTrophies.m_iPressed == TTRUE && AGameEventManager::ms_pSingleton->IsInBaseCamp() == TTRUE) {
        APlayer *pPlayer = APlayerManager::ms_pSingleton->FindPlayer(&oTrophies.m_oController);
        if (pPlayer && pPlayer->m_pPlayer->m_bHuman == TTRUE) {
            g_oTheApp.SetPaused(TTRUE);
            AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) ATrophyViewerState());
            AInputManager2::ms_pSingleton->m_oActiveDevice = oTrophies.m_oController;
        }
    }
    return TFALSE;
}

void ALevelInput::Start()
{
    m_oInput.AddMapping(AInputMap::ACTION_Pause, TFALSE, -1.0f);
    m_oInput.AddMapping(AInputMap::ACTION_Status, TFALSE, -1.0f);
    AGameEventManager::ms_pSingleton->OnLevelInputStart();
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT ALevelInput_Stripped() { return -1.0f; }

void ALevelInput::Stop()
{
    m_oInput.Destroy();
    AGameEventManager::ms_pSingleton->OnLevelInputStop();
}

void ALevelInput::Reset()
{
    m_oInput.ResetJustDown();
}
