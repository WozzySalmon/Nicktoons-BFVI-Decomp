// Registers class AFrontEndLoadGameLoad.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/AFrontEndSaveStates.h"

class APreLoadGameMenuState;

class APreLoadGameMenuState {
public:
    void OnLoadResult(TBOOL a_bResult) __asm__("OnLoadResult__21APreLoadGameMenuStatei");
};

TDEFINE_CLASS_NORUNTIME(AFrontEndLoadGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndLoadGameLoad::AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, TUnk7F0A7C60 *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, TTRUE)
{
    m_pMenuState = a_pMenuState;
}

void AFrontEndLoadGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    m_pMenuState->OnLoadResult(GetResult() == 1);
}
