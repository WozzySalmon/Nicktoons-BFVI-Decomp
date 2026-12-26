// Unit 0x7F0A3A90-0x7F0A3B10: TParticleKeyframeUV, as in OpenToshi.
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

void TParticleKeyframeUV::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeUV::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeUV::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeUV::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    if (a_pKey->m_pPrev != TNULL)
        a_pParticles->m_aiUVIndex[a_iParticle] = (TINT)((TParticleKeyframe::FloatData *)a_pKey->m_pPrev->m_pData)->m_fValue;
}
