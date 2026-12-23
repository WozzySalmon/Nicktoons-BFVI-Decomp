// Registers class AFrontEndLoadGameLoad.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"

class APreLoadGameMenuState;

class APreLoadGameMenuState {
public:
    void Unk7F059228(TBOOL a_bResult) __asm__("Unk7F059228__21APreLoadGameMenuStatei");
};

class AFrontEndLoadGameLoad : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    virtual ~AFrontEndLoadGameLoad() {};

    AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, void *a_pSaveData);
    virtual void OnRemoval();

    TUINT8 m_aUnk[0x2d0];
    APreLoadGameMenuState *m_pMenuState;
};

TDEFINE_CLASS_NORUNTIME(AFrontEndLoadGameLoad, SaveLoadSKU, 0x10000, 1);

AFrontEndLoadGameLoad::AFrontEndLoadGameLoad(APreLoadGameMenuState *a_pMenuState, void *a_pSaveData)
    : SaveLoadSKU(a_pSaveData, TTRUE)
{
    m_pMenuState = a_pMenuState;
}

void AFrontEndLoadGameLoad::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    m_pMenuState->Unk7F059228(Unk26() == 1);
}
