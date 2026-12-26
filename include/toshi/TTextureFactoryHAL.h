#ifndef TOSHI_TTEXTUREFACTORYHAL_H
#define TOSHI_TTEXTUREFACTORYHAL_H

#include "toshi/TTextureResourceHAL.h"

// Makes the texture data (one object, g_pTextureFactory), with two of its own: white
// and a chequerboard. Code in toshi/TTextureResourceHAL.cpp.
class TTextureFactoryHAL {
public:
    TTextureFactoryHAL();
    ~TTextureFactoryHAL();
    TTextureResourceHAL *CreateTexture(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags,
                              TUINT a_uiNumMipLevels, void *a_pData, void *a_pPalette1, void *a_pPalette2);

    TUINT8 *m_pUnused00;           // 0x0
    TTextureResourceHAL *m_pWhite;     // 0x4
    TTextureResourceHAL *m_pChecker;     // 0x8
};

extern TTextureFactoryHAL *g_pTextureFactory; // toshi/TTextureResourceHAL.cpp

#endif
