#ifndef GAME_TUNK7F07DB04_H
#define GAME_TUNK7F07DB04_H

#include "toshi/T2DList.h"
#include "toshi/TSingleton.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F082750.h"

class TUnk7F07A97C;

class TUnk7F07DB04;
template <>
class TSingleton<TUnk7F07DB04> {
public:
    TSingleton();
    ~TSingleton();
    static TUnk7F07DB04 *GetSingleton() { return ms_pSingleton; }
    static TUnk7F07DB04 *ms_pSingleton __asm__("lbl_80135258");
};

// The object at lbl_80135258: the collision world.
class TUnk7F07DB04 : public TSingleton<TUnk7F07DB04> {
public:
    TUnk7F07DB04();
    virtual ~TUnk7F07DB04();

    TUnk7F082750 *Unk7F07C0D8(const TVector4 &a_rcFrom, const TVector4 &a_rcTo, TUnk7F082750 *a_pUnk,
                              TUnk7F07A97C *a_pFilter, TINT a_iUnk2, TINT a_iMask, TINT a_iUnk3) __asm__("fn_7F07C0D8");
    // The first thing a ray hits; the range goes in and the distance out.
    TUnk7F082750 *Unk7F07D228(const TVector4 &a_rcStart, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                              TUnk7F082750 *a_pIgnore, TUnk7F07A97C *a_pFilter, TINT a_iUnk, TINT a_iMask, TINT a_iUnk2)
        __asm__("fn_7F07D228");
    // Moves a box along a direction: TTRUE if it hits something, with the
    // distance and the normal.
    TBOOL Unk7F07C420(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT a_fUnk,
                      TFLOAT &a_rfDistance, TVector4 &a_rvNormal, void *a_pUnk1, void *a_pUnk2, TINT a_iUnk1, TINT a_iUnk2,
                      TUINT32 a_uiMask, TINT a_iUnk3) __asm__("fn_7F07C420");
    void Unk7F07DB04(TUnk7F082750 *a_pUnk) __asm__("fn_7F07DB04");

    T2DList<TUnk7F082750> m_oList; // 0x0
};

inline TSingleton<TUnk7F07DB04>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk7F07DB04 *>(this);
}

inline TSingleton<TUnk7F07DB04>::~TSingleton()
{
    ms_pSingleton = TNULL;
}


#endif
