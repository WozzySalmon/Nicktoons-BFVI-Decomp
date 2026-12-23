#ifndef TOSHI_TGENERICPARTICLESSETTINGS_H
#define TOSHI_TGENERICPARTICLESSETTINGS_H

#include "toshi/TVector3.h"

class TParticleInit;
class TParticleAffector;
class TParticleKeyframeTimeline;
class TGenericParticles;

// RENDERSTYLE_QUAD: the random start rotations of the quads.
struct TQuadRenderSettings {
    void Init();

    TINT m_iNumRotations;     // 0x0 (at most 16)
    TFLOAT m_fMinRotation;    // 0x4
    TFLOAT m_fMaxRotation;    // 0x8
    TFLOAT m_afRotations[16]; // 0xC (filled by Init)
    TINT m_bFacing;           // 0x4C: 0: the quads face the camera
};

// RENDERSTYLE_BILLBOARDQUAD: the quads rotate around an axis (0xF4 bytes).
struct TBillboardQuadRenderSettings {
    void Init();

    TVector3 m_vUp;            // 0x0
    TVector3 m_vForward;       // 0xC
    TINT16 m_iNumRotations;    // 0x18
    TUINT8 m_uiFlags;          // 0x1A
    TUINT8 m_uiUnk1B;          // 0x1B
    TFLOAT m_fMinX;            // 0x1C
    TFLOAT m_fMaxX;            // 0x20
    TFLOAT m_fMinY;            // 0x24
    TFLOAT m_fMaxY;            // 0x28
    TFLOAT m_fMinZ;            // 0x2C
    TFLOAT m_fMaxZ;            // 0x30
    TFLOAT m_afRotationsX[16]; // 0x34 (filled by Init)
    TFLOAT m_afRotationsY[16]; // 0x74
    TFLOAT m_afRotationsZ[16]; // 0xB4
};

// RENDERSTYLE_SPARKS (0x14 bytes)
struct TSparkRenderSettings {
    TFLOAT m_fUnk00;      // 0x0
    TFLOAT m_fLength;     // 0x4: forwards
    TFLOAT m_fTailLength; // 0x8: backwards
    TFLOAT m_fUnk0C;      // 0xC
    TFLOAT m_fWidth;      // 0x10
};

// RENDERSTYLE_RIBBON
struct TRibbonRenderSettings {
    TUINT32 m_bAttachToEmitter; // 0x0: the youngest particle is kept at the emitter
    TVector3 m_vUp;             // 0x4
    TUINT8 m_uiUpDir;           // 0x10
    TUINT8 m_uiForwardDir;      // 0x11: 0: none
};

// A constant (colour or size) that the vertices of all particles use, from the
// start to the end of their life (0x24 bytes).
struct TGenericParticlesConstant {
    TUINT32 m_uiUnk00;     // 0x0
    TUINT32 m_uiStart;     // 0x4 (a colour, or a float for the size)
    TUINT32 m_auiUnk08[3]; // 0x8
    TUINT32 m_uiEnd;       // 0x14
    TUINT32 m_auiUnk18[3]; // 0x18
};

// The settings of generic particles (0x94 bytes), as in OpenToshi, where they
// also have a version, list links and a fifth style of quads.
class TGenericParticlesSettings {
public:
    enum RENDERSTYLE {
        RENDERSTYLE_QUAD,
        RENDERSTYLE_BILLBOARDQUAD,
        RENDERSTYLE_SPARKS,
        RENDERSTYLE_RIBBON,
        RENDERSTYLE_MESH
    };

    // m_uiFlags
    enum {
        FLAGS_ROTATIONS = 0x4, // random start rotations
        FLAGS_LIGHTING = 0x8,  // the colours are lit
        FLAGS_CREATED = 0x80000000
    };

    void Create();
    // Initialises particles a_iStartParticle to a_iEndParticle. a_bInitLife: also gives them their life.
    void InitParticles(TGenericParticles *a_pParticles, TINT a_iStartParticle, TINT a_iEndParticle, TBOOL a_bInitLife);
    // The colours of the TRBs to the platform's.
    static TUINT32 ConvertColourToSKUColour(TUINT32 a_uiColour);

    TBOOL HasFlag(TUINT32 a_uiFlag) const TSTRIPPED;
    TBOOL HasBuffer(TUINT32 a_uiBuffer) const TSTRIPPED;

    const TCHAR *m_szName;                  // 0x0
    const TCHAR *m_szMaterial;              // 0x4
    const TCHAR *m_szModel;                 // 0x8 (RENDERSTYLE_MESH)
    TINT m_iNumParticles;                   // 0xC
    TFLOAT m_fUnk10;                        // 0x10
    TFLOAT m_fLODDistance;                  // 0x14
    TINT16 m_iMinParticles;                 // 0x18
    TUINT8 m_bAveragePosition;              // 0x1A: the bounding sphere's centre is the particles' average position
    TUINT8 m_bDynamicRadius;                // 0x1B: the bounding sphere's radius is computed from the particles
    TFLOAT m_fRadius;                       // 0x1C
    TINT m_iMaterial;                       // 0x20
    TINT m_iModel;                          // 0x24: the number of the model
    TFLOAT m_fLightScale;                   // 0x28 (FLAGS_LIGHTING: the light colour's share)
    TUINT32 m_auiUnk2C[2];                  // 0x2C
    TUINT32 m_uiFlags;                      // 0x34
    TUINT32 m_uiBuffers;                    // 0x38: which buffers the particles have (TGenericParticles::FLAGS_*)
    TINT m_eRenderStyle;                    // 0x3C
    TParticleAffector *m_pAffectors;        // 0x40
    TParticleInit *m_pPositionInit;         // 0x44
    TParticleInit *m_pVelocityInit;         // 0x48
    TParticleInit *m_pLifeLostInit;         // 0x4C
    TParticleInit *m_pMassInit;             // 0x50
    TParticleInit *m_pSizeInit;             // 0x54
    TParticleInit *m_pUVInit;               // 0x58
    TParticleInit *m_pColourInit;           // 0x5C
    TGenericParticlesConstant *m_pConstColour; // 0x60
    TGenericParticlesConstant *m_pConstSize; // 0x64
    TQuadRenderSettings *m_pQuadSettings;   // 0x68
    TBillboardQuadRenderSettings *m_pBillboardSettings; // 0x6C
    TSparkRenderSettings *m_pSparkSettings; // 0x70
    TRibbonRenderSettings *m_pRibbonSettings; // 0x74
    TParticleKeyframeTimeline *m_pKeys78;   // 0x78
    TParticleKeyframeTimeline *m_pColourKeys; // 0x7C
    TParticleKeyframeTimeline *m_pMassKeys; // 0x80
    TParticleKeyframeTimeline *m_pKeys84;   // 0x84
    TParticleKeyframeTimeline *m_pSizeKeys; // 0x88
    TParticleKeyframeTimeline *m_pUVKeys;   // 0x8C
    TParticleKeyframeTimeline *m_pEventKeys; // 0x90
};

inline TBOOL TGenericParticlesSettings::HasFlag(TUINT32 a_uiFlag) const
{
    return (m_uiFlags & a_uiFlag) != 0;
}

inline TBOOL TGenericParticlesSettings::HasBuffer(TUINT32 a_uiBuffer) const
{
    return (m_uiBuffers & a_uiBuffer) != 0;
}

#endif
