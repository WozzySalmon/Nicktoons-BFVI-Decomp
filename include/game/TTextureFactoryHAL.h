#ifndef GAME_TTEXTUREFACTORYHAL_H
#define GAME_TTEXTUREFACTORYHAL_H

#include "game/TTextureResourceHAL.h"

// Makes the texture data (one object, g_pTextureFactory), with two of its own: white
// and a chequerboard. Code in game/TTextureResourceHAL.cpp.
class TTextureFactoryHAL {
public:
    TTextureFactoryHAL();
    ~TTextureFactoryHAL();
    TTextureResourceHAL *CreateTexture(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                              TUINT a_ui5, void *a_pData, void *a_pUnk0, void *a_pUnk1);

    TUINT8 *m_pUnused00;           // 0x0
    TTextureResourceHAL *m_pWhite;     // 0x4
    TTextureResourceHAL *m_pChecker;     // 0x8
};

#endif
