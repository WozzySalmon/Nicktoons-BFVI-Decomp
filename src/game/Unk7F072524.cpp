// An element with a picture in it.
#include <new>
#include "toshi/TMemory.h"
#include "game/TUnk7F072524.h"

// Removed functions; only their numbers are left.
static TSTRIPPED TFLOAT TUnk7F072524_Stripped1() { return 0.5f; }
static TSTRIPPED TFLOAT TUnk7F072524_Stripped2() { return 0.0f; }
static TSTRIPPED TFLOAT TUnk7F072524_Stripped3(TUINT32 a_uiColour) { return a_uiColour / 255.0f; }

TUnk7F072524::~TUnk7F072524()
{
    m_oPicture.RemoveSelf();
}
