#ifndef TOSHI_TGCBUFFER_H
#define TOSHI_TGCBUFFER_H

#include "toshi/Defines.h"
#include "toshi/TDList.h"
#include "toshi/TMemory.h"

class TGCBuffer;

class TGCBufferNode : public TGenericDList::TNode {
public:
    TUINT8 *m_pData;       // 0x8
    TUINT32 m_uiUnused0C;     // 0xC
    TUINT32 m_uiSize;      // 0x10
    TUINT32 m_uiFlags;     // 0x14
};

class TGCBuffer : public TGCBufferNode {
public:
    TGCBuffer();
    static void DestroyBuffers();

    virtual void *Lock() = 0;
    virtual void Unlock() = 0;
    virtual void *GetData() = 0;
    virtual void Release();
    virtual void Unk28();
    virtual ~TGCBuffer();

    void Clear();
};

class TGCSingleBuffer : public TGCBuffer {
public:
    TGCSingleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TGCSingleBuffer();

    virtual void *Lock();
    virtual void Unlock();
    virtual void *GetData();
};

class TGCDoubleBuffer : public TGCBuffer {
public:
    TGCDoubleBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TGCDoubleBuffer();

    virtual void *Lock();
    virtual void Unlock();
    virtual void *GetData();
    virtual void Unk28();

    TINT16 m_uiNumBuffers; // 0x1C
    TINT16 m_uiCurrent;    // 0x1E
    struct Buffer {
        TUINT8 *m_pData; // 0x0
        TUINT32 m_uiPad; // 0x4
    };
    Buffer m_aBuffers[2]; // 0x20
};

class TGCImmediateBuffer : public TGCBuffer {
public:
    TGCImmediateBuffer(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag);
    virtual ~TGCImmediateBuffer();

    virtual void *Lock();
    virtual void Unlock();
    virtual void *GetData();
    virtual void Release();
    virtual void Unk28();

    TUINT32 m_uiAlignment; // 0x1C
    TUINT32 m_uiUnused20; // 0x20
};

#endif
