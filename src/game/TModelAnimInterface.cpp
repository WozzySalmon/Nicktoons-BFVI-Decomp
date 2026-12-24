// Unit 0x7F0285E0-0x7F0289B8: TModelAnimInterface, which plays the animations of
// a model.
#include <new>
#include "game/AAnimationPoseList.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TSkeleton.h"

TModelAnimInterface::TModelAnimInterface() { m_pSkeleton = TNULL; }

TModelAnimInterface::~TModelAnimInterface() {}

TAnimation *TModelAnimInterface::AddAnim(TINT16 a_iSequence, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fSpeed)
{
    if (a_iSequence < 0 || !m_pSkeleton)
        return TNULL;
    TAnimation *pAnimation = m_pSkeleton->AddAnimation(a_iSequence, a_fBlendIn, a_fTime);
    if (pAnimation)
        pAnimation->m_fSpeed = a_fSpeed;
    return pAnimation;
}

void TModelAnimInterface::StopAnim(TINT16 a_iSequence, TFLOAT a_fTime)
{
    if (m_pSkeleton) {
        TAnimation *pAnimation = m_pSkeleton->GetAnimation(a_iSequence);
        if (pAnimation)
            m_pSkeleton->RemoveAnimation(pAnimation, a_fTime);
    }
}

TAnimation *TModelAnimInterface::GetAnimation(TINT16 a_iSequence)
{
    if (m_pSkeleton)
        return m_pSkeleton->GetAnimation(a_iSequence);
    return TNULL;
}

TINT TModelAnimInterface::GetAnimID(const TCHAR *a_szName)
{
    if (!m_pSkeleton)
        return -1;
    return (TINT16)m_pSkeleton->GetSkeleton()->GetSequenceID(a_szName, 0);
}

void TModelAnimInterface::SetSkeletonInstance(TSkeletonInstance *a_pSkeleton) { m_pSkeleton = a_pSkeleton; }

void TModelAnimInterface::SetPose(AAnimationPose *a_pPose, TFLOAT a_fBlendTime, TFLOAT a_fSpeed)
{
    if (m_pSkeleton) {
        m_pSkeleton->RemoveAllAnimations(a_fBlendTime);
        TINT i = 0;
        for (; i < a_pPose->m_iNumComponents; i++) {
            AAnimationPose::Component *pComponent = &a_pPose->m_pComponents[i];
            if (pComponent->m_iSequence < 0) {
                SetInvalidPose();
                break;
            }
            TAnimation *pAnimation = m_pSkeleton->AddAnimation(pComponent->m_iSequence, pComponent->m_fWeight, a_fBlendTime);
            if (pAnimation) {
                pAnimation->m_fSpeed = pComponent->m_fSpeed * a_fSpeed;
                pAnimation->SetTime(pComponent->m_fTime);
                pAnimation->m_eState = 0;
            }
        }
    }
}

void TModelAnimInterface::SetInvalidPose()
{
    if (m_pSkeleton) {
        m_pSkeleton->RemoveAllAnimations(0.0f);
        m_pSkeleton->SetStateFromBasePose();
    }
}

void TModelAnimInterface::StopAllAnims(TFLOAT a_fTime)
{
    if (m_pSkeleton)
        m_pSkeleton->RemoveAllAnimations(a_fTime);
}

TBOOL TModelAnimInterface::IsAnimationFinished(TINT16 a_iSequence)
{
    TAnimation *pAnimation = m_pSkeleton->GetAnimation(a_iSequence);
    return pAnimation->GetTotalTime() >= pAnimation->GetSequencePtr()->GetDuration();
}

TFLOAT TModelAnimInterface::GetAnimationLength(TINT16 a_iSequence)
{
    if (!m_pSkeleton)
        return 0.0f;
    TSkeletonSequence *pSequence = m_pSkeleton->GetSkeleton()->GetSequence(a_iSequence);
    return pSequence ? pSequence->GetDuration() : 0.0f;
}

// Stand in for functions the linker removed (TSTRIPPED). Only their constants
// are left.
static TSTRIPPED TFLOAT TModelAnimInterface_Stripped1()
{
    return 0.0f;
}

static TSTRIPPED TFLOAT TModelAnimInterface_Stripped2()
{
    return 0.0f;
}

TFLOAT TModelAnimInterface::GetPoseLength(AAnimationPose *a_pPose)
{
    if (!m_pSkeleton)
        return 0.0f;
    TFLOAT fLongest = 0.0f;
    for (TINT i = 0; i < a_pPose->m_iNumComponents; i++) {
        if (a_pPose->m_pComponents[i].m_iSequence >= 0) {
            TSkeletonSequence *pSequence = m_pSkeleton->GetSkeleton()->GetSequence(a_pPose->m_pComponents[i].m_iSequence);
            if (pSequence)
                fLongest = TMath::Max(fLongest, pSequence->GetDuration());
        }
    }
    return fLongest;
}
