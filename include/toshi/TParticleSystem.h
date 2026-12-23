#ifndef TOSHI_TPARTICLESYSTEM_H
#define TOSHI_TPARTICLESYSTEM_H

#include "toshi/TMatrix44.h"
#include "toshi/TNodeList.h"
#include "toshi/TPlane.h"
#include "toshi/TVector4.h"

class ASysMesh;
class TGenericParticles;
class TParticleEffectManager;
class TParticleMaterialManager;
class TParticleMesh;
class TParticleModelManager;
class TParticles;
class TTestParticles;
class TTRB;
class TUnk7F087270;

// Toshi's particle system (0x1A0 bytes), as in OpenToshi, where it also takes
// more than one TRB. Code in game/Unk7F0A4938.cpp.
class TParticleSystem {
public:
    enum PARTICLES {
        PARTICLES_TEST,
        PARTICLES_GENERIC,
        PARTICLES_NUMOF
    };

    // The sizes of the shared buffers (elements) and of the effect pool.
    struct ACreateData {
        ACreateData();

        TINT m_iMaxFloats;          // 0x0
        TINT m_iMaxVec4s;           // 0x4
        TINT m_iMaxQuaternions;     // 0x8
        TINT m_iMaxUChars;          // 0xC
        TINT m_iMaxUInts;           // 0x10
        TINT m_iMaxEffectInstances; // 0x14
    };

    // A mesh that particles are written to (0x10 bytes).
    struct AMeshNode : public TNodeList<AMeshNode>::TNode {
        AMeshNode() : m_pMesh(TNULL) {}
        ~AMeshNode();

        ASysMesh *m_pMesh; // 0xC
    };

    // Particles in use or free (0x14 bytes).
    struct TParticlesNode : public TNodeList<TParticlesNode>::TNode {
        TParticlesNode() : m_pParticles(TNULL), m_eType(PARTICLES_NUMOF) {}
        ~TParticlesNode();

        TParticles *m_pParticles; // 0xC
        PARTICLES m_eType;        // 0x10
    };

    typedef void (*t_TexturesCallback)(void *a_pTextures);

    TParticleSystem(const ACreateData &a_rcCreateData);
    ~TParticleSystem();

    static TParticleSystem *GetSingleton() { return s_pSingleton; }

    void Destroy();
    // Gives out free particles, or returns TNULL.
    TParticles *CreateParticles(PARTICLES a_eType);
    // The corners of a square facing the camera.
    void GetParticleOffsets();
    void CreateMeshes();
    void DestroyMeshes();
    // A mesh of a material with room for some of a_uiNumVerts vertices, at
    // least a_uiMinVerts.
    TParticleMesh *GetMesh(TUINT a_uiNumVerts, TUINT a_uiMinVerts, TINT a_iMaterial);
    // Loads "NAME.ttl" (the textures) and "NAME.trb".
    void LoadTRB(const TCHAR *a_szName);
    void LoadTRB(TTRB *a_pTRB, TTRB *a_pTexturesTRB, const TCHAR *a_szName);
    void Create(const ACreateData &a_rcCreateData);
    void SetDetail(TINT a_iDetail);
    void Update(TFLOAT a_fDeltaTime);
    void Render();
    void StopAllParticles();
    void StopParticles(TParticles *a_pParticles);
    const TMatrix44 &GetModelView();
    void SetModelView(const TMatrix44 &a_rcModelView);

    TParticleEffectManager *GetEffectManager() const { return m_pEffectManager; }
    TVector4 *GetWorldPlanes() { return (TVector4 *)m_aWorldPlanes; }

    static TParticleSystem *s_pSingleton;
    // The system being created or used.
    static TParticleSystem *s_pCreatingSystem;

    TTRB *m_pTRB;                                 // 0x0
    TTRB *m_pTexturesTRB;                         // 0x4
    TParticleEffectManager *m_pEffectManager;     // 0x8
    TParticleMaterialManager *m_pMaterialManager; // 0xC
    TParticleModelManager *m_pModelManager;       // 0x10
    TUnk7F087270 *m_pTextures;                    // 0x14
    TNodeList<AMeshNode> m_oUsedMeshes;           // 0x18
    TNodeList<AMeshNode> m_oFreeMeshes;           // 0x28
    TNodeList<TParticlesNode> m_aFreeParticles[PARTICLES_NUMOF]; // 0x38
    TNodeList<TParticlesNode> m_oUsedParticles;   // 0x58
    TParticles *m_apParticles[PARTICLES_NUMOF];   // 0x68: the arrays of each type
    TParticlesNode *m_pAllocedParticleNodes;      // 0x70
    // The frustum's planes, facing in.
    TPlane m_aWorldPlanes[6] __attribute__((aligned(16))); // 0x80
    TINT m_iNumWorldPlanes;                       // 0xE0
    TVector4 m_vOffsetBL __attribute__((aligned(16))); // 0xF0
    TVector4 m_vOffsetBR;                         // 0x100
    TVector4 m_vOffsetTL;                         // 0x110
    TVector4 m_vOffsetTR;                         // 0x120
    TVector4 m_vRight;                            // 0x130: half of the camera's axes
    TVector4 m_vUp;                               // 0x140
    TVector4 m_vForward;                          // 0x150
    TParticleMesh *m_pLockedMeshes;               // 0x160: one of each material
    TINT *m_piMaterialParticles;                  // 0x164: how many each material has
    TINT *m_piMaterialVerts;                      // 0x168
    TINT *m_piUnk16C;                             // 0x16C: one of each model
    TINT *m_piUnk170;                             // 0x170: 2
    TINT m_iDetail;                               // 0x174
    TFLOAT m_fLODStart;                           // 0x178
    TINT m_iMaxParticles;                         // 0x17C: the most vertices
    TINT m_iMaxNumMeshes;                         // 0x180
    TINT m_aiNumSystems[PARTICLES_NUMOF];         // 0x184: the particles of each type
    TBOOL m_bUpdated;                             // 0x18C
    t_TexturesCallback m_fnTexturesLoaded;        // 0x190
    t_TexturesCallback m_fnTexturesDestroyed;     // 0x194
};

#endif
