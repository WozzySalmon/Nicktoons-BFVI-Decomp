#include <new>
#include "toshi/TResource.h"
#include "toshi/TUtil.h"

struct TIndexFactoryFormat {
    TUINT32 m_uiIndexSize;
};

class TIndexFactoryResourceInterface : public TResource {
public:
    TUINT m_uiNumPools;                 // 0x2C
    TIndexFactoryFormat m_IndexFormat;  // 0x30
    TUINT16 m_uiMaxStaticIndices;       // 0x34
    TUINT32 m_uiFlags;                  // 0x38
};

class TUnk7F184240;

class TUnk7F183908 {
public:
    TUnk7F184240 *m_pNext; // 0x0
    TUnk7F184240 *m_pPrev; // 0x4
    TUINT8 *m_pData;       // 0x8
    TUINT32 m_uiUnk0C;     // 0xC
    TUINT32 m_uiSize;      // 0x10
    TUINT32 m_uiFlags;     // 0x14
};

class TUnk7F184240 : public TUnk7F183908 {
public:
    TUnk7F184240() __asm__("__12TUnk7F2B38EC");
    virtual void *Unk08();
    virtual void Unk10();
    virtual void *Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual ~TUnk7F184240();
};

class TUnk7F1843AC : public TUnk7F184240 {
public:
    TUnk7F1843AC(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("__12TUnk7F2B39D4UiUii");
};

class TUnk7F184500 : public TUnk7F184240 {
public:
    TUnk7F184500(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("__12TUnk7F2B3B28UiUii");

    TINT16 m_uiNumBuffers; // 0x1C
    TINT16 m_uiCurrent;    // 0x1E
    struct Buffer {
        TUINT8 *m_pData; // 0x0
        TUINT32 m_uiPad; // 0x4
    };
    Buffer m_aBuffers[2]; // 0x20
};

class TUnk7F184738 : public TUnk7F184240 {
public:
    TUnk7F184738(TUINT a_uiSize, TUINT a_uiAlignment, TBOOL a_bFlag) __asm__("__12TUnk7F2B3DA0UiUii");

    TUINT32 m_uiUnk1C; // 0x1C
    TUINT32 m_uiUnk20; // 0x20
};

class TIndexPoolResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    struct LockBuffer {
        LockBuffer()
        {
            pBuffer = TNULL;
            uiOffset = 0;
        }

        TUINT uiOffset;     // 0x0
        TUINT16 *pBuffer;   // 0x4
    };

    TIndexPoolResourceInterface() __asm__("__27TIndexPoolResourceInterface");
    virtual ~TIndexPoolResourceInterface();

    virtual void OnDestroy() __asm__("OnDestroy__27TIndexPoolResourceInterface");
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer) = 0;
    virtual void Unlock(TUINT16 a_uiNewNumIndices) = 0;
    virtual TBOOL Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags) __asm__("Create__27TIndexPoolResourceInterfaceP30TIndexFactoryResourceInterfaceUsUs");

    TIndexFactoryResourceInterface *m_pFactory; // 0x2C
    TUINT16 m_uiFlags;                         // 0x30
    TUINT16 m_uiMaxIndices;                    // 0x32
    TUINT16 m_uiNumIndices;                    // 0x34
    TUINT16 m_uiLockCount;                     // 0x36
};

class TIndexPoolResource : public TIndexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    TIndexPoolResource();
    virtual ~TIndexPoolResource();

    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void OnDestroy();
    virtual TBOOL Lock(LockBuffer *a_pLockBuffer);
    virtual void Unlock(TUINT16 a_uiNewNumIndices);
    virtual TBOOL Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags);

    void *Unk7F1836F4();
    TIndexFactoryResourceInterface *Unk7F18372C() const;

    TUnk7F184240 *m_pUnk38; // 0x38
};

TDEFINE_CLASS(TIndexPoolResource, TIndexPoolResourceInterface, 0x10000, 4);

TIndexPoolResource::TIndexPoolResource() : m_pUnk38(TNULL) {}

TIndexPoolResource::~TIndexPoolResource() {}

TBOOL TIndexPoolResource::Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags)
{
    if (!TIndexPoolResourceInterface::Create(a_pFactory, a_uiMaxIndices, a_uiFlags))
        return TFALSE;

    TBOOL bFlag = TFALSE;
    TUINT32 uiSize = (a_uiMaxIndices * Unk7F18372C()->m_IndexFormat.m_uiIndexSize + 0x1F) & ~0x1F;
    if (a_uiFlags & 0x20)
        bFlag = TTRUE;
    TUINT uiType = m_uiFlags & 7;

    switch (uiType) {
        case 1:
            m_pUnk38 = new TUnk7F1843AC(uiSize, 0x20, bFlag);
            break;
        case 2:
            m_pUnk38 = new TUnk7F184500(uiSize, 0x20, bFlag);
            break;
        case 4:
            m_pUnk38 = new TUnk7F184738(uiSize, 0x20, bFlag);
            break;
    }

    return TTRUE;
}

void TIndexPoolResource::OnDestroy()
{
    Invalidate();
    if (m_pUnk38)
        m_pUnk38->Unk20();
    TIndexPoolResourceInterface::OnDestroy();
}

TBOOL TIndexPoolResource::Validate()
{
    TUINT8 eState = m_eState;
    TUINT32 bValid;
    if ((eState & 2) == 0)
        bValid = 0;
    else
        bValid = eState & 1;
    TBOOL bResult = TTRUE;
    if (bValid != 1)
        bResult = TResource::Validate();
    return bResult;
}

void TIndexPoolResource::Invalidate()
{
    TUINT8 eState = m_eState;
    TUINT32 bValid;
    if ((eState & 2) == 0)
        bValid = 0;
    else
        bValid = eState & 1;
    if (bValid == 1)
        m_eState &= ~STATE_VALID;
}

TBOOL TIndexPoolResource::Lock(LockBuffer *a_pLockBuffer)
{
    TINT iLockCount = m_uiLockCount + 1;
    m_uiLockCount = (TUINT16)iLockCount;
    if ((TUINT16)iLockCount == 1) {
        TUINT uiType = m_uiFlags & 7;
        switch (uiType) {
            case 1:
                break;
            case 2:
                Validate();
                break;
            case 4:
                Validate();
                break;
        }

        a_pLockBuffer->pBuffer = (TUINT16 *)m_pUnk38->Unk08();
        return TTRUE;
    }
    return TFALSE;
}

void TIndexPoolResource::Unlock(TUINT16 a_uiNewNumIndices)
{
    if (m_uiLockCount == 0)
        return;
    if (--m_uiLockCount != 0)
        return;

    m_uiNumIndices = a_uiNewNumIndices;

    TUINT8 *pData = (TUINT8 *)m_pUnk38->Unk18();
    TUINT32 uiSize = a_uiNewNumIndices * Unk7F18372C()->m_IndexFormat.m_uiIndexSize;
    TUINT32 uiPad = ((uiSize + 0x1F) & ~0x1F) - uiSize;

    if (uiPad)
        TUtil::MemSet(pData + uiSize, 0, uiPad);

    m_pUnk38->Unk10();
}

void *TIndexPoolResource::Unk7F1836F4()
{
    return m_pUnk38->Unk18();
}

TIndexFactoryResourceInterface *TIndexPoolResource::Unk7F18372C() const
{
    return m_pFactory;
}
