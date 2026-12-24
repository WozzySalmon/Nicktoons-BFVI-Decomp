// Unit 0x7F0A3258-0x7F0A3350: TParticleKeyframeMass, as in OpenToshi.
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

void TParticleKeyframeMass::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeMass::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeMass::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TParticleKeyframe::FloatData *pData = (TParticleKeyframe::FloatData *)a_pKey->m_pData;
    TFLOAT fMass;
    if (a_pKey->m_pPrev == TNULL)
        fMass = TMath::Lerp(a_pParticles->m_afMass[a_iParticle], pData->m_fValue, a_fT);
    else
        fMass = TMath::Lerp(((TParticleKeyframe::FloatData *)a_pKey->m_pPrev->m_pData)->m_fValue, pData->m_fValue, a_fT);
    if (fMass == 0.0f)
        fMass = 0.01f;
    a_pParticles->m_afMass[a_iParticle] = fMass;
}

void TParticleKeyframeMass::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}
