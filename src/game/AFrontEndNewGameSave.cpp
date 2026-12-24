// Class AFrontEndNewGameSave: the save state a new game opens.
#include <new>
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
    case 1:
    case -1:
        *m_piResult = 1;
        break;
    case -7:
        *m_piResult = 2;
        break;
    default:
        *m_piResult = 0;
        break;
    }
}

TBOOL AFrontEndNewGameSave::WasControllerRemoved()
{
    return AAutosaveManager::GetSingleton()->m_iCardChanged != 0;
}
