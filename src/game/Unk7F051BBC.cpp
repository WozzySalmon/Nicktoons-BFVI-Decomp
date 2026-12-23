// Registers class ASaveLoadStartAppState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"

class ASaveLoadStartAppState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASaveLoadStartAppState(TUnk7F0A7C60 *a_pSaveData, TBOOL a_bBackground);
    virtual ~ASaveLoadStartAppState() {};
    virtual void OnRemoval();
};

TDEFINE_CLASS_NORUNTIME(ASaveLoadStartAppState, SaveLoadSKU, 0x10000, 1);

ASaveLoadStartAppState::ASaveLoadStartAppState(TUnk7F0A7C60 *a_pSaveData, TBOOL a_bBackground)
    : SaveLoadSKU(a_pSaveData, a_bBackground)
{
}

void ASaveLoadStartAppState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
}
