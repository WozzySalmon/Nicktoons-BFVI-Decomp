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

    ABuildPathJob();
    virtual ~ABuildPathJob();
    virtual TBOOL Run();
    virtual void Begin();

    TBOOL IsSuccessful() const TSTRIPPED;

    AAINavigator *m_pNavigator;                      // 0x10
    TVector4 m_vGoal __attribute__((aligned(16)));   // 0x20
    TFLOAT m_fRadius;                                // 0x30
    TBOOL m_bUnk34;                                  // 0x34
    TINT m_eGroundGoal;                              // 0x38
    TBOOL m_bHasFacing;                              // 0x3C
    TINT m_eDoubleBuffer;                            // 0x40
    TVector4 m_vFacing __attribute__((aligned(16))); // 0x50
    TINT m_eResult;                                  // 0x60: RESULT
    TINT m_eStage;                                   // 0x64
    AAINavigator::BuildPathState m_oState __attribute__((aligned(16))); // 0x70
};

inline TBOOL ABuildPathJob::IsSuccessful() const
{
    return m_eResult == RESULT_Success;
}

#endif
