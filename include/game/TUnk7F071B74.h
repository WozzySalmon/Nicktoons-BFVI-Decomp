#ifndef GAME_TUNK7F071B74_H
#define GAME_TUNK7F071B74_H

#include "game/TUnk7F18BD34.h"

// A GUI text element (0x174 bytes). fn_7F06FFA8's class derives from it.
class TUnk7F071B74 : public TUnk7F18BD34 {
public:
    TUnk7F071B74() __asm__("fn_7F071B74");
    TUnk7F071B74(void *a_pFont) __asm__("fn_7F071C4C");
    virtual ~TUnk7F071B74();

    void Unk7F071E48(const TWCHAR *a_wszText, TBOOL a_bUnk) __asm__("fn_7F071E48");
    void Unk7F071E7C(TBOOL a_bUnk) __asm__("fn_7F071E7C");
    void Unk7F066BF0(TFLOAT a_fUnk) __asm__("SetElementScale__FP12TUnk7F18BD34f");
    void Unk7F071EA0(TBOOL a_bUnk) __asm__("fn_7F071EA0");
    void Unk7F071EC4(TUINT32 a_uiFlag, TBOOL a_bSet) __asm__("fn_7F071EC4");
    // The size its text needs.
    void Unk7F18E044(TFLOAT *a_pfWidth, TFLOAT *a_pfHeight) __asm__("fn_7F18E044");
    void Unk7F18DFF8(void *a_pFont) __asm__("fn_7F18DFF8");
    void SetFont(void *a_pFont, TFLOAT a_fWidth) __asm__("fn_7F18DFF8");
    void Unk7F072054(void *a_pAnim, void *a_pTarget) __asm__("Unk7F072054__12TUnk7F071B74Pvi");
    void Unk7F072078(void *a_pAnim, void *a_pTarget) __asm__("Unk7F072078__12TUnk7F071B74Pvi");

    TUINT8 m_aUnk54[0x2C];
    TUINT8 m_aUnk80[0x78];  // 0x80: a TUnk7F06F378
    TUINT8 m_aUnkF8[0x78];  // 0xF8: a TUnk7F070970
    TUINT8 m_uiUnk170;      // 0x170
};

#endif
