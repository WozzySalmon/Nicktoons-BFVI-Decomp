// Class ASyncAutosaveState: the TClass object, GetClass, the functions
// the TClass is built from, the constructor and the two virtual overrides.
#include <new>
#include "game/AApplication.h"
#include "game/AAutosaveManager.h"
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"


class ASyncAutosaveState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    ASyncAutosaveState();
    virtual ~ASyncAutosaveState() {};
    virtual TBOOL WasControllerRemoved() { return TTRUE; }
    virtual void OnRemoval();
};

TDEFINE_CLASS_NORUNTIME(ASyncAutosaveState, SaveLoadSKU, 0x10000, 1);

ASyncAutosaveState::ASyncAutosaveState() : SaveLoadSKU(g_oTheApp.m_pSaveFile, TTRUE)
{
}

void ASyncAutosaveState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
    AAutosaveManager::GetSingleton()->OnSaveFinished(GetResult());
}
