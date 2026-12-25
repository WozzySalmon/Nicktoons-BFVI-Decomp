// Unit 0x7F079A98-0x7F079B34: a HUD element, the coconut ammo counter by its
// textures' names. Only its destructor is left.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AGUIPicture.h"

class ACoconukeAmmoHud : public T2GUIElement {
public:
    virtual ~ACoconukeAmmoHud();

    AGUIPicture m_oPicture1;  // 0x54
    AGUIPicture m_oPicture2; // 0x1C0
    AGUIPolygon m_oPolygon; // 0x32C
};

// The linker left these functions out; only their constants are left of them.
static TSTRIPPED void ACoconukeAmmoHud_Stripped1(TFLOAT *a_pOut, const TCHAR **a_pszOut, TINT a_iValue)
{
    a_pszOut[0] = "ALL_coconuke.trb";
    a_pszOut[1] = "A03_RZAmmo.trb";
    a_pOut[0] = 255.0f;
    a_pOut[1] = 0.0f;
    a_pOut[2] = (TFLOAT)a_iValue;
}
static TSTRIPPED void ACoconukeAmmoHud_Stripped2(TFLOAT *a_pOut, TINT a_iValue)
{
    a_pOut[0] = (TFLOAT)a_iValue;
    a_pOut[1] = 0.5f;
    a_pOut[2] = 0.0f;
    a_pOut[3] = -1.0f;
}

ACoconukeAmmoHud::~ACoconukeAmmoHud()
{
    m_oPicture2.RemoveSelf();
    m_oPolygon.RemoveSelf();
    m_oPicture1.RemoveSelf();
}
