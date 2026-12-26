// Unit 0x7F0A31DC-0x7F0A3258: TParticleKeyframeEventReverseVelDirs, as in OpenToshi.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ASysShader.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/TModelSceneObject.h"

void TParticleKeyframeEventReverseVelDirs::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeEventReverseVelDirs::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeEventReverseVelDirs::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeEventReverseVelDirs::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TVector4 &rVelocity = a_pParticles->m_avVelocity[a_iParticle];
    rVelocity.x = -rVelocity.x;
    rVelocity.y = -rVelocity.y;
    rVelocity.z = -rVelocity.z;
}
