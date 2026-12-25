// ABuildPathJob and ABuildPathJobQueue: OpenToshi's jobs that build the paths of
// the AI.
#include <new>
#include "game/ABuildPathJob.h"
#include "game/ABuildPathJobQueue.h"

void ABuildPathJob::Begin()
{
    m_eStage = STAGE_CheckGround;
}

// One stage a frame.
TBOOL ABuildPathJob::Run()
{
    switch (m_eStage) {
    case STAGE_CheckGround:
        if (!m_pNavigator->BuildPathCheckGround(m_oState, m_vGoal, m_eGroundGoal)) {
            m_eResult = RESULT_Failed;
            return TTRUE;
        }
        m_eStage++;
        break;
    case STAGE_Local:
        if (m_pNavigator->BuildPathLocal(m_oState, m_fRadius, m_bHasFacing ? &m_vFacing : TNULL, m_eDoubleBuffer)) {
            m_eResult = RESULT_Success;
            return TTRUE;
        }
        m_eStage++;
        break;
    case STAGE_Network:
        if (m_pNavigator->BuildPathNetwork(m_oState, m_fRadius, m_bHasFacing ? &m_vFacing : TNULL, m_eDoubleBuffer)) {
            m_eResult = RESULT_Success;
            return TTRUE;
        }
        m_eStage++;
        break;
    default:
        m_pNavigator->ClearGoal(TTRUE);
        m_eResult = RESULT_Failed;
        return TTRUE;
    }
    return TFALSE;
}

ABuildPathJobQueue::ABuildPathJobQueue()
{
    InitFreeLists();
}

void ABuildPathJobQueue::InitFreeLists()
{
    for (TINT i = 0; i < MAX_JOBS; i++)
        m_FreeJobs.PushBack(&m_aJobs[i]);
}

ABuildPathJob *ABuildPathJobQueue::AddNewJob(AAINavigator *a_pNavigator, const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius,
                                             TBOOL a_bUnused34, const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer)
{
    ABuildPathJob *pJob = static_cast<ABuildPathJob *>(m_FreeJobs.PopBack());
    pJob->Init(a_pNavigator, a_rvStart, a_rvGoal, a_fRadius, a_bUnused34, a_pFacing, a_eGroundGoal, a_eDoubleBuffer);
    m_PendingJobs.PushBack(pJob);
    return pJob;
}
