#ifndef GAME_AFXCOMPOSITIONINSTANCE_H
#define GAME_AFXCOMPOSITIONINSTANCE_H

#include "game/AFXCompositionCommand.h"
#include "toshi/TMatrix44.h"

class AModelInstance;
class TParticleEffectInstance;

// A composition's data: a symbol of the level's composition TRB, named after
// the composition (OpenToshi's (de Blob)).
struct AFXCompositionData {
    struct Models {
        TINT m_iNumModels;           // 0x0
        const TCHAR *m_aszNames[1];  // 0x4: m_iNumModels
    };
    struct ParticleSystems {
        TINT m_iNumParticles;        // 0x0
        const TCHAR *m_aszNames[1];  // 0x4: m_iNumParticles
    };

    Models *m_pModels;                     // 0x0
    ParticleSystems *m_pParticleSystems;   // 0x4
    TINT m_iNumCommands;                   // 0x8
    AFXCompositionCommand *m_apCommands[1]; // 0xC: m_iNumCommands, by start time
};

// A playing effect composition (0xD0 bytes): the models and particle effects of
// an AFXCompositionData, animated by its commands (OpenToshi's (de Blob)). A
// name that isn't a composition is used as a particle effect's
// (FLAGS_PARTICLE_ONLY). Code in game/AFXCompositionInstance.cpp.
class AFXCompositionInstance {
public:
    enum {
        MAX_MODELS = 5,
        MAX_PARTICLEEFFECTS = 5,
        MAX_RUNNING_COMMANDS = 15
    };

    enum FLAGS {
        FLAGS_FINISHED = 1,
        FLAGS_PARTICLE_ONLY = 2,
        FLAGS_STOPPING = 4 // the running loops end
    };

    struct ParticleEffect {
        TParticleEffectInstance *m_pEffect; // 0x0: the playing effect
        TINT m_iEffect;                     // 0x4: the effect's number, or -1
    };

    AFXCompositionInstance();
    ~AFXCompositionInstance();

    // Creates the models and finds the particle effects of a composition.
    TBOOL Initialize(const TCHAR *a_szName);
    // Starts the composition.
    void TriggerEffect(const TMatrix44 &a_rcTransform);
    void SetTransform(const TMatrix44 &a_rcTransform);
    // Lets the composition finish.
    void Stop();
    void StopInterrupt();
    // Hides the models and stops the particle effects at once.
    void StopInstant();
    // Destroys the models and particle effects.
    void Destroy();
    // Executes the commands; TFALSE when it was already finished.
    TBOOL Update(TFLOAT a_fDeltaTime);
    // The particle effects' callback when they end.
    static void TParticleEffectCommandEndCallback(TParticleEffectInstance *a_pEffect, void *a_pInstance);
    void SetFinished();

    TBOOL IsFinished() const { return m_uiFlags & FLAGS_FINISHED; }
    // Whether it has something to play.
    TBOOL HasEffect() const { return m_pFXData != TNULL || (m_uiFlags & FLAGS_PARTICLE_ONLY); }
    TBOOL IsPlaying() const { return (m_uiFlags & FLAGS_FINISHED) ^ 1; }

    TUINT32 m_uiFlags;                                                // 0x0
    AFXCompositionData *m_pFXData;                                    // 0x4
    TINT m_iNextCommand;                                              // 0x8
    TFLOAT m_fTime;                                                   // 0xC
    TMatrix44 m_oTransform;              // 0x10
    AModelInstance *m_apModels[MAX_MODELS];                           // 0x50
    ParticleEffect m_aParticleEffects[MAX_PARTICLEEFFECTS];           // 0x64
    AFXCompositionCommand *m_apRunningCommands[MAX_RUNNING_COMMANDS]; // 0x8C
};

#endif
