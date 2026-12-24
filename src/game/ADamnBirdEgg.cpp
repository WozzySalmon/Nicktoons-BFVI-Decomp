// Unit 0x7F0E722C-0x7F0E7804: ADamnBirdEgg.
#include <new>
#include "game/ADamnBird.h"
#include "game/ADamnBirdEgg.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelAnimInterface.h"
#include "game/AModelFactory.h"
#include "toshi/TSkeleton.h"
#include "toshi/TModelSceneObject.h"


ADamnBirdEgg::ADamnBirdEgg(ADamnBird *a_pBird)
    : m_pBird(a_pBird), m_pModel(TNULL), m_eState(STATE_None), m_vVelocity(TVector4::VEC_ZERO), m_vStart(TVector4::VEC_ZERO), m_iBirdNode(-1)
{
    m_pModel = AModelFactory::ms_pSingleton->CreateInstance("damnbirdEgg.trb", 1);
    m_pModel->SetVisible(TFALSE);
    m_pModel->m_pSceneObject->m_TransformObject.SetMatrix(TMatrix44::IDENTITY);
    m_iBirdNode = m_pModel->GetNode("locator_bird");
    m_aiAnims[STATE_Shake] = m_pModel->m_pAnimInterface->GetAnimID("shake");
    m_aiAnims[STATE_Hatch] = m_pModel->m_pAnimInterface->GetAnimID("hatch");
}

ADamnBirdEgg::~ADamnBirdEgg() { AModelFactory::ms_pSingleton->DestroyInstance(m_pModel); }

void ADamnBirdEgg::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_None:
        break;
    case STATE_Shake: {
        TFLOAT fTime = m_pBird->GetStateTime();
        if (fTime < 0.2f) {
            TVector4 vPosition = m_vVelocity * fTime + m_vStart;
            m_pModel->SetPosition(vPosition);
        }
        m_pModel->Update(a_fDeltaTime);
        break;
    }
    case STATE_Hatch: {
        m_pModel->Update(a_fDeltaTime);
        TAnimation *pAnimation = m_pModel->m_pAnimInterface->GetAnimation(m_aiAnims[m_eState]);
        // It fades out.
        TFLOAT fAlpha = TMath::Max(0.0f, 1.0f - pAnimation->m_fTotalTime / pAnimation->GetDuration());
        m_pModel->m_pSceneObject->SetOpacity(fAlpha);
        break;
    }
    }
    if (m_eState != STATE_None)
        m_pModel->Update(a_fDeltaTime);
}

void ADamnBirdEgg::SetState(TINT a_eState)
{
    m_eState = a_eState;
    m_pModel->m_pAnimInterface->StopAllAnims(0.15f);
    switch (m_eState) {
    case STATE_None:
        m_pModel->m_pSceneObject->SetOpacity(1.0f);
        m_pModel->SetVisible(TFALSE);
        break;
    case STATE_Shake: {
        m_vStart = m_pBird->m_pSpawner->GetPosition();
        TVector4 vTarget = m_pBird->GetPosition();
        vTarget.y -= 1.75f;
        m_vVelocity = vTarget - m_vStart;
        m_vVelocity.Divide(0.2f);
        m_pModel->SetPosition(m_vStart);
        m_pModel->SetVisible(TTRUE);
        m_pModel->m_pAnimInterface->AddAnim(m_aiAnims[m_eState], 0.15f, 1.0f, 1.0f);
        break;
    }
    case STATE_Hatch:
        m_pModel->SetVisible(TTRUE);
        m_pModel->m_pAnimInterface->AddAnim(m_aiAnims[m_eState], 0.15f, 1.0f, 1.0f);
        break;
    }
}

void ADamnBirdEgg::GetBirdPosition(TVector4 &a_rvOut)
{
    TMatrix44 oMatrix;
    m_pModel->GetBoneMatrix(m_iBirdNode, &oMatrix);
    a_rvOut = oMatrix.GetTranslation();
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ADamnBirdEgg_Stripped()
{
    return -1.0f;
}
