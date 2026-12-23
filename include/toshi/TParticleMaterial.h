#ifndef TOSHI_TPARTICLEMATERIAL_H
#define TOSHI_TPARTICLEMATERIAL_H

#include "toshi/Defines.h"

class ASysMaterial;
class TUnk7F18585C;

// A material of the particles (0x1C bytes), from the TRB, as in OpenToshi.
class TParticleMaterial {
public:
    enum BLENDMODE {
        BLENDMODE_NORMAL,
        BLENDMODE_ADDITIVE,
        BLENDMODE_2,
        BLENDMODE_3
    };

    void Create();
    void Destroy();

    const TCHAR *m_szName;     // 0x0
    const TCHAR *m_szTexture;  // 0x4
    void *m_pTexture;          // 0x8
    ASysMaterial *m_pMaterial; // 0xC
    TINT m_iUnk10;             // 0x10
    TINT m_iUnk14;             // 0x14
    TUINT32 m_eBlendMode;      // 0x18
};

// The materials of a TRB (0x8 bytes).
class TParticleMaterialManager {
public:
    void Create();
    void Destroy();
    // The number of the material with this name (0 when there is none).
    TINT FindMaterial(const TCHAR *a_szName);

    TINT m_iNumMaterials;            // 0x0
    TParticleMaterial *m_pMaterials; // 0x4
};

#endif
