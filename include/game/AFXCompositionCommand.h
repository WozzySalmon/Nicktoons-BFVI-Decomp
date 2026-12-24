#ifndef GAME_AFXCOMPOSITIONCOMMAND_H
#define GAME_AFXCOMPOSITIONCOMMAND_H

#include "toshi/Defines.h"

class AFXCompositionInstance;

// A command of an effect composition, data in the level's composition TRB
// (OpenToshi's (de Blob) AFXCompositionCommand). AFXCompositionInstance::Update
// executes the commands whose start time has passed. Code in
// game/AFXCompositionCommand.cpp.
class AFXCompositionCommand {
public:
    enum TYPE {
        TYPE_SHOW,
        TYPE_HIDE,
        TYPE_SCALE,
        TYPE_SCALEX,
        TYPE_SCALEY,
        TYPE_SCALEZ,
        TYPE_TRANSLATE,
        TYPE_TRANSLATEX,
        TYPE_TRANSLATEY,
        TYPE_TRANSLATEZ,
        TYPE_ROTATEX,
        TYPE_ROTATEY,
        TYPE_ROTATEZ,
        TYPE_ALPHA,
        TYPE_TRIGGERPARTICLE,
        TYPE_TRIGGERPARTICLEBONE,
        TYPE_TRIGGERPARTICLEND,
        TYPE_TRIGGERPARTICLBONEEND,
        TYPE_UPDATETRANSFORM,
        TYPE_STARTLOOP,
        TYPE_ENDLOOP,
        TYPE_ROTATEXLOOP,
        TYPE_ROTATEYLOOP,
        TYPE_ROTATEZLOOP,
        TYPE_TRIGGERPARTICLELOOP,
        TYPE_TRIGGERPARTICLEBONELOOP,
        TYPE_STOPPARTICLELOOP,
        TYPE_SCALENONUNIFORM,
        TYPE_SETROTATIONX,
        TYPE_SETROTATIONY,
        TYPE_SETROTATIONZ
    };

    enum FLAGS {
        FLAGS_SMOOTH = 1 // cosine blend
    };

    // SHOW, HIDE
    struct ModelParams {
        TINT m_iModel; // 0x8
    };

    // SCALE*, TRANSLATEX/Y/Z, ROTATE*, ALPHA
    struct BlendParams {
        TINT m_iModel;      // 0x8
        TFLOAT m_fFrom;     // 0xC
        TFLOAT m_fTo;       // 0x10
        TFLOAT m_fDuration; // 0x14
    };

    // TRANSLATE (local axes), SCALENONUNIFORM
    struct BlendVecParams {
        TINT m_iModel;      // 0x8
        TFLOAT m_afFrom[3]; // 0xC
        TFLOAT m_afTo[3];   // 0x18
        TFLOAT m_fDuration; // 0x24
    };

    // TRIGGERPARTICLE, TRIGGERPARTICLELOOP, STOPPARTICLELOOP
    struct ParticleParams {
        TINT m_iParticle; // 0x8
    };

    // TRIGGERPARTICLEBONE, TRIGGERPARTICLEBONELOOP
    struct ParticleBoneParams {
        TINT m_iModel;         // 0x8
        const TCHAR *m_szBone; // 0xC
        TINT m_iParticle;      // 0x10
    };

    // TRIGGERPARTICLEND
    struct ParticleEndParams {
        TINT m_iParticle;   // 0x8
        TFLOAT m_fDuration; // 0xC
    };

    // TRIGGERPARTICLBONEEND
    struct ParticleBoneEndParams {
        TINT m_iModel;         // 0x8
        const TCHAR *m_szBone; // 0xC
        TINT m_iParticle;      // 0x10
        TFLOAT m_fDuration;    // 0x14
    };

    // UPDATETRANSFORM
    struct InitTransformParams {
        TINT m_iModel;      // 0x8
        TFLOAT m_fDuration; // 0xC
    };

    // ROTATE*LOOP
    struct SpinParams {
        TINT m_iModel;   // 0x8
        TFLOAT m_fSpeed; // 0xC: revolutions per second
    };

    // SETROTATION*: a random angle
    struct SetRotationsParams {
        TINT m_iModel; // 0x8
        TFLOAT m_fMin; // 0xC
        TFLOAT m_fMax; // 0x10
    };

    // Executes the command at a_fTime (since the instance was triggered);
    // TTRUE when it's done.
    TBOOL Execute(TFLOAT a_fTime, TFLOAT a_fDeltaTime, AFXCompositionInstance &a_rInstance);
    // The particle system of a TRIGGERPARTICLE(BONE)(END) command, else -1.
    TINT GetParticleId();
    // TTRUE for the commands that keep running.
    TBOOL IsPersistentCommand();
    // a_fPercent (0 to 1), eased with a cosine if FLAGS_SMOOTH is set.
    TFLOAT CalculateBlendValue(TFLOAT a_fPercent);

    // Ends the running ROTATE*LOOP of this type on the same model.
    void StopOtherLoop(AFXCompositionInstance &a_rInstance, TINT a_eType) const;

    TFLOAT m_fTime;    // 0x0: the start time
    TINT16 m_eType;    // 0x4
    TUINT16 m_uiFlags; // 0x6
    union {
        ModelParams m_oModelParams;
        BlendParams m_oBlendParams;
        BlendVecParams m_oBlendVecParams;
        ParticleParams m_oParticleParams;
        ParticleBoneParams m_oParticleBoneParams;
        ParticleEndParams m_oParticleEndParams;
        ParticleBoneEndParams m_oParticleBoneEndParams;
        InitTransformParams m_oInitTransformParams;
        SpinParams m_oSpinParams;
        SetRotationsParams m_oSetRotationsParams;
    }; // 0x8
};

#endif
