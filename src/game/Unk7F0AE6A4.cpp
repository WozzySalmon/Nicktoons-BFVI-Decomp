// Class ASyncAutosaveState: the TClass object, GetClass, the functions
// the TClass is built from, the constructor and the two virtual overrides.
#include <new>
#include "game/AAutosaveManager.h"
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"

extern TUnk7F0A7C60 *lbl_800AD584[] __asm__("lbl_800AD584");

class ASyncAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASyncAutosaveState();
    virtual ~ASyncAutosaveState() {};
    virtual TBOOL Unk7F045AFC() { return TTRUE; }
    virtual void OnRemoval();
};

TDEFINE_CLASS_NORUNTIME(ASyncAutosaveState, SaveLoadSKU, 0x10000, 1);

ASyncAutosaveState::ASyncAutosaveState() : SaveLoadSKU(lbl_800AD584[0], TTRUE)
{
}

void ASyncAutosaveState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    AAutosaveManager::GetSingleton()->OnSaveFinished(Unk26());
}
