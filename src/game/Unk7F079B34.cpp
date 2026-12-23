#include <new>
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "game/T2GUIFont.h"
#include "game/TUnk7F18DC14.h"
#include "game/TUnk7F18DF4C.h"
#include "game/TUnk80135224.h"

extern TUnk80135224 *lbl_80135224;
extern T2GUIFont *lbl_8013521C;

// The time left in a bonus level: a picture, a turning spiral and the seconds
// (0x1DC bytes).
class TUnk7F079B34 : public TUnk7F18BD34 {
public:
    TUnk7F079B34() __asm__("fn_7F079B34");
    virtual ~TUnk7F079B34();

    void Unk7F079D68() __asm__("fn_7F079D68");
    // Shows the time.
    void Unk7F079FAC(TFLOAT a_fTime) __asm__("fn_7F079FAC");

    TUnk7F18DC14 m_oPicture; // 0x54
    TUnk7F18DC14 m_oSpiral;  // 0xCC
    TWCHAR m_wszTime[4];     // 0x144
    TUnk7F18DF4C m_oText;    // 0x14C
    TBOOL m_bUnk1C8;         // 0x1C8
    TFLOAT m_fUnk1CC;        // 0x1CC
    TFLOAT m_fAngle;         // 0x1D0
    TBOOL m_bCreated;        // 0x1D4
    T2GUIFont *m_pFont;      // 0x1D8
};

TUnk7F079B34::TUnk7F079B34()
    : m_bUnk1C8(TFALSE), m_fUnk1CC(0.0f), m_fAngle(0.0f), m_bCreated(TFALSE), m_pFont(lbl_8013521C)
{
}

TUnk7F079B34::~TUnk7F079B34()
{
}

void TUnk7F079B34::Unk7F079D68()
{
    if (m_bCreated) {
        m_bCreated = TFALSE;
        m_oText.RemoveSelf();
        m_oPicture.RemoveSelf();
        m_oSpiral.RemoveSelf();
    }
}

void TUnk7F079B34::Unk7F079FAC(TFLOAT a_fTime)
{
    // The format is "%d" in 16-bit characters (this compiler's L"" has 32-bit ones).
    TINT iTime = TMath::CeilToInt(a_fTime);
    iTime = TMath::Max(iTime, 0);
    TStringManager::String16Format(m_wszTime, 4, (const TWCHAR *)"\0%\0d\0", iTime);
    m_oText.SetTextWidth(m_pFont->GetTextWidth(m_wszTime, lbl_80135224->m_pUnk58->m_fUnk970));
}
