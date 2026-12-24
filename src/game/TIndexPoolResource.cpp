#include <new>
#include "toshi/TResource.h"
#include "toshi/TUtil.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TIndexPoolResource.h"
#include "toshi/TGCBuffer.h"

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

TDEFINE_CLASS(TIndexPoolResource, TIndexPoolResourceInterface, 0x10000, 4);

TIndexPoolResource::TIndexPoolResource() : m_pBuffer(TNULL) {}

TIndexPoolResource::~TIndexPoolResource() {}

TBOOL TIndexPoolResource::Create(TIndexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxIndices, TUINT16 a_uiFlags)
{
    if (!TIndexPoolResourceInterface::Create(a_pFactory, a_uiMaxIndices, a_uiFlags))
        return TFALSE;

    TBOOL bFlag = TFALSE;
    TUINT32 uiSize = (a_uiMaxIndices * GetFactory()->m_IndexFormat.m_uiIndexSize + 0x1F) & ~0x1F;
    if (a_uiFlags & 0x20)
        bFlag = TTRUE;
    TUINT uiType = m_uiFlags & 7;

    switch (uiType) {
        case 1:
            m_pBuffer = new TGCSingleBuffer(uiSize, 0x20, bFlag);
            break;
        case 2:
            m_pBuffer = new TGCDoubleBuffer(uiSize, 0x20, bFlag);
            break;
        case 4:
            m_pBuffer = new TGCImmediateBuffer(uiSize, 0x20, bFlag);
            break;
    }

    return TTRUE;
}

void TIndexPoolResource::OnDestroy()
{
    Invalidate();
    if (m_pBuffer)
        m_pBuffer->Release();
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

        a_pLockBuffer->pBuffer = (TUINT16 *)m_pBuffer->Lock();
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

    TUINT8 *pData = (TUINT8 *)m_pBuffer->GetData();
    TUINT32 uiSize = a_uiNewNumIndices * GetFactory()->m_IndexFormat.m_uiIndexSize;
    TUINT32 uiPad = ((uiSize + 0x1F) & ~0x1F) - uiSize;

    if (uiPad)
        TUtil::MemSet(pData + uiSize, 0, uiPad);

    m_pBuffer->Unlock();
}

void *TIndexPoolResource::GetIndices()
{
    return m_pBuffer->GetData();
}

TIndexFactoryResourceInterface *TIndexPoolResource::GetFactory() const
{
    return m_pFactory;
}
