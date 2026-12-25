// The GameCube part of the renderer (Unite's game/Unk7F062310.cpp; OpenToshi's
// ARenderer_Win.cpp).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ARenderer.h"
#include "toshi/TIndexFactoryResourceInterface.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TScene.h"
#include "toshi/TVertexFactoryResourceInterface.h"

TBOOL ARenderer::CreateTRender()
{
    TRenderGCInterface *pRender = new TRenderGCInterface;
    pRender->m_bCreateSystemResources = TFALSE;
    pRender->Create();
    pRender->CreateDisplay(TNULL);
    CreateTRenderResources();
    return TTRUE;
}

TBOOL ARenderer::CreateTRenderResources()
{
    TRenderInterface *pRender = TRenderInterface::ms_pSingleton;
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "VFactories", TNULL), 0);
    TVertexFactoryFormat oFormat;
    TResource *pResource = pRender->CreateResource(TClass::Find("TVertexFactoryResource", TNULL), "VFSYSVNDUV1", pRender->GetSystemResource(0));
    pRender->SetResourceExplicit(pResource, 1);
    oFormat.SetNumStreams(3);
    oFormat.GetStreamFormat(0)->m_uiVertexSize = 0xC;
    oFormat.GetStreamFormat(0)->m_uiUnused4 = 0;
    oFormat.GetStreamFormat(1)->m_uiVertexSize = 4;
    oFormat.GetStreamFormat(1)->m_uiUnused4 = 0;
    oFormat.GetStreamFormat(2)->m_uiVertexSize = 8;
    oFormat.GetStreamFormat(2)->m_uiUnused4 = 0;
    static_cast<TVertexFactoryResourceInterface *>(pResource)->Create(&oFormat, 10000, 0);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Shaders", TNULL), 0xB);
    pResource = pRender->CreateResource(&TNullResource::ms_oClass, "IFactories", TNULL);
    pRender->SetResourceExplicit(pResource, 9);
    pResource = pRender->CreateResource(TClass::Find("TIndexFactoryResource", TNULL), "IFSYS", pRender->GetSystemResource(9));
    pRender->SetResourceExplicit(pResource, 0xA);
    TIndexFactoryFormat oIndexFormat;
    oIndexFormat.m_uiIndexSize = 3;
    static_cast<TIndexFactoryResourceInterface *>(pRender->GetSystemResource(0xA))->Create(&oIndexFormat, 10000, 0);
    TResource *pStorage = pRender->CreateResource(&TNullResource::ms_oClass, "Storage", TNULL);
    pRender->SetResourceExplicit(pStorage, 0x15);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Meshes", pStorage), 0x16);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Textures", pStorage), 0x17);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "Sounds", pStorage), 0x18);
    pRender->SetResourceExplicit(pRender->CreateResource(&TNullResource::ms_oClass, "GFXFiles", pStorage), 0x19);
    TResource *pScene = pRender->CreateResource(&TScene::ms_oClass, "Scene", TNULL);
    pRender->SetResourceExplicit(pScene, 0x1A);
    pScene->Create();
    return TTRUE;
}
