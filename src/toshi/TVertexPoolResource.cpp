// TVertexPoolResource (include/toshi/TVertexPoolResource.h).
#include <new>
#include "toshi/TVertexPoolResource.h"
#include "toshi/TUtil.h"

TClass *TVertexPoolResource::GetClass() const { return &ms_oClass; }
TObject *TVertexPoolResource::CreateTObject() { return (TObject *)new TVertexPoolResource(); }
TObject *TVertexPoolResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TVertexPoolResource(); }
void TVertexPoolResource::InitialiseClass() {}
void TVertexPoolResource::DeinitialiseClass() {}
TClass TVertexPoolResource::ms_oClass("TVertexPoolResource", &TVertexPoolResourceInterface::ms_oClass, TVertexPoolResource::CreateTObject, TVertexPoolResource::CreateTObjectInPlace,
                       TVertexPoolResource::InitialiseClass, TVertexPoolResource::DeinitialiseClass, 0x10000,
                       sizeof(TVertexPoolResource), 4);

TVertexPoolResource::TVertexPoolResource()
{
    for (TUINT i = 0; i < 8; i++)
        m_auiStreamOffsets[i] = 0;
}

TVertexPoolResource::~TVertexPoolResource() {}

TBOOL TVertexPoolResource::Create(TVertexFactoryResourceInterface *a_pFactory, TUINT16 a_uiMaxVertices,
                                  TUINT16 a_uiFlags)
{
    if (!TVertexPoolResourceInterface::Create(a_pFactory, a_uiMaxVertices, a_uiFlags))
        return TFALSE;

    TBOOL bFlag = TFALSE;
    TVertexFactoryResourceInterface *pFactory = GetFactory();
    TUINT uiNumStreams = pFactory->m_VertexFormat.m_uiNumStreams;
    TUINT32 uiSize = 0;
    for (TUINT i = 0; i < uiNumStreams; i++) {
        m_auiStreamOffsets[i] = uiSize;
        uiSize += (pFactory->m_VertexFormat.m_aStreamFormats[i].m_uiVertexSize * a_uiMaxVertices + 0x1F) & ~0x1F;
    }

    if (a_uiFlags & 0x8)
        bFlag |= TTRUE;
    TUINT uiType = m_uiFlags & 7;

    switch (uiType) {
        case FLAGS_STATIC:
            m_pBuffer = new TGCSingleBuffer(uiSize, 0x20, bFlag);
            break;
        case FLAGS_DYNAMIC:
            m_pBuffer = new TGCDoubleBuffer(uiSize, 0x20, bFlag);
            break;
        case FLAGS_DYNAMIC_APPEND:
            m_pBuffer = new TGCImmediateBuffer(uiSize, 0x20, bFlag);
            break;
    }

    return TTRUE;
}

void TVertexPoolResource::OnDestroy()
{
    if (m_pBuffer) {
        m_pBuffer->Release();
    }
    TVertexPoolResourceInterface::OnDestroy();
}

TBOOL TVertexPoolResource::Validate()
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

void TVertexPoolResource::Invalidate()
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

TBOOL TVertexPoolResource::Lock(LockBuffer *a_pLockBuffer)
{
    TINT iLockCount = m_uiLockCount + 1;
    m_uiLockCount = (TUINT16)iLockCount;
    if ((TUINT16)iLockCount == 1) {
        TUINT uiType = m_uiFlags & 7;
        switch (uiType) {
            case FLAGS_STATIC:
                break;
            case FLAGS_DYNAMIC:
                Validate();
                break;
            case FLAGS_DYNAMIC_APPEND:
                Validate();
                break;
        }

        TUINT8 *pBase = (TUINT8 *)m_pBuffer->Lock();
        TUINT uiNumStreams = GetFactory()->m_VertexFormat.m_uiNumStreams;
        a_pLockBuffer->uiNumStreams = uiNumStreams;
        for (TUINT i = 0; i < uiNumStreams; i++)
            a_pLockBuffer->apStreams[i] = pBase + m_auiStreamOffsets[i];
        return TTRUE;
    }
    return TFALSE;
}

void TVertexPoolResource::Unlock(TUINT16 a_uiNewNumVertices)
{
    if (m_uiLockCount == 0)
        return;
    if (--m_uiLockCount != 0)
        return;

    m_uiNumVertices = a_uiNewNumVertices;

    TUINT8 *pBase = (TUINT8 *)m_pBuffer->GetData();
    TVertexFactoryFormat *pFormat = &GetFactory()->m_VertexFormat;
    TUINT uiNumStreams = pFormat->m_uiNumStreams;
    for (TUINT i = 0; i < uiNumStreams; i++) {
        TUINT32 uiSize = m_uiNumVertices * pFormat->m_aStreamFormats[i].m_uiVertexSize;
        TUINT32 uiPad = ((uiSize + 0x1F) & ~0x1F) - uiSize;

        if (uiPad)
            TUtil::MemSet(pBase + m_auiStreamOffsets[i] + uiSize, 0, uiPad);
    }

    m_pBuffer->Unlock();
}

TUINT8 *TVertexPoolResource::GetStream(TUINT a_uiStream)
{
    return (TUINT8 *)m_pBuffer->GetData() + m_auiStreamOffsets[a_uiStream];
}

TVertexFactoryResourceInterface *TVertexPoolResource::GetFactory() const
{
    return m_pFactory;
}
