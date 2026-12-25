// Unit 0x7F090B58-0x7F090D4C.
#include <new>
#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TMemory.h"
#include "toshi/T2DynamicVector.h"
#include "game/AMoviePlayer.h"

class AShadowModelManager;

template <> class TSingleton<AShadowModelManager> {
public:
    TSingleton();
    ~TSingleton();

    static AShadowModelManager *ms_pSingleton;
};

class AShadowModelManager : public TSingleton<AShadowModelManager> {
public:
    virtual ~AShadowModelManager();

    // The linker left it out; only its constants are there, and it needed the
    // vector's Clear (the first of the template's functions). What it did is
    // unknown.
    TFLOAT UnkStripped(const TCHAR *&a_rszModel) TSTRIPPED;

    T2DynamicVector<AMoviePlayer *> m_oPlayers; // 0x4
    TUINT8 m_aUnk1C[0xC];                       // 0x1c
    void *m_pBuffer;                             // 0x28
};

AShadowModelManager *TSingleton<AShadowModelManager>::ms_pSingleton = TNULL;

inline TSingleton<AShadowModelManager>::TSingleton()
{
    ms_pSingleton = static_cast<AShadowModelManager *>(this);
}

inline TSingleton<AShadowModelManager>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

TFLOAT AShadowModelManager::UnkStripped(const TCHAR *&a_rszModel)
{
    m_oPlayers.Clear();
    a_rszModel = "data/common/Fx_Shadow.trb";
    return -1.0f;
}

AShadowModelManager::~AShadowModelManager()
{
    T2DynamicVector<AMoviePlayer *>::Iterator it = m_oPlayers.Begin();
    T2DynamicVector<AMoviePlayer *>::Iterator itEnd = m_oPlayers.End();
    while (it != itEnd) {
        delete it.Value();
        ++it;
    }
    m_oPlayers.Clear();
    if (m_pBuffer)
        TFree(m_pBuffer);
}
