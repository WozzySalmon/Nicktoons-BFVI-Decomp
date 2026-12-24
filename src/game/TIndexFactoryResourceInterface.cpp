// Unit 0x7F17C508-0x7F17C6E8: TIndexFactoryResourceInterface, as in Nicktoons
// Unite!.
#include <new>
#include "toshi/TIndexFactoryResourceInterface.h"

TDEFINE_CLASS_NORUNTIME(TIndexFactoryResourceInterface, TResource, 0x10000, 1);

TIndexFactoryResourceInterface::TIndexFactoryResourceInterface()
{
    m_uiNumPools = 0;
    m_IndexFormat.m_uiIndexSize = 0;
    m_uiMaxStaticIndices = 0;
    m_uiFlags = 0;
}

TIndexFactoryResourceInterface::~TIndexFactoryResourceInterface()
{
}

TBOOL TIndexFactoryResourceInterface::Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices,
                                            TUINT32 a_uiFlags)
{
    m_IndexFormat = *a_pIndexFormat;
    m_uiMaxStaticIndices = a_uiMaxStaticIndices;
    m_uiFlags = a_uiFlags;
    return TResource::Create();
}

TIndexPoolResourceInterface *TIndexFactoryResourceInterface::CreatePool(TUINT16 a_uiMaxStaticIndices,
                                                                        TUINT32 a_uiFlags)
{
    m_uiNumPools += 1;
    return TNULL;
}
