#ifndef TOSHI_TPARTICLEINIT_H
#define TOSHI_TPARTICLEINIT_H

#include "toshi/TParticles.h"
#include "toshi/TVector3.h"

class TGenericParticles;

// Initialises one buffer of new particles (positions, velocities, life, mass,
// size, UV index or colour), 0x8 bytes, as in OpenToshi. The init functions of
// each type are in TParticleInitV4/Float/Int32/Colour.
class TParticleInit {
public:
    enum TYPE {
        // TParticleInitV4 (TParticleV4Buffer)
        TYPEV4_FIXED,
        TYPEV4_MINMAX,
        TYPEV4_RANDDIR,
        TYPEV4_DIRTOWARDSCENTER,
        TYPEV4_DIRAWAYFROMCENTER,
        TYPEV4_DIRINCONE2,
        TYPEV4_DIRINCONE,
        TYPEV4_SPHEREAREA,
        TYPEV4_RANDDIR2,
        TYPEV4_CUBESURFACE,
        TYPEV4_CIRCLEAREA,
        TYPEV4_CIRCLESURFACE,
        TYPEV4_CONEAREA,
        // TParticleInitFloat (TParticleFloatBuffer)
        TYPEFLOAT_FIXED,
        TYPEFLOAT_MINMAX,
        TYPEFLOAT_FROMSIZE,
        // TParticleInitInt32 (TParticleUIntBuffer)
        TYPEINT_FIXED,
        TYPEINT_MINMAX,
        // TParticleInitColour (TParticleUIntBuffer)
        TYPECOLOUR_FIXED,
        TYPECOLOUR_MINMAX
    };

    struct TRBHeader {
        TUINT32 m_uiUnused0; // 0x0
        TUINT32 m_eType;  // 0x4
        TUINT32 m_uiSize; // 0x8 (with the data that follows)
    };

    typedef void (*t_InitFn)(void *a_pBuffer, TINT a_iStart, TINT a_iEnd, TRBHeader *a_pData);

    // Picks the init function by the type.
    void Create();

    void Init(void *a_pBuffer, TINT a_iStart, TINT a_iEnd) TSTRIPPED;

    // The particles being initialised (some init functions read their other
    // buffers).
    static TGenericParticles *sm_pCurParticles;

    t_InitFn m_fnInit;   // 0x0
    TRBHeader *m_pData;  // 0x4
};

inline void TParticleInit::Init(void *a_pBuffer, TINT a_iStart, TINT a_iEnd)
{
    m_fnInit(a_pBuffer, a_iStart, a_iEnd, m_pData);
}

// The init functions of the vectors. Code in toshi/TParticleInitV4.cpp.
class TParticleInitV4 {
public:
    struct FixedData : TParticleInit::TRBHeader {
        TVector3 m_vValue; // 0xC
    };
    struct MinMaxData : TParticleInit::TRBHeader {
        TVector3 m_vMin;  // 0xC
        TFLOAT m_fUnused18;  // 0x18
        TVector3 m_vMax;  // 0x1C
    };
    // What the numbers are depends on the function.
    struct FloatData : TParticleInit::TRBHeader {
        TFLOAT m_afValues[7]; // 0xC
    };

    static void InitFixed(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FixedData *a_pData);
    static void InitMinMax(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, MinMaxData *a_pData);
    static void InitRandDir(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitSphereArea(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitCircleArea(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitCircleSurface(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitConeArea(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitCubeSurface(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitDirTowardsCenter(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitDirAwayFromCenter(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitDirInCone2(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
    static void InitDirInCone(TParticleV4Buffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FloatData *a_pData);
};

// The init functions of the floats (life lost per second, mass, size). Code in
// toshi/TParticleInitFloat.cpp.
class TParticleInitFloat {
public:
    struct Data : TParticleInit::TRBHeader {
        TFLOAT m_fValue; // 0xC (or the least, or the factor)
        TFLOAT m_fMax;   // 0x10
    };

    static void InitFixed(TParticleFloatBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData);
    static void InitMinMax(TParticleFloatBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData);
    static void InitFromSize(TParticleFloatBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData);
};

// The init functions of the integers (UV index). Code in toshi/TParticleInitInt32.cpp.
class TParticleInitInt32 {
public:
    struct Data : TParticleInit::TRBHeader {
        TUINT32 m_uiValue; // 0xC (or the least)
        TUINT32 m_uiMax;   // 0x10
    };

    static void InitFixed(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData);
    static void InitMinMax(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, Data *a_pData);
};

// The init functions of the colours. Code in toshi/TParticleEffectManager.cpp.
class TParticleInitColour {
public:
    struct FixedData : TParticleInit::TRBHeader {
        void ConvertColourToSKUColour();

        TUINT32 m_uiColour; // 0xC
    };
    struct MinMaxData : TParticleInit::TRBHeader {
        void ConvertColourToSKUColour();

        union {
            TUINT32 m_uiMin;
            TUINT8 m_aMin[4];
        }; // 0xC
        union {
            TUINT32 m_uiMax;
            TUINT8 m_aMax[4];
        }; // 0x10
    };

    static void InitFixed(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, FixedData *a_pData);
    static void InitMinMax(TParticleUIntBuffer *a_pBuffer, TINT a_iStart, TINT a_iEnd, MinMaxData *a_pData);
};

#endif
