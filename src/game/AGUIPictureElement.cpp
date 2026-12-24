// An element with a picture in it.
#include <new>
#include "toshi/TMemory.h"
#include "game/AGUIPictureElement.h"

// Removed functions; only their numbers are left.
static TSTRIPPED TFLOAT AGUIPictureElement_Stripped1() { return 0.5f; }
static TSTRIPPED TFLOAT AGUIPictureElement_Stripped2() { return 0.0f; }
static TSTRIPPED TFLOAT AGUIPictureElement_Stripped3(TUINT32 a_uiColour) { return a_uiColour / 255.0f; }

AGUIPictureElement::~AGUIPictureElement()
{
    m_oPicture.RemoveSelf();
}
