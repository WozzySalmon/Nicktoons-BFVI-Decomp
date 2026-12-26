// Registers class AFrontEndLoadGameLoad.
#include <new>
#include "toshi/TObject.h"
#include "game/AFrontEndSaveStates.h"
#include "game/SaveGameMenuStates.h"

class APreLoadGameMenuState;

TDEFINE_CLASS_NORUNTIME(AFrontEndLoadGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndLoadGameLoad::AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, ASaveFile *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, TTRUE)
{
    m_pMenuState = a_pMenuState;
}

void AFrontEndLoadGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    m_pMenuState->OnLoadResult(GetResult() == RESULT_Done);
}
