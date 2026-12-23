#ifndef TOSHI_TFILESTREAM_H
#define TOSHI_TFILESTREAM_H

#pragma interface

#include "toshi/TMemory.h"
#include "toshi/TThread.h"
#include "toshi/TFifo.h"
#include "toshi/TSemaphore.h"

class TTRB;

class TFileStreamJob {
public:
    TFileStreamJob(TSemaphore *a_pSemaphore) TSTRIPPED;
    virtual ~TFileStreamJob() {}
    virtual void Process() = 0;

    TSemaphore *m_pSemaphore; // 0x0
    TBOOL m_bIsProcessed;     // 0x4
};

inline TFileStreamJob::TFileStreamJob(TSemaphore *a_pSemaphore) : m_pSemaphore(a_pSemaphore), m_bIsProcessed(TTRUE)
{
}

class TTRBStreamJob : public TFileStreamJob {
public:
    TTRBStreamJob();
    virtual ~TTRBStreamJob() {}
    virtual void Process();

    void Init(TTRB *a_pTRB, const TCHAR *a_szFileName);

    TTRB *m_pTRB;            // 0xC
    TCHAR m_szFileName[128]; // 0x10
};

class TFileStream : public TThread {
public:
    TFileStream();
    virtual void Main();
    virtual ~TFileStream();

    void AddStream(TFileStreamJob *a_pJob);

    TFifo<TFileStreamJob *, 32> m_Jobs; // 0x330
};

#endif
