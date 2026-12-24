// The buttons that work in a level.
#include <new>
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "game/AAutosaveWaitState.h"
#include "game/APlayerEntity.h"
#include "game/ATrophyViewerState.h"
#include "game/GUICommon.h"
#include "game/InGameMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F03FFA4.h"
#include "game/TUnk7F086C1C.h"
#include "game/AInputManager2.h"
#include "game/TUnk8013558C.h"
#include "game/AGameStateController.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TUnk7F03FFA4::TUnk7F03FFA4() {}

TUnk7F03FFA4::~TUnk7F03FFA4() {}

TBOOL TUnk7F03FFA4::Update(TFLOAT a_fDeltaTime)
{
    if (lbl_801352C8->m_bShowLoading)
        return TFALSE;
    m_oInput.Update(a_fDeltaTime);

    AInputHelperResult oPause = m_oInput.IsJustDownWithResult(6);
    if (oPause.m_iUnk0 == TTRUE) {
        TUnk7F10E30CEntry *pPlayer = TUnk8013558C::ms_pSingleton->Unk7F10E30C(&oPause.m_oController);
        if (pPlayer && pPlayer->m_pPlayer->m_iUnk120 == TTRUE && !TUnk8013558C::ms_pSingleton->Unk7F10EC08()) {
            g_oTheApp.SetPaused(TTRUE);
            AInGamePauseState *pState = new (g_apPoolBlocks[0]) AInGamePauseState();
            pState->Unk7F050CE4(6);
            AInputManager2::ms_pSingleton->m_oUnk138 = oPause.m_oController;
            if (TSingleton<AAutosaveManager>::ms_pSingleton->m_eState != AAutosaveManager::STATE_Idle)
                AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AAutosaveWaitState());
        }
    }

    AInputHelperResult oTrophies = m_oInput.IsJustDownWithResult(7);
    if (oTrophies.m_iUnk0 == TTRUE && lbl_801352C8->IsInBaseCamp() == TTRUE) {
        TUnk7F10E30CEntry *pPlayer = TUnk8013558C::ms_pSingleton->Unk7F10E30C(&oTrophies.m_oController);
        if (pPlayer && pPlayer->m_pPlayer->m_iUnk120 == TTRUE) {
            g_oTheApp.SetPaused(TTRUE);
            AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) ATrophyViewerState());
            AInputManager2::ms_pSingleton->m_oUnk138 = oTrophies.m_oController;
        }
    }
    return TFALSE;
}

void TUnk7F03FFA4::Start()
{
    m_oInput.AddMapping(6, TFALSE, -1.0f);
    m_oInput.AddMapping(7, TFALSE, -1.0f);
    lbl_801352C8->Unk7F08BAA8();
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F03FFA4_Stripped() { return -1.0f; }

void TUnk7F03FFA4::Stop()
{
    m_oInput.Destroy();
    lbl_801352C8->Unk7F08BAE8();
}

void TUnk7F03FFA4::Reset()
{
    m_oInput.ResetJustDown();
}
