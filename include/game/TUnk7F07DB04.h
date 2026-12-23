#ifndef GAME_TUNK7F07DB04_H
#define GAME_TUNK7F07DB04_H

#include "toshi/TVector4.h"

class TObject;
class TUnk7F082750;
class TUnkEffect;

// What a line or box hit.
struct TUnk7F07C0D8Hit {
    TUINT8 m_aUnk00[0x88];
    TObject *m_pObject; // 0x88
    TUINT8 m_aUnk8C[0x4];
    TINT m_iType;       // 0x90
};

// The object at lbl_80135258: the collision world.
class TUnk7F07DB04 {
public:
    TUnk7F07C0D8Hit *Unk7F07C0D8(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnkEffect *a_pUnk, TINT a_iUnk1,
                                 TINT a_iUnk2, TINT a_iMask, TINT a_iUnk3) __asm__("fn_7F07C0D8");
    // Moves a box along a direction: TTRUE if it hits something, with the
    // distance and the normal.
    TBOOL Unk7F07C420(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT a_fUnk,
                      TFLOAT &a_rfDistance, TVector4 &a_rvNormal, void *a_pUnk1, void *a_pUnk2, TINT a_iUnk1, TINT a_iUnk2,
                      TUINT32 a_uiMask, TINT a_iUnk3) __asm__("fn_7F07C420");
    void Unk7F07DB04(TUnk7F082750 *a_pUnk) __asm__("fn_7F07DB04");
};

#endif
