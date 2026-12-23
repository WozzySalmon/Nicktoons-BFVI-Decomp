#ifndef GAME_AJOB_H
#define GAME_AJOB_H

#include "toshi/T2DList.h"

// A job of an AJobQueue (OpenToshi's), 0x10 bytes: the queue begins it, runs
// it once per frame until it's finished (SetReady); its owner reads the
// result and releases it (SetDone).
class AJob : public T2DList<AJob>::Node {
public:
    // m_uiFlags
    enum {
        FLAG_Ready = 1, // Run finished
        FLAG_Done = 2   // the owner has read the result: back to the free list
    };

    AJob();
    virtual ~AJob();
    virtual void SetReady();
    virtual void SetDone();
    virtual TBOOL Run() = 0; // TTRUE: finished
    virtual void Begin() = 0;

    TBOOL IsReady() const TSTRIPPED;
    TBOOL IsDone() const TSTRIPPED;
    void ClearFlags() TSTRIPPED;

    TUINT8 m_uiFlags; // 0x8
    // 0xC: vtable
};

inline TBOOL AJob::IsReady() const
{
    return m_uiFlags & FLAG_Ready;
}

inline TBOOL AJob::IsDone() const
{
    return m_uiFlags & FLAG_Done;
}

inline void AJob::ClearFlags()
{
    m_uiFlags = 0;
}

#endif
