// Unit 0x7F03D944-0x7F03DB88: AEndLevelSaveState, which saves at the end of a level.
#include <new>
#include "toshi/TObject.h"
#include "game/AEndLevelSaveState.h"
#include "toshi/TSingleton.h"
#include "game/SaveGameMenuStates.h"
#include "game/SaveLoadSKU.h"
#include "game/AApplication.h"
#include "game/AInputHelper.h"
#include "game/AAutosaveManager.h"
#include "game/PoolBlocks.h"
#include "game/APickupStatsDisplay.h"


TDEFINE_CLASS_NORUNTIME(AEndLevelSaveState, SaveLoadSKU, 0x10000, 1);

AEndLevelSaveState::AEndLevelSaveState()
    : SaveLoadSKU(g_oTheApp.m_pSaveFile, TTRUE), m_iUnused2D4(0)
{
}

void AEndLevelSaveState::OnActivate()
{
    SaveLoadSKU::OnActivate();
    g_oTheApp.SetPaused(1);
}

void AEndLevelSaveState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    if (GetResult() == RESULT_CardChanged) {
        AAutosaveManager::GetSingleton()->m_iCardChanged = 2;
        AChangedMemCardConfirmSaveMenuState *pMenu = new (g_apPoolBlocks[0]) AChangedMemCardConfirmSaveMenuState();
        pMenu->Enter(MENU_ChangedMemCard);
    }
}
