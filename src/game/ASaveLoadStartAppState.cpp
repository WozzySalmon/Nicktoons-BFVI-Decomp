// Registers class ASaveLoadStartAppState.
#include <new>
#include "toshi/TObject.h"
#include "game/SaveLoadSKU.h"
#include "game/ASaveLoadStartAppState.h"

TDEFINE_CLASS_NORUNTIME(ASaveLoadStartAppState, SaveLoadSKU, 0x10000, 1);

ASaveLoadStartAppState::ASaveLoadStartAppState(ASaveFile *a_pSaveData, TBOOL a_bBackground)
    : SaveLoadSKU(a_pSaveData, a_bBackground)
{
}

void ASaveLoadStartAppState::OnRemoval()
{
    SaveLoadSKU::OnRemoval();
}
