// Class AFrontEndNewGameSave: the save state a new game opens.
#include <new>
#include "game/SaveGameMenuStates.h"
#include "game/AAutosaveManager.h"
#include "game/AFrontEndSaveStates.h"
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "game/ARenderer.h"


TDEFINE_CLASS_NORUNTIME(AFrontEndNewGameSave, SaveLoadSKU, 0x10000, 1);

AFrontEndNewGameSave::AFrontEndNewGameSave(TINT *a_piResult, ASaveFile *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, 1)
{
    m_piResult = a_piResult;
    m_pGivenSaveData = a_pSaveData;
}

void AFrontEndNewGameSave::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    ARenderer::ms_pSingleton->m_bSkipFrame = 1;

    switch (GetResult()) {
    case RESULT_Done:
    case RESULT_CardUnusable:
        *m_piResult = ANewGameSaveMenuState::SAVE_Done;
        break;
    case RESULT_CardChanged:
        *m_piResult = ANewGameSaveMenuState::SAVE_CardChanged;
        break;
    default:
        *m_piResult = ANewGameSaveMenuState::SAVE_Failed;
        break;
    }
}

TBOOL AFrontEndNewGameSave::WasControllerRemoved()
{
    return AAutosaveManager::GetSingleton()->m_iCardChanged != 0;
}
