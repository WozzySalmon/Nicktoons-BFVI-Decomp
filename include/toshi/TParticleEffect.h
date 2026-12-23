#ifndef TOSHI_TPARTICLEEFFECT_H
#define TOSHI_TPARTICLEEFFECT_H

#include "toshi/TGenericParticles.h"
#include "toshi/TMatrix44.h"
#include "toshi/TParticleKeyframe.h"

class TParticleEffectInstance;
class TTRB;

// One particle system of an effect (0x10 bytes), as in OpenToshi.
struct TParticleEffectSystem {
    enum {
        FLAGS_TRANSWITHXFORM = 0x1,   // TGenericParticles::FLAGS_TRANSWITHXFORM
        FLAGS_TRANSROTWITHXFORM = 0x2 // TGenericParticles::FLAGS_TRANSROTWITHXFORM
    };

    TBOOL HasFlag(TUINT32 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }

    TMatrix44 *m_pTransform;            // 0x0
    TUINT32 m_uiUnk4;                   // 0x4
    TParticleKeyframeTimeline *m_pKeys; // 0x8
    TUINT32 m_uiFlags;                  // 0xC
};

// A particle effect of the TRB (0xC bytes).
class TParticleEffect {
public:
    void Create();

    TINT GetNumSystems() const { return m_iNumSystems; }
    TParticleEffectSystem &GetSystem(TINT a_iSystem) const { return m_pSystems[a_iSystem]; }
    TBOOL IsStealable() const { return m_iStealable != 0; }

    const TCHAR *m_szName;             // 0x0
    TINT16 m_iNumSystems;              // 0x4
    TUINT16 m_iStealable;              // 0x6
    TParticleEffectSystem *m_pSystems; // 0x8
};

// A running particle effect (0x150 bytes), from the pool of
// TParticleEffectManager.
class TParticleEffectInstance {
public:
    enum {
        MAX_SYSTEMS = 10
    };

    typedef void (*t_FinishedCallback)(TParticleEffectInstance *a_pInstance, void *a_pUserData);

    enum SYSTEMFLAGS {
        SYSTEMFLAGS_FINISHED = 0x1,
        SYSTEMFLAGS_PAUSED = 0x2
    };

    struct System {
        TParticleKeyframeState m_oState; // 0x0
        TGenericParticles *m_pParticles; // 0x10
        TUINT32 m_uiFlags;               // 0x14
    };

    TParticleEffectInstance();

    void Init(TParticleEffect *a_pEffect);
    TBOOL Update(TFLOAT a_fDeltaTime);
    void StopLooping();
    void Stop();
    void StopInstant();
    void SetTransform(const TMatrix44 &a_rcTransform) { m_oTransform = a_rcTransform; }
    void SetFinishedCallback(t_FinishedCallback a_fnFinished, void *a_pUserData)
    {
        m_fnFinished = a_fnFinished;
        m_pFinishedUserData = a_pUserData;
    }
    // The particles' callback when they finish.
    static void GenericParticleFinished(TGenericParticles *a_pParticles, TParticleEffectInstance *a_pInstance);

    // The system being updated, for TKeyframeParticles.
    static TMatrix44 s_mFinalTransform;
    static TParticleEffectSystem *s_pActiveEffectSys;
    static TParticleEffectInstance *s_pActiveEffectInstance;

    TMatrix44 m_oTransform __attribute__((aligned(16))); // 0x0
    TParticleEffect *m_pEffect;       // 0x40
    t_FinishedCallback m_fnFinished;  // 0x44
    void *m_pFinishedUserData;        // 0x48
    System m_aSystems[MAX_SYSTEMS];   // 0x4C
    TParticleEffectInstance *m_pNext; // 0x13C
    TParticleEffectInstance *m_pPrev; // 0x140
};

// The effects and settings of the TRB ("EffectManager").
struct TParticleEffectList {
    TINT m_iNumEffects;                      // 0x0
    TParticleEffect **m_ppEffects;           // 0x4
    TINT m_iNumSettings;                     // 0x8
    TGenericParticlesSettings **m_ppSettings; // 0xC
};

// The particle effects and a pool of running ones (0x1C bytes).
class TParticleEffectManager {
public:
    TParticleEffectManager(TINT a_iMaxInstances);
    ~TParticleEffectManager();

    void Create(TTRB *a_pTRB);
    void ClearInstanceLists();
    void StopAllEffects();
    // Not in the game (the linker left it out).
    void StopAllEffects(TParticleEffect *a_pEffect) TSTRIPPED;
    // Stops a running effect that may be stopped for another one.
    void StopStealableEffectInstance();
    void AddToEndOfUsedList(TParticleEffectInstance *a_pInstance);
    TParticleEffectInstance *StartEffect(TParticleEffect *a_pEffect);
    void RemoveInstanceFromUsed(TParticleEffectInstance *a_pInstance);
    void Update(TFLOAT a_fDeltaTime);
    // The number of the effect with this name, or -1.
    TINT FindEffect(const TCHAR *a_szName);
    TParticleEffect *GetEffect(TINT a_iEffect);

    TINT m_iMaxInstances;                      // 0x0
    TParticleEffectList *m_pEffects;           // 0x4
    TParticleEffectInstance *m_pInstances;     // 0x8
    TParticleEffectInstance *m_pFreeInstances; // 0xC
    TParticleEffectInstance *m_pUsedInstances; // 0x10
    TParticleEffectInstance *m_pLastUsed;      // 0x14
    TBOOL m_bStealInstances;                   // 0x18
};

#endif
