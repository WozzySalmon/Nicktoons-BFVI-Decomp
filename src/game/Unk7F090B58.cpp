// Unit game/Unk7F090B58.cpp.

#include <new>
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TMemory.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2DList.h"
#include "game/AMoviePlayer.h"

class TUnk7F090B58;
template <> class TSingleton<TUnk7F090B58> {
public:
    TSingleton();
    ~TSingleton();

    static TUnk7F090B58 *ms_pSingleton __asm__("lbl_80135318");
};

class TUnk7F090B58 : public TSingleton<TUnk7F090B58> {
public:
    virtual ~TUnk7F090B58();

    T2DynamicVector<AMoviePlayer *> m_oPlayers; // 0x4
    TUINT8 m_aUnk1C[0xC];                       // 0x1c
    void *m_pUnk28;                             // 0x28
};

inline TSingleton<TUnk7F090B58>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk7F090B58 *>(this);
}

inline TSingleton<TUnk7F090B58>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

TUnk7F090B58::~TUnk7F090B58()
{
    T2DynamicVector<AMoviePlayer *>::Iterator it = m_oPlayers.Begin();
    T2DynamicVector<AMoviePlayer *>::Iterator itEnd = m_oPlayers.End();
    while (it != itEnd) {
        delete it.Value();
        ++it;
    }
    m_oPlayers.Clear();
    if (m_pUnk28)
        TFree(m_pUnk28);
}

class TUnk7F091798Node : public T2DList<TUnk7F091798Node>::Node {
};

template TBOOL T2DList<TUnk7F091798Node>::IsEmpty() const;
template TUnk7F091798Node *T2DList<TUnk7F091798Node>::PopBack();
template T2DList<TUnk7F091798Node>::Iterator T2DList<TUnk7F091798Node>::Begin() const;
template T2DList<TUnk7F091798Node>::Iterator T2DList<TUnk7F091798Node>::End() const;
template void T2DList<TUnk7F091798Node>::Unk7F05EC1C();

class TUnk7F091798 {
public:
    TBOOL Unk7F093350();

    TUINT32 m_uiUnk00; // 0x0
    TUINT16 m_uiUnk04; // 0x4
};

TBOOL TUnk7F091798::Unk7F093350()
{
    return (m_uiUnk04 >= 0x15 && m_uiUnk04 <= 0x17) || m_uiUnk04 == 0x19;
}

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

TUnk7F0940CC::TUnk7F0940CC()
{
    m_pUnk04 = TNULL;
    m_pUnk08 = TNULL;
    m_pUnk0C = TNULL;
}

void TUnk7F0940CC::Unk7F094278(TFLOAT a_fDeltaTime)
{
}

struct TUnk7F096A0CState {
    TUINT8 m_aUnk00[0x3C];
    TINT m_iUnk3C;
};

class TUnk7F09427C {
public:
    TINT Unk7F096A0C(TINT a_iValue);

    TUINT8 m_aUnk00[0x1B4];
    TUnk7F096A0CState *m_pUnk1B4;
};

TINT TUnk7F09427C::Unk7F096A0C(TINT a_iValue)
{
    if (m_pUnk1B4->m_iUnk3C == 3)
        return a_iValue * 2;
    return a_iValue * 4;
}
