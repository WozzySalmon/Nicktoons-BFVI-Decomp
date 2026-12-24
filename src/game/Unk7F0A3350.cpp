// Unit 0x7F0A3350-0x7F0A35B8: TParticleKeyframeSize, as in OpenToshi.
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

void TParticleKeyframeSize::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeSize::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey)
{
    a_pKey->m_pPrev = a_pPrevKey;
}

// When the particle gets to a new key, its size becomes the one of the key it
// leaves.
void TParticleKeyframeSize::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TParticleKeyframe *pCurKey = (TParticleKeyframe *)a_pParticles->m_apCurSizeKey[a_iParticle];
    if (pCurKey == a_pKey)
        return;
    if (pCurKey != TNULL) {
        if (pCurKey->IsType(TParticleKeyframe::KEYFRAMETYPE_SIZEMULT))
            a_pParticles->m_afSize[a_iParticle] *= ((TParticleKeyframe::FloatData *)pCurKey->m_pData)->m_fValue;
        else
            a_pParticles->m_afSize[a_iParticle] = ((TParticleKeyframe::FloatData *)pCurKey->m_pData)->m_fValue;
    }
    a_pParticles->m_apCurSizeKey[a_iParticle] = (TUINT32)a_pKey;
}

void TParticleKeyframeSize::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

TFLOAT TParticleKeyframe::GetSize(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TFLOAT fT = a_pParticles->m_afLife[a_iParticle];
    FloatData *pData = (FloatData *)m_pData;
    if (m_pPrev != TNULL) {
        TFLOAT fPrevTime = m_pPrev->m_pData->m_fTime;
        fT = fT - fPrevTime;
        fT = fT / (pData->m_fTime - fPrevTime);
    } else {
        fT = fT / pData->m_fTime;
    }
    TMath::Clip(fT, 0.0f, 1.0f);
    fT = Ease(fT);
    TFLOAT fSize = a_pParticles->m_afSize[a_iParticle];
    TFLOAT fTo = pData->m_fValue;
    if (IsType(KEYFRAMETYPE_SIZEMULT))
        fTo *= fSize;
    TFLOAT fResult = TMath::Lerp(fSize, fTo, fT);
    if (fResult == 0.0f)
        fResult = 0.01f;
    return fResult;
}
