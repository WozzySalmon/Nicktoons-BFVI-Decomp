#ifndef TOSHI_TUNK7F192AB8_H
#define TOSHI_TUNK7F192AB8_H

#include "toshi/TRenderCapture.h"

// The GameCube renderer's one (0x1C bytes): it never fills its buffer. Code in
// game/Unk7F192AB8.cpp.
class TUnk7F192AB8 : public TRenderCapture {
public:
    TUnk7F192AB8();
    virtual ~TUnk7F192AB8();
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
    TINT m_iUnk14;   // 0x14
    TINT m_iUnk18;   // 0x18
};

#endif
