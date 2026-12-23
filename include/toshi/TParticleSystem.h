#ifndef TOSHI_TPARTICLESYSTEM_H
#define TOSHI_TPARTICLESYSTEM_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// Toshi's particle system, as in OpenToshi. Code in game/Unk7F0A4938.cpp (not
// written yet).
class TGenericParticles;
class TParticleEffectManager;
class TParticleMaterialManager;
class TParticleMesh;
class TParticleModelManager;

class TParticleSystem {
public:
    enum PARTICLES {
        PARTICLES_TEST,
        PARTICLES_GENERIC,
        PARTICLES_NUMOF
    };

    static TParticleSystem *GetSingleton() { return s_pSingleton; }

    TGenericParticles *CreateParticles(PARTICLES a_eType) __asm__("fn_7F0A50E0");
    void StopParticles(TGenericParticles *a_pParticles) __asm__("fn_7F0A718C");

    const TMatrix44 &GetModelView() __asm__("fn_7F0A72AC");
    void SetModelView(const TMatrix44 &a_rcModelView) __asm__("fn_7F0A72D4");

    static TParticleSystem *s_pSingleton;

    // The system being created or used.
    static TParticleSystem *s_pCreatingSystem;

    // A mesh of a material with room for some of a_iNumVerts vertices, at least
    // a_iMinVerts.
    TParticleMesh *GetMesh(TINT a_iNumVerts, TINT a_iMinVerts, TINT a_iMaterial) __asm__("fn_7F0A5AF0");

    TVector4 *GetWorldPlanes() { return m_aWorldPlanes; }

    TUINT8 m_aUnk00[8];
    TParticleEffectManager *m_pEffectManager;     // 0x8
    TParticleMaterialManager *m_pMaterialManager; // 0xC
    TParticleModelManager *m_pModelManager;       // 0x10
    TUINT8 m_aUnk14[0x6C];                        // 0x14
    TVector4 m_aWorldPlanes[6]; // 0x80: normals and distances
    TINT m_iNumWorldPlanes;     // 0xE0
    TUINT8 m_aUnkE4[0xC];       // 0xE4
    TVector4 m_aOffsets[4]; // 0xF0: the corners of a square facing the camera
    TUINT8 m_aUnk130[0x5C]; // 0x130
    TBOOL m_bUpdated;       // 0x18C
};

#endif
