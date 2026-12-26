// Unit 0x7F09EED8-0x7F09F010: TParticleAffector, as in OpenToshi.
#include <new>
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleAffector.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleInit.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"

void TParticleAffector::Create()
{
    switch (m_pData->m_eType) {
    case TYPE_PHYSICS:
        m_fnUpdate = TParticleAffectorPhysics::Update;
        break;
    case TYPE_DRAG:
        m_fnUpdate = TParticleAffectorDrag::Update;
        break;
    case TYPE_CAPPEDSPEEDDRAG:
        m_fnUpdate = TParticleAffectorCappedSpeedDrag::Update;
        break;
    case TYPE_FORCE:
        m_fnUpdate = TParticleAffectorForce::Update;
        break;
    case TYPE_RANDOMFORCE:
        m_fnUpdate = TParticleAffectorRandomForce::Update;
        break;
    case TYPE_VELOCITYROTATE:
        m_fnUpdate = TParticleAffectorVelocityRotate::Update;
        break;
    case TYPE_PUSHPULL:
        m_fnUpdate = TParticleAffectorPushPull::Update;
        break;
    case TYPE_ROTATEAROUNDEMITTERX:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateX;
        break;
    case TYPE_ROTATEAROUNDEMITTERY:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateY;
        break;
    case TYPE_ROTATEAROUNDEMITTERZ:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateZ;
        break;
    case TYPE_CUSTOM:
        m_fnUpdate = TParticleAffectorRotateAroundEmitter::UpdateCustom;
        break;
    }
}
