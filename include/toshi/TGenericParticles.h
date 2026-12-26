#ifndef TOSHI_TGENERICPARTICLES_H
#define TOSHI_TGENERICPARTICLES_H

#include "toshi/TGenericParticlesSettings.h"
#include "toshi/TMatrix44.h"
#include "toshi/TParticleKeyframe.h"
#include "toshi/TParticles.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"

// The particles of a TGenericParticlesSettings (0x220 bytes), as in OpenToshi.
// Code in toshi/TGenericParticles.cpp.
class TGenericParticles : public TParticles {
public:
    // m_uiFlags: the buffers the particles have (TGenericParticlesSettings's
    // m_uiBuffers) and the owner's flags.
    enum {
        FLAGS_POSITION = 0x1,
        FLAGS_VELOCITY = 0x2,
        FLAGS_LIFE = 0x10, // m_afLife and m_afLifeLostPerSec
        FLAGS_MASS = 0x40,
        FLAGS_SIZE = 0x80,
        FLAGS_UVINDEX = 0x100,
        FLAGS_COLOUR = 0x200,
        FLAGS_FORWARD = 0x400,
        FLAGS_KEEPALIVE = 0x10000000,
        FLAGS_TRANSWITHXFORM = 0x20000000,
        FLAGS_TRANSROTWITHXFORM = 0x40000000,
        FLAGS_REEMIT = 0x80000000 // dead particles are emitted again
    };

    enum {
        MAX_ROTATIONS = 16
    };

    // With a constructor: this class's runs one for each of the four, but
    // TParticleEffectInstance's has none.
    struct State : TParticleKeyframeState {
        State() {}
    };

    typedef void (*t_FinishedCallback)(TGenericParticles *a_pParticles, void *a_pUserData);
    typedef TFLOAT (*t_GetSizeFn)(TGenericParticles *a_pParticles, TINT a_iParticle);

    TGenericParticles();
    virtual ~TGenericParticles();
    virtual void Initialise();
    virtual void Deinitialise();
    virtual TINT GetVertsPerNumParticles(TINT a_iNumParticles);
    virtual void SetNumRenderingParticles(TINT a_iNumParticles);
    virtual void SetNumParticles(TINT a_iNumParticles);
    virtual void Render();
    virtual TBOOL Update(TFLOAT a_fDeltaTime);

    void SetSettings(TGenericParticlesSettings *a_pSettings);
    void SetTransform(const TMatrix44 &a_rcTransform);
    // Initialises particles a_iStart to a_iEnd. a_fTimeOffset: they are this
    // much older; a_fBlend: the share of the way from the last transform.
    void InitParticles(TINT a_iStart, TINT a_iEnd, TFLOAT a_fTimeOffset, TBOOL a_bInitLife, TFLOAT a_fBlend);
    void InitRotations();
    void UpdateRotations(TFLOAT a_fDeltaTime);
    void UpdateLighting();
    void RenderVertsRibbon(t_SetVertsFn a_fnSetPosition, t_SetVertsFn a_fnSetUV, t_SetVertsFn a_fnSetColour, t_SetIndicesFn a_fnSetIndices, TParticles *a_pParticles);
    void RenderVertsMesh();

    TBOOL HasFlag(TUINT32 a_uiFlag) const TSTRIPPED;
    TParticleFloatBuffer &GetSizes() TSTRIPPED;
    const TMatrix44 &GetTransform() const TSTRIPPED;

