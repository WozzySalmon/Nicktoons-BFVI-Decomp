#ifndef TOSHI_TRENDERCAPTURE_H
#define TOSHI_TRENDERCAPTURE_H

#pragma interface

#include "toshi/Defines.h"

// Copies the contents of the screen into a buffer, as in OpenBarnyard. Code in
// toshi/TRenderCapture.cpp.
class TRenderCapture {
public:
    virtual ~TRenderCapture() {}
    virtual TBOOL Create(TINT a_eFormat, TINT a_iWidth, TINT a_iHeight) = 0;
    virtual void Destroy() = 0;
    virtual TBOOL Request() = 0;
    virtual TBOOL Wait() = 0;
    virtual TBOOL Poll() = 0;
    virtual void *ObtainBuffer() = 0;
    virtual void ReleaseBuffer() = 0;
};

#endif
