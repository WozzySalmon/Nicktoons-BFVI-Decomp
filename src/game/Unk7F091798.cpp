// Unit 0x7F091798-0x7F09427C: the FX compositions (OpenToshi's FXComposition folder).
#include <new>
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TMemory.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2DList.h"
#include "game/AMoviePlayer.h"

class TUnk7F091798 {
public:
    TBOOL Unk7F093350();

    TUINT32 m_uiUnk00; // 0x0
    TUINT16 m_uiUnk04; // 0x4
};

class TUnk7F0940CC;

template <> class TSingleton<TUnk7F0940CC> {
public:
    TSingleton();
    ~TSingleton();

    static TUnk7F0940CC *ms_pSingleton __asm__("lbl_80135320");
};

class TUnk7F0940CC : public TSingleton<TUnk7F0940CC> {
public:
    TUnk7F0940CC();
    void Unk7F094278(TFLOAT a_fDeltaTime);

    void *m_pUnk04; // 0x4
    void *m_pUnk08; // 0x8
    void *m_pUnk0C; // 0xc
};

inline TSingleton<TUnk7F0940CC>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk7F0940CC *>(this);
}

inline TSingleton<TUnk7F0940CC>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

TBOOL TUnk7F091798::Unk7F093350()
{
    return (m_uiUnk04 >= 0x15 && m_uiUnk04 <= 0x17) || m_uiUnk04 == 0x19;
}

TUnk7F0940CC::TUnk7F0940CC()
{
    m_pUnk04 = TNULL;
    m_pUnk08 = TNULL;
    m_pUnk0C = TNULL;
}

void TUnk7F0940CC::Unk7F094278(TFLOAT a_fDeltaTime)
{
}
