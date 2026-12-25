#ifndef GAME_ABUILDPATHJOB_H
#define GAME_ABUILDPATHJOB_H

#include "game/AAINavigator.h"
#include "game/AJob.h"

// Builds the path of an AAINavigator (OpenToshi's), 0x90 bytes: from the
// ground under the goal, then the local probes, then the AI network.
class ABuildPathJob : public AJob {
public:
    // m_eResult
    enum RESULT {
        RESULT_Success,
        RESULT_Failed
    };

    // m_eStage
    enum STAGE {
        STAGE_CheckGround,
        STAGE_Local,
        STAGE_Network
    };

    ABuildPathJob() TSTRIPPED;
    virtual TBOOL Run();
    virtual void Begin();

    // Sets the job up.
    void Init(AAINavigator *a_pNavigator, const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius, TBOOL a_bUnused34,
              const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer) TSTRIPPED;
    TBOOL IsSuccessful() const TSTRIPPED;

    AAINavigator *m_pNavigator;                      // 0x10
    TVector4 m_vGoal;   // 0x20
    TFLOAT m_fRadius;                                // 0x30
    TBOOL m_bUnused34;                                  // 0x34
    TINT m_eGroundGoal;                              // 0x38
    TBOOL m_bHasFacing;                              // 0x3C
    TINT m_eDoubleBuffer;                            // 0x40
    TVector4 m_vFacing; // 0x50
    TINT m_eResult;                                  // 0x60: RESULT
    TINT m_eStage;                                   // 0x64
    AAINavigator::BuildPathState m_oState; // 0x70
};

inline ABuildPathJob::ABuildPathJob() {}

inline void ABuildPathJob::Init(AAINavigator *a_pNavigator, const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TFLOAT a_fRadius, TBOOL a_bUnused34,
                                const TVector4 *a_pFacing, TINT a_eGroundGoal, TINT a_eDoubleBuffer)
{
    m_pNavigator = a_pNavigator;
    m_oState.m_vStart = a_rvStart;
    m_vGoal = a_rvGoal;
    m_fRadius = a_fRadius;
    m_bUnused34 = a_bUnused34;
    m_eGroundGoal = a_eGroundGoal;
    m_bHasFacing = a_pFacing != TNULL;
    m_eDoubleBuffer = a_eDoubleBuffer;
    if (m_bHasFacing)
        m_vFacing = *a_pFacing;
}

inline TBOOL ABuildPathJob::IsSuccessful() const
{
    return m_eResult == RESULT_Success;
}

#endif
