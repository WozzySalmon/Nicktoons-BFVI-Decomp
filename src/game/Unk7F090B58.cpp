// Unit 0x7F090B58-0x7F091798.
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

class TUnk7F091798Node : public T2DList<TUnk7F091798Node>::Node {
};

template TBOOL T2DList<TUnk7F091798Node>::IsEmpty() const;

template TUnk7F091798Node *T2DList<TUnk7F091798Node>::PopBack();

template T2DList<TUnk7F091798Node>::Iterator T2DList<TUnk7F091798Node>::Begin() const;

template T2DList<TUnk7F091798Node>::Iterator T2DList<TUnk7F091798Node>::End() const;

template void T2DList<TUnk7F091798Node>::Unk7F05EC1C();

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
