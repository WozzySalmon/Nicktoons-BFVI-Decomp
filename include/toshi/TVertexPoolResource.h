#ifndef TOSHI_TVERTEXPOOLRESOURCE_H
#define TOSHI_TVERTEXPOOLRESOURCE_H

#include "toshi/TVertexPoolResourceInterface.h"
#include "toshi/TVertexFactoryResourceInterface.h"

// The GameCube vertex data buffers the pool allocates (the code is in
// game/Unk7F184240.cpp). The first 0x18 bytes are an intrusive list node;
// the virtual functions start after it, at 0x18.
class TUnk7F184240;

class TUnk7F184240 {
public:
    TUnk7F184240 *m_pNext; // 0x0
    TUnk7F184240 *m_pPrev; // 0x4
    TUINT8 *m_pData;       // 0x8
    TUINT32 m_uiUnk0C;     // 0xC
    TUINT32 m_uiSize;      // 0x10
    TUINT32 m_uiFlags;     // 0x14

    virtual TUINT8 *Lock() = 0;
    virtual void Unlock() = 0;
    virtual TUINT8 *GetData() = 0;
    virtual void Release();
    virtual void Unk28();
    virtual ~TUnk7F184240();
};

// The single buffer: 0x1C bytes.
class TUnk7F1843AC : public TUnk7F184240 {
public:
    TUnk7F1843AC(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("__15TGCSingleBufferUiUii");
    virtual ~TUnk7F1843AC();

    virtual TUINT8 *Lock();
    virtual void Unlock();
    virtual TUINT8 *GetData();
};

// Two buffers, alternating; the pointers are at 0x20 and 0x28.
class TUnk7F184500 : public TUnk7F184240 {
public:
    TUnk7F184500(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("__15TGCDoubleBufferUiUii");
    virtual ~TUnk7F184500();

    virtual TUINT8 *Lock();
    virtual void Unlock();
    virtual TUINT8 *GetData();
    virtual void Release();
    virtual void Unk28();

    TUINT16 m_uiNumBuffers; // 0x1C
    TUINT16 m_uiCurrent;    // 0x1E
    struct Buffer {
        TUINT8 *m_pData; // 0x0
        TUINT32 m_uiPad; // 0x4
    };
    Buffer m_aBuffers[2]; // 0x20
};

// One buffer, with a second 0x1C-byte field.
class TUnk7F184738 : public TUnk7F184240 {
public:
    TUnk7F184738(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("__12TUnk7F2B3DA0UiUii");
    virtual ~TUnk7F184738();

    virtual TUINT8 *Lock();
    virtual void Unlock();
    virtual TUINT8 *GetData();
    virtual void Release();
    virtual void Unk28();

    TUINT32 m_uiUnk1C; // 0x1C
    TUINT32 m_uiUnk20; // 0x20
};

// The GameCube vertex pool (0x60 bytes).
class TVertexPoolResource : public TVertexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    TVertexPoolResource();
    virtual ~TVertexPoolResource();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNewNumVertices);
    virtual TBOOL Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices,
                         TUINT16 a_uiFlags);

    TUINT8 *GetStream(TUINT a_uiStream);
    TVertexFactoryResourceInterface *GetFactory() const;

    TUINT8 m_aUnk38[4];       // 0x38
    TUINT32 m_aUnk3C[8];      // 0x3C: offsets into the vertex buffer
    TUnk7F184240 *m_pUnk5C;   // 0x5C
};

#endif
