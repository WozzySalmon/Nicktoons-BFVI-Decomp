#ifndef TOSHI_TPARTICLEAFFECTOR_H
#define TOSHI_TPARTICLEAFFECTOR_H

#include "toshi/Defines.h"

class TGenericParticles;

// Changes the particles every update (moves them, drag, forces...), 0xC bytes,
// a list in the settings, as in OpenToshi.
class TParticleAffector {
public:
    enum TYPE {
        TYPE_PHYSICS,
        TYPE_DRAG,
        TYPE_CAPPEDSPEEDDRAG,
        TYPE_FORCE,
        TYPE_RANDOMFORCE,
        TYPE_VELOCITYROTATE,
        TYPE_PUSHPULL,
        TYPE_ROTATEAROUNDEMITTERX,
        TYPE_ROTATEAROUNDEMITTERY,
        TYPE_ROTATEAROUNDEMITTERZ,
        TYPE_CUSTOM
    };

    struct TRBHeader {
        TUINT32 m_uiUnused0; // 0x0
        TUINT32 m_eType;  // 0x4
        TUINT32 m_uiSize; // 0x8 (with the data that follows)
    };
    // What the numbers are depends on the type.
    struct FloatData : TRBHeader {
        TFLOAT m_afValues[6]; // 0xC
    };

    typedef void (*t_UpdateFn)(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, FloatData *a_pData);

    void Create();

    FloatData *m_pData;         // 0x0
    TParticleAffector *m_pNext; // 0x4
    t_UpdateFn m_fnUpdate;      // 0x8
};

class TParticleAffectorPhysics {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorDrag {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorCappedSpeedDrag {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorForce {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorRandomForce {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorVelocityRotate {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorPushPull {
public:
    static void Update(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

class TParticleAffectorRotateAroundEmitter {
public:
    static void UpdateX(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
    static void UpdateY(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
    static void UpdateZ(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
    static void UpdateCustom(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd, TFLOAT a_fDeltaTime, TParticleAffector::FloatData *a_pData);
};

#endif
