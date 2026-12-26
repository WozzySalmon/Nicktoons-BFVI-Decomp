#ifndef TOSHI_TRENDERCAPTUREGC_H
#define TOSHI_TRENDERCAPTUREGC_H

#include "toshi/TRenderCapture.h"

// The GameCube renderer's one (0x1C bytes): it never fills its buffer. Code in
// toshi/TRenderCaptureGC.cpp.
class TRenderCaptureGC : public TRenderCapture {
public:
    TRenderCaptureGC();
    virtual ~TRenderCaptureGC();
    virtual TBOOL Create(TINT a_eFormat, TINT a_iWidth, TINT a_iHeight);
    virtual void Destroy();
    virtual TBOOL Request();
    virtual TBOOL Wait();
    virtual TBOOL Poll();
    virtual void *ObtainBuffer();
    virtual void ReleaseBuffer();

    void *m_pBuffer; // 0x4
    TINT m_eFormat;  // 0x8
    TINT m_iWidth;   // 0xC
    TINT m_iHeight;  // 0x10
    TINT m_iUnused14;   // 0x14
    TINT m_iUnused18;   // 0x18
};

#endif
