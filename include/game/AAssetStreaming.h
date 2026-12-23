#ifndef GAME_AASSETSTREAMING_H
#define GAME_AASSETSTREAMING_H

#include "game/AMainThreadJob.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/TFileStream.h"

// Loads the game's files in the background, one job after the other
// (OpenBarnyard's AAssetStreaming, 0x440 bytes), kept in lbl_80135080. The
// music waits while it loads. Code in game/AAssetStreaming.cpp.
class AAssetStreaming : public TUnkSingletonBase<AAssetStreaming> {
public:
    AAssetStreaming();
    ~AAssetStreaming();

    // Takes an unused job of a type, and gives it back.
    AMainThreadJob *GetJob(TINT a_eType);
    void FreeJob(AMainThreadJob *a_pJob);

    void Update(TFLOAT a_fDeltaTime);
    void StartNextJob();
    TBOOL HasActiveJobs();
    void CancelAllJobs();
    void AddMainThreadJob(AMainThreadJob *a_pJob);

    static AAssetStreaming *ms_pSingleton __asm__("lbl_80135080");

private:
    void HoldMusic();
    void UpdateMusic();

public:
    T2DList<AMainThreadJob> m_oJobs;                                // 0x4
    AMainThreadJob *m_pCurrentJob;                                  // 0xC
    TFileStream m_oFileStream;                                      // 0x10
    void *m_pUnk408;                                                // 0x408
    TBOOL m_bFlag;                                                  // 0x40C
    TBOOL m_bMusicHeld;                                             // 0x410
    T2DList<AMainThreadJob> m_aFreeJobs[AMainThreadJob::NUM_TYPES]; // 0x414
    TFLOAT m_fWait;                                                 // 0x43C: before the next job, in a level
};

#endif
