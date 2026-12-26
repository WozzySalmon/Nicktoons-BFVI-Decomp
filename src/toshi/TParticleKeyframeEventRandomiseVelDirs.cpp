// Unit 0x7F0A2F8C-0x7F0A31DC: TParticleKeyframeEventRandomiseVelDirs, as in OpenToshi.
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

extern TRandom g_oKeyframeRandom;

void TParticleKeyframeEventRandomiseVelDirs::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeEventRandomiseVelDirs::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeEventRandomiseVelDirs::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeEventRandomiseVelDirs::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    a_pParticles->m_avVelocity[a_iParticle].x = g_oKeyframeRandom.GetFloatSigned();
    a_pParticles->m_avVelocity[a_iParticle].y = g_oKeyframeRandom.GetFloatSigned();
    a_pParticles->m_avVelocity[a_iParticle].z = g_oKeyframeRandom.GetFloatSigned();
}
