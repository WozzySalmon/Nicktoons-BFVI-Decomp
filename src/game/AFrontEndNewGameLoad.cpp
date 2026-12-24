// Class AFrontEndNewGameLoad: loads for a new game.
#include <new>
#include "game/AFrontEndSaveStates.h"
#include "toshi/TObject.h"
#include "game/AAutosaveManager.h"

class APreNewGameMenuState;


void OnResult(APreNewGameMenuState *a_pOwner, TINT a_iResult) __asm__("OnResult__20APreNewGameMenuStatei");

TDEFINE_CLASS_NORUNTIME(AFrontEndNewGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndNewGameLoad::AFrontEndNewGameLoad(APreNewGameMenuState *a_pOwner, ASaveFile *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, TTRUE)
{
    m_pOwner = a_pOwner;
}

void AFrontEndNewGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    OnResult(m_pOwner, GetResult());
}

TBOOL AFrontEndNewGameLoad::WasControllerRemoved()
{
    return AAutosaveManager::GetSingleton()->m_iCardChanged != 0;
}
