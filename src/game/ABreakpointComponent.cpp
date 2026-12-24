// Calls functions at times of a model's animations.
#include <new>
#include "toshi/TMemory.h"
#include "game/ABreakpointComponent.h"
#include "game/AModelInstance.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TSkeleton.h"

ABreakpointComponent::ABreakpointComponent(AModelInstance *a_pModel) : m_pModel(a_pModel)
{
}

ABreakpointComponent::~ABreakpointComponent()
{
    T2SList<Sequence>::Iterator it = m_oList.Begin();
    T2SList<Sequence>::Iterator itEnd = m_oList.End();
    for (; it != itEnd; it++) {
        T2GenericSList &rBreakpoints = it->m_oBreakpoints;
        while (!rBreakpoints.IsEmpty())
            delete static_cast<Breakpoint *>(rBreakpoints.PopFront());
    }
    m_oList.DeleteAll();
}

void ABreakpointComponent::TickImp()
{
    TModelAnimInterface *pAnimInterface = m_pModel->m_pAnimInterface;
    T2SList<Sequence>::Iterator it = m_oList.Begin();
    T2SList<Sequence>::Iterator itEnd = m_oList.End();
    for (; it != itEnd; it++) {
        if (it->m_iSequence < 0)
            continue;
        TAnimation *pAnimation = pAnimInterface->GetAnimation(it->m_iSequence);
        if (pAnimation == TNULL)
            continue;

        TFLOAT fDeltaTime = TKernelInterface::GetSingleton()->m_pScheduler->m_DeltaTime;
        T2SList<Breakpoint>::Iterator itPoint = it->m_oBreakpoints.Begin();
        T2SList<Breakpoint>::Iterator itPointEnd = it->m_oBreakpoints.End();
        for (; itPoint != itPointEnd; itPoint++) {
            TFLOAT fDuration = pAnimation->GetSkeletonInstance()->GetSkeleton()->GetSequence(pAnimation->GetSequence())->GetDuration();
            if (itPoint->m_bAtEnd || pAnimation->GetTotalTime() <= fDuration) {
                TFLOAT fStart = pAnimation->GetSeqTime();
                TFLOAT fTime = itPoint->m_fTime;
                TFLOAT fEnd = pAnimation->GetSeqTime() + fDeltaTime * pAnimation->GetSpeed();
                if (fTime >= fStart && fTime <= fEnd)
                    itPoint->m_fnCallback(it->m_iSequence, fTime, itPoint->m_pUserData);
            }
        }
    }
}
