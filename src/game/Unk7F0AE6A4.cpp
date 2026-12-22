// Class ASyncAutosaveState: the TClass object, GetClass, the functions
// the TClass is built from, the constructor and the two virtual overrides.
#include <new>
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"

extern void *lbl_800AD584[] __asm__("lbl_800AD584");
extern void *lbl_801354F0 __asm__("lbl_801354F0");

void fn_7F0ADED8(void *a_pUnk, TINT a_iUnk) __asm__("fn_7F0ADED8");

class ASyncAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASyncAutosaveState();
    virtual ~ASyncAutosaveState() {};
    virtual TBOOL Unk5() { return TTRUE; }
    virtual void OnRemoval();

    TUINT8 m_aUnk[0x2d0];
};

TDEFINE_CLASS_NORUNTIME(ASyncAutosaveState, SaveLoadSKU, 0x10000, 1);

ASyncAutosaveState::ASyncAutosaveState() : SaveLoadSKU(lbl_800AD584[0], TTRUE)
{
}

void ASyncAutosaveState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    fn_7F0ADED8(lbl_801354F0, Unk26());
}
