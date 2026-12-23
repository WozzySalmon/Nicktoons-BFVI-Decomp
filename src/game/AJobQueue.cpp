// AJobQueue, OpenToshi's queue of jobs that are run one at a time.
#include <new>
#include "game/AJobQueue.h"
#include "toshi/TMemory.h"

AJobQueue *AJobQueue::ms_Instance = TNULL;

AJobQueue::AJobQueue() : m_pCurrentJob(TNULL)
{
    ms_Instance = this;
}

AJobQueue::~AJobQueue()
{
    ms_Instance = TNULL;
}

void AJobQueue::DestroyFreeLists()
{
    m_FreeJobs.Unk7F05EC1C();
    m_PendingJobs.Unk7F05EC1C();
    m_DoneJobs.Unk7F05EC1C();
}

void AJobQueue::Update(TFLOAT a_fDeltaTime)
{
    if (m_pCurrentJob == TNULL && !m_PendingJobs.IsEmpty()) {
        m_pCurrentJob = m_PendingJobs.PopFront();
        m_pCurrentJob->Begin();
    }

    if (m_pCurrentJob != TNULL && m_pCurrentJob->Run()) {
        m_pCurrentJob->SetReady();
        m_DoneJobs.PushBack(m_pCurrentJob);
        m_pCurrentJob = TNULL;
    }

    // The jobs their owner is done with are free again.
    T2DList<AJob>::Iterator it = m_DoneJobs.Begin();
    while (it != m_DoneJobs.End()) {
        AJob *pJob = it;
        ++it;
        if (pJob->IsDone()) {
            pJob->Remove();
            pJob->ClearFlags();
            m_FreeJobs.PushBack(pJob);
        }
    }
}

void AJobQueue::RemoveJob(AJob *a_pJob)
{
    if (m_pCurrentJob == a_pJob) {
        m_pCurrentJob->ClearFlags();
        m_FreeJobs.PushBack(m_pCurrentJob);
        m_pCurrentJob = TNULL;
        return;
    }

    T2DList<AJob>::Iterator it = m_PendingJobs.Begin();
    while (it != m_PendingJobs.End()) {
        AJob *pJob = it;
        ++it;
        if (pJob == a_pJob) {
            pJob->Remove();
            pJob->ClearFlags();
            m_FreeJobs.PushBack(pJob);
            return;
        }
    }
}