    // The vertex writers (TParticles::t_SetVertsFn), picked by Initialise from
    // the settings.
    // The TSTRIPPED ones are OpenToshi's: the game has only their constants.
    static void SetPosition(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles) TSTRIPPED;
    static void SetPositionSizeBlend(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetPositionSizeBlendRotate(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetPositionSpark(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetUVFromUVIndex(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetConstantUVRibbon(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetUVFromUVIndexRibbon(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetUVFromUVIndexSparks(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetColourFromBuffer(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetColourFromKeyframe(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetColourFromBufferWithLighting(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetColourFromKeyframeWithLighting(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetConstantColourBlend(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles) TSTRIPPED;
    static void SetColourBlend(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles) TSTRIPPED;
    static void SetPositionRibbon(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles, const TVector4 *a_pUp);
    static TINT RenderRibbonIndices(TParticleMesh *a_pMesh, TINT a_iNumParticles, TParticles *a_pParticles);

    // The sizes (m_fnGetSize).
    static TFLOAT GetSizeFixed(TGenericParticles *a_pParticles, TINT a_iParticle);
    static TFLOAT GetSizeKeyframe(TGenericParticles *a_pParticles, TINT a_iParticle);

    // The corners of the rotated quads (four for each rotation, set by
    // UpdateRotations).
    static TVector4 s_avQuadRotations[MAX_ROTATIONS * 4];
    static TVector4 s_vRibbonUp;
    // The quad corners (RENDERSTYLE_QUAD, set by Render).
    static TVector4 s_vBLOffset;
    static TVector4 s_vTLOffset;
    static TVector4 s_vBROffset;
    static TVector4 s_vTROffset;
    static TINT s_iNumRotations;
    static TFLOAT s_fYoungestLife;
    static TFLOAT s_fOldestLife;
    // The lighting (UpdateLighting).
    static TINT s_iLightR;
    static TINT s_iLightG;
    static TINT s_iLightB;
    // The constants of the settings being rendered (Render).
    static TUINT32 s_uiConstCol0;
    static TUINT32 s_uiConstCol1;
    static TFLOAT s_fConstSize0;
    static TFLOAT s_fConstSize1;

    TParticleV4Buffer m_avPosition;          // 0x30
    TParticleV4Buffer m_avVelocity;          // 0x40
    TParticleV4Buffer m_avForward;           // 0x50
    TParticleFloatBuffer m_afLife;           // 0x60 (0: born, 1: dead)
    TParticleFloatBuffer m_afLifeLostPerSec; // 0x70
    TParticleFloatBuffer m_afMass;           // 0x80
    TParticleFloatBuffer m_afSize;           // 0x90
    TParticleUIntBuffer m_aiUVIndex;         // 0xA0
    TParticleUIntBuffer m_auiColour;         // 0xB0
    TParticleUIntBuffer m_apCurColourKey;    // 0xC0 (TParticleKeyframe*)
    TParticleUIntBuffer m_apCurSizeKey;      // 0xD0 (TParticleKeyframe*)
    TParticleUCharBuffer m_auiEventIndex;    // 0xE0: the next event key
    TVector4 m_vPrevTranslation;             // 0xF0
    TQuaternion m_qPrevRotation;             // 0x100
    TMatrix44 m_oTransform;                  // 0x110
    t_FinishedCallback m_fnFinished;         // 0x150
    void *m_pFinishedUserData;               // 0x154
    TFLOAT m_afRotations[MAX_ROTATIONS];     // 0x158
    t_SetVertsFn m_fnSetPosition;            // 0x198
    t_SetVertsFn m_fnSetUV;                  // 0x19C
    t_SetVertsFn m_fnSetColour;              // 0x1A0
    t_SetIndicesFn m_fnSetIndices;           // 0x1A4
    t_GetSizeFn m_fnGetSize;                 // 0x1A8
    TUINT32 m_uiFlags;                       // 0x1AC
    TFLOAT m_fTime;                          // 0x1B0
    TGenericParticlesSettings *m_pSettings;  // 0x1B4
    State m_aStates[4];                      // 0x1B8
    TFLOAT m_afConstantUVs[8];               // 0x1F8: the corners' texture coordinates
};

inline TParticleFloatBuffer &TGenericParticles::GetSizes()
{
    return m_afSize;
}

inline const TMatrix44 &TGenericParticles::GetTransform() const
{
    return m_oTransform;
}

inline TBOOL TGenericParticles::HasFlag(TUINT32 a_uiFlag) const
{
    return (m_uiFlags & a_uiFlag) != 0;
}

#endif
