// Unit 0x7F079A98-0x7F079B34: a HUD element, the coconut ammo counter by its
// textures' names. Only its destructor is left.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk7F0703CC.h"

class TUnk7F079A98 : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F079A98();

    TUnk7F0703CC m_oUnk54;  // 0x54
    TUnk7F0703CC m_oUnk1C0; // 0x1C0
    TUnk7F0701C0 m_oUnk32C; // 0x32C
};

// The linker left these functions out; only their constants are left of them.
static TSTRIPPED void TUnk7F079A98_Stripped1(TFLOAT *a_pOut, const TCHAR **a_pszOut, TINT a_iValue)
{
    a_pszOut[0] = "ALL_coconuke.trb";
    a_pszOut[1] = "A03_RZAmmo.trb";
    a_pOut[0] = 255.0f;
    a_pOut[1] = 0.0f;
    a_pOut[2] = (TFLOAT)a_iValue;
}
static TSTRIPPED void TUnk7F079A98_Stripped2(TFLOAT *a_pOut, TINT a_iValue)
{
    a_pOut[0] = (TFLOAT)a_iValue;
    a_pOut[1] = 0.5f;
    a_pOut[2] = 0.0f;
    a_pOut[3] = -1.0f;
}

TUnk7F079A98::~TUnk7F079A98()
{
    m_oUnk1C0.RemoveSelf();
    m_oUnk32C.RemoveSelf();
    m_oUnk54.RemoveSelf();
}
