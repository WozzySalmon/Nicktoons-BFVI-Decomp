// Class AFrontEndNewGameLoad: loads for a new game.
#include <new>
#include "game/AFrontEndSaveStates.h"
#include "toshi/TObject.h"
#include "game/AAutosaveManager.h"

class APreNewGameMenuState;


void fn_7F058090(APreNewGameMenuState *a_pOwner, TINT a_iResult) __asm__("Unk7F058090__20APreNewGameMenuStatei");

TDEFINE_CLASS_NORUNTIME(AFrontEndNewGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndNewGameLoad::AFrontEndNewGameLoad(APreNewGameMenuState *a_pOwner, TUnk7F0A7C60 *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, TTRUE)
{
    m_pOwner = a_pOwner;
}

void AFrontEndNewGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    fn_7F058090(m_pOwner, Unk26());
}

TBOOL AFrontEndNewGameLoad::WasControllerRemoved()
{
    return AAutosaveManager::GetSingleton()->m_iUnk35C != 0;
}
