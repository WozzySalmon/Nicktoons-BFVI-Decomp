#ifndef TOSHI_TPARTICLEKEYFRAME_H
#define TOSHI_TPARTICLEKEYFRAME_H

#include "toshi/Defines.h"

class TGenericParticles;
class TGenericParticlesSettings;
class TParticleKeyframe;

// The playback state of a timeline (0x10 bytes).
struct TParticleKeyframeState {
    TINT16 m_iCurKey;              // 0x0
    TINT16 m_iLoops;               // 0x2
    TParticleKeyframe *m_pCurKey;  // 0x4
    TParticleKeyframe *m_pPrevKey; // 0x8
    TFLOAT m_fTime;                // 0xC
};

// A key of a timeline (0x14 bytes), as in OpenToshi.
class TParticleKeyframe {
public:
    // m_uiEasing, by what Ease does
    enum {
        EASE_Step,
        EASE_Linear,
        EASE_In2,
        EASE_Out2,
        EASE_In3,
        EASE_Out3,
        EASE_Gain075,
        EASE_Gain025
    };

    enum KEYFRAMETYPE {
        KEYFRAMETYPE_COL = 1,              // TParticleKeyframeColour
        KEYFRAMETYPE_MASS = 2,             // TParticleKeyframeMass
        KEYFRAMETYPE_SIZE = 4,             // TParticleKeyframeSize
        KEYFRAMETYPE_SIZEMULT = 5,         // TParticleKeyframeSize (multiplies the size)
        KEYFRAMETYPE_UV = 6,               // TParticleKeyframeUV
        KEYFRAMETYPE_PARTICLESYSTEM = 7,   // TKeyframeParticles
        KEYFRAMETYPE_REVERSEVELDIRS = 8,   // TParticleKeyframeEventReverseVelDirs
        KEYFRAMETYPE_RANDOMISEVELDIRS = 9  // TParticleKeyframeEventRandomiseVelDirs
    };

    enum LOOPTYPE {
        LOOPTYPE_NONE,
        LOOPTYPE_START,
        LOOPTYPE_END
    };

    struct TRBHeader {
        TUINT32 m_uiUnused0;    // 0x0
        TUINT16 m_uiEasing;  // 0x4
        TUINT16 m_uiLoopType; // 0x6
        TUINT32 m_eType;     // 0x8
        TFLOAT m_fTime;      // 0xC
        TUINT32 m_uiSize;    // 0x10
    };
    struct ColourData : TRBHeader {
        TUINT32 m_uiUnused14;  // 0x14
        TUINT32 m_uiColour; // 0x18
    };
    struct FloatData : TRBHeader {
        TFLOAT m_fValue; // 0x14 (the mass, the size, its factor or the UV index)
    };
    // The keys of an effect's system timeline.
    struct ParticleSystemData : TRBHeader {
        TGenericParticlesSettings *m_pSettings; // 0x14
        TParticleKeyframe *m_pPrevKey;          // 0x18
        TFLOAT m_fNumParticles;                 // 0x1C: the share of the settings' particles
    };

    // Called when the key becomes the current one (a_pPrevKey: the one before
    // it, if any).
    typedef void (*t_StartFn)(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    // Called every update of an effect's system timeline while the key is the
    // current one.
    typedef void (*t_UpdateFn)(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
    // Called for each particle whose life is in the key.
    typedef void (*t_UpdateParticleFn)(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);

    TBOOL IsType(TUINT32 a_eType) const;
    // Sets the callbacks for the key's type.
    void Link();
    TFLOAT Ease(TFLOAT a_fT) const;

    // Between the particle's own colour and the key's.
    TUINT32 GetColour(TGenericParticles *a_pParticles, TINT a_iParticle);
    TFLOAT GetSize(TGenericParticles *a_pParticles, TINT a_iParticle);

    // The callbacks of a type that doesn't need one.
    static void DefaultStart(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void DefaultUpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
    static void DefaultUpdate(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);

    TRBHeader *m_pData;                    // 0x0
    TParticleKeyframe *m_pPrev;            // 0x4
    t_StartFn m_fnStart;                   // 0x8
    t_UpdateFn m_fnUpdate;                 // 0xC
    t_UpdateParticleFn m_fnUpdateParticle; // 0x10
};

// The key types: Link sets the key's callbacks. Each has the three.
class TParticleKeyframeColour {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
};

class TParticleKeyframeMass {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
};

class TParticleKeyframeSize {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
};

class TParticleKeyframeUV {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
};

// The keys of an effect's system timeline: they create and feed the system's
// particles.
class TKeyframeParticles {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
};

class TParticleKeyframeEventReverseVelDirs {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
};

class TParticleKeyframeEventRandomiseVelDirs {
public:
    static void Link(TParticleKeyframe *a_pKey);
    static void Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey);
    static void Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState);
    static void UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle);
};

// The keys of one property (0x8 bytes).
class TParticleKeyframeTimeline {
public:
    static void InitState(TParticleKeyframeState &a_rState);

    void Link();
    TParticleKeyframe *GetNextKeyframe(TParticleKeyframeState &a_rState);
    TBOOL Update(TFLOAT a_fDeltaTime, TParticleKeyframeState &a_rState);
    TBOOL Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleKeyframeState &a_rState);

    // Per particle (the keys are picked by the particles' life).
    void UpdateEvents(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd);
    void UpdateParticles(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd);
    void InitParticles(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd);

    TParticleKeyframe **m_aLoopKeyframes; // 0x0
    TINT m_iNumLoopKeyframes;             // 0x4
};

#endif
