// Unit 0x7F186B9C-0x7F186E0C: TVertexFactoryResource, as in Nicktoons Unite!.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TVertexFactoryResource.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TRenderInterface.h"

TDEFINE_CLASS(TVertexFactoryResource, TVertexFactoryResourceInterface, 0x10000, 4);

TVertexFactoryResource::TVertexFactoryResource() {}

TVertexFactoryResource::~TVertexFactoryResource() {}

TBOOL TVertexFactoryResource::Create(TVertexFactoryFormat *a_pVertexFormat, TUINT16 a_uiMaxStaticVertices,
                                     TUINT32 a_uiFlags)
{
    return TVertexFactoryResourceInterface::Create(a_pVertexFormat, a_uiMaxStaticVertices, a_uiFlags);
}

TVertexPoolResourceInterface *TVertexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticVertices,
                                                                         TUINT16 a_uiFlags)
{
    TVertexPoolResourceInterface *pPool = (TVertexPoolResourceInterface *)GetRenderer()->CreateResource(
        &TVertexPoolResource::ms_oClass, TNULL, this);
    pPool->Create(this, a_uiMaxStaticVertices, a_uiFlags);
    CreatePool(a_uiMaxStaticVertices, a_uiFlags);
    return pPool;
}
