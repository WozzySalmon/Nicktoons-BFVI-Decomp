// Unit 0x7F090B58-0x7F090D4C.
#include <new>
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TMemory.h"
#include "toshi/T2DynamicVector.h"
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

    // The linker left it out; only its constants are there, and it needed the
    // vector's Clear (the first of the template's functions). What it did is
    // unknown.
    TFLOAT UnkStripped(const TCHAR *&a_rszModel) TSTRIPPED;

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

TFLOAT TUnk7F090B58::UnkStripped(const TCHAR *&a_rszModel)
{
    m_oPlayers.Clear();
    a_rszModel = "data/common/Fx_Shadow.trb";
    return -1.0f;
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
