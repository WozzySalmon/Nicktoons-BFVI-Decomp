// Registers class TVertexPoolResourceInterface.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TResource.h"
#include "toshi/TVertexFactoryResourceInterface.h"
#include "toshi/TVertexPoolResourceInterface.h"

TDEFINE_CLASS_NORUNTIME(TVertexPoolResourceInterface, TResource, 0x10000, 1);

TVertexPoolResourceInterface::TVertexPoolResourceInterface()
{
    m_pFactory = TNULL;
    m_uiFlags = 0;
    m_uiMaxVertices = 0;
    m_uiNumVertices = 0;
    m_uiLockCount = 0;
}

TVertexPoolResourceInterface::~TVertexPoolResourceInterface() {}

TBOOL TVertexPoolResourceInterface::Create(TVertexFactoryResourceInterface *a_pFactory,
                                           TUINT16 a_uiMaxVertices, TUINT16 a_uiFlags)
{
    m_pFactory = a_pFactory;
    m_uiMaxVertices = a_uiMaxVertices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

void TVertexPoolResourceInterface::OnDestroy()
{
    m_pFactory->m_uiNumPools -= 1;
    TResource::OnDestroy();
}
