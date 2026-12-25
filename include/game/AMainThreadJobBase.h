#ifndef GAME_AMAINTHREADJOBBASE_H
#define GAME_AMAINTHREADJOBBASE_H
#pragma interface

#include "toshi/TMemory.h"
#include "toshi/T2DList.h"

// Apart from AMainThreadJob.h, because game/ATerrainVISGroup.cpp has a second copy
// of this class's table only (AMAINTHREADJOB_SECOND_COPY).

// The jobs of AAssetStreaming (OpenBarnyard's AMainThreadJob and its
// classes): each has a file read on the stream's thread and does the rest on
// the main one. Code in game/AMainThreadJob.cpp.
class AMainThreadJob : public T2DList<AMainThreadJob>::Node {
public:
    // Which of AAssetStreaming's lists a job comes from.
    enum TYPE {
        TYPE_MatLib,
        TYPE_KeyframeLib,
        TYPE_Model,
        TYPE_TRB,
        TYPE_KeyframeLibStream,
        NUM_TYPES,
        TYPE_MatLibBlock = 7
    };

    AMainThreadJob() TSTRIPPED;
#ifdef AMAINTHREADJOB_SECOND_COPY
    virtual ~AMainThreadJob() TSTRIPPED;
#else
    virtual ~AMainThreadJob() {}
#endif
    virtual TINT GetType() = 0;
    virtual void BeginJob() = 0;
    // TTRUE when it is done.
    virtual TBOOL RunJob() = 0;
#ifdef AMAINTHREADJOB_SECOND_COPY
    virtual TBOOL CancelJob() TSTRIPPED;
#else
    virtual TBOOL CancelJob() { return TFALSE; }
#endif

    TBOOL IsFinished() const TSTRIPPED;
    void SetCanBeCancelled(TBOOL a_bCanBeCancelled) TSTRIPPED;

    TBOOL m_bIsFinished;     // 0x8
    TBOOL m_bCanBeCancelled; // 0xC
};

#ifdef AMAINTHREADJOB_SECOND_COPY
inline AMainThreadJob::~AMainThreadJob() {}
inline TBOOL AMainThreadJob::CancelJob() { return TFALSE; }
#endif
inline AMainThreadJob::AMainThreadJob() : m_bIsFinished(TFALSE), m_bCanBeCancelled(TFALSE) {}
inline void AMainThreadJob::SetCanBeCancelled(TBOOL a_bCanBeCancelled) { m_bCanBeCancelled = a_bCanBeCancelled; }
inline TBOOL AMainThreadJob::IsFinished() const { return m_bIsFinished; }

#endif
