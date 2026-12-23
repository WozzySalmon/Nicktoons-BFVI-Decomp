// Unit 0x7F0E722C-0x7F0E7804: ADamnBirdEgg.
#include <new>
#include "game/ADamnBird.h"
#include "game/ADamnBirdEgg.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TModelManager.h"
#include "toshi/TSkeleton.h"
#include "toshi/Unk7F17BC10.h"

extern TModelManager *lbl_80135124;

ADamnBirdEgg::ADamnBirdEgg(ADamnBird *a_pBird)
    : m_pBird(a_pBird), m_pModel(TNULL), m_eState(STATE_None), m_vVelocity(TVector4::VEC_ZERO), m_vStart(TVector4::VEC_ZERO), m_iBirdNode(-1)
{
    m_pModel = lbl_80135124->CreateModelInstance("damnbirdEgg.trb", 1);
    m_pModel->SetVisible(TFALSE);
    m_pModel->m_pUnk4C->m_TransformObject.SetMatrix(TMatrix44::IDENTITY);
    m_iBirdNode = m_pModel->GetNode("locator_bird");
    m_aiAnims[STATE_Shake] = m_pModel->m_pUnk48->Unk7F028700("shake");
    m_aiAnims[STATE_Hatch] = m_pModel->m_pUnk48->Unk7F028700("hatch");
}

ADamnBirdEgg::~ADamnBirdEgg() { lbl_80135124->DestroyModelInstance(m_pModel); }

void ADamnBirdEgg::Update(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_None:
        break;
    case STATE_Shake: {
        TFLOAT fTime = m_pBird->GetStateTime();
        if (fTime < 0.2f) {
            TVector4 vPosition = m_vVelocity * fTime + m_vStart;
            m_pModel->Unk7F0268FC(vPosition);
        }
        m_pModel->Update(a_fDeltaTime);
        break;
    }
    case STATE_Hatch: {
        m_pModel->Update(a_fDeltaTime);
        TAnimation *pAnimation = m_pModel->m_pUnk48->Unk7F0286CC(m_aiAnims[m_eState]);
        // It fades out.
        TFLOAT fAlpha = TMath::Max(0.0f, 1.0f - pAnimation->m_fTotalTime / pAnimation->GetDuration());
        m_pModel->m_pUnk4C->SetOpacity(fAlpha);
        break;
    }
    }
    if (m_eState != STATE_None)
        m_pModel->Update(a_fDeltaTime);
}

void ADamnBirdEgg::SetState(TINT a_eState)
{
    m_eState = a_eState;
    m_pModel->m_pUnk48->Unk7F02885C(0.15f);
    switch (m_eState) {
    case STATE_None:
        m_pModel->m_pUnk4C->SetOpacity(1.0f);
        m_pModel->SetVisible(TFALSE);
        break;
    case STATE_Shake: {
        m_vStart = m_pBird->m_pUnk178->GetPosition();
        TVector4 vTarget = m_pBird->GetPosition();
        vTarget.y -= 1.75f;
        m_vVelocity = vTarget - m_vStart;
        m_vVelocity.Divide(0.2f);
        m_pModel->Unk7F0268FC(m_vStart);
        m_pModel->SetVisible(TTRUE);
        m_pModel->m_pUnk48->Unk7F028614(m_aiAnims[m_eState], 0.15f, 1.0f, 1.0f);
        break;
    }
    case STATE_Hatch:
        m_pModel->SetVisible(TTRUE);
        m_pModel->m_pUnk48->Unk7F028614(m_aiAnims[m_eState], 0.15f, 1.0f, 1.0f);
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
