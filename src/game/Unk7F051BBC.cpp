// Registers class ASaveLoadStartAppState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"

class TUnk7F240314;

class ASaveLoadStartAppState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASaveLoadStartAppState(TUnk7F240314 *a_pSaveData, TBOOL a_bBackground);
    virtual ~ASaveLoadStartAppState() {};
    virtual void OnRemoval();

    TUINT8 m_aUnk[0x2d0];
};

TDEFINE_CLASS_NORUNTIME(ASaveLoadStartAppState, SaveLoadSKU, 0x10000, 1);

ASaveLoadStartAppState::ASaveLoadStartAppState(TUnk7F240314 *a_pSaveData, TBOOL a_bBackground)
    : SaveLoadSKU(a_pSaveData, a_bBackground)
{
}

void ASaveLoadStartAppState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
}
