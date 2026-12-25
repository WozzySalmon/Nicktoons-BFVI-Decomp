// A file of which only constants are left: the linker dropped its functions.
#include <new>
#include "toshi/TTextureNames.h"

static TSTRIPPED const TCHAR *ACoconukeAmmoModels_Name(TINT a_iIndex)
{
    return a_iIndex == 0 ? "ALL_coconuke.trb" : "A03_RZAmmo.trb";
}

static TSTRIPPED TFLOAT ACoconukeAmmoModels_MinusOne() { return -1.0f; }
