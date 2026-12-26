// Registers classes ASysShaderHAL, ASysMaterialHAL and ASysMeshHAL.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TMatrix44.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TVertexPoolResource.h"
#include "toshi/TMesh.h"
#include "game/ASysShaderHAL.h"
#include "game/GXColor.h"
#include "game/GXDraw.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TIndexPoolResource.h"
#include "toshi/TRenderPacket.h"
#include "toshi/TRenderContext.h"


class ASysMaterialHAL : public ASysMaterial {
    TDECLARE_CLASS();

public:
    ASysMaterialHAL();
    virtual ~ASysMaterialHAL();
    virtual void PreRender();
    virtual void PostRender();
    virtual TBOOL Create(TINT a_eBlendMode);
    virtual void SetBlendMode(TINT a_eBlendMode);
    void SetOrderTable(TOrderTable *a_pOrderTable);

    TOrderTable *m_pAssignedOrderTable; // 0x70
};

class ASysMeshHAL : public ASysMesh {
    TDECLARE_CLASS();

public:
    ASysMeshHAL();
    virtual ~ASysMeshHAL();
    virtual TBOOL Render();
    virtual void Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices);
    virtual void SetZBias(TINT a_iZBias);

    TUINT8 m_aUnk34[0x14]; // 0x34
};

void GXSetFog(TINT a_iType, TFLOAT a_fStartZ, TFLOAT a_fEndZ, TFLOAT a_fNearZ, TFLOAT a_fFarZ,
                 GXColor a_oColour) __asm__("GXSetFog");
TINT g_iSysStateSet = 1;
TINT g_iSkipSysMeshes = 0;


TClass *ASysShaderHAL::GetClass() const { return &ms_oClass; }
TObject *ASysShaderHAL::CreateTObject() { return (TObject *)new ASysShaderHAL(); }
TObject *ASysShaderHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASysShaderHAL(); }
void ASysShaderHAL::InitialiseClass() {}
void ASysShaderHAL::DeinitialiseClass() {}
TClass ASysShaderHAL::ms_oClass("ASysShaderHAL", &ASysShader::ms_oClass, ASysShaderHAL::CreateTObject, ASysShaderHAL::CreateTObjectInPlace,
                       ASysShaderHAL::InitialiseClass, ASysShaderHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASysShaderHAL), 4);

TClass *ASysMaterialHAL::GetClass() const { return &ms_oClass; }
TObject *ASysMaterialHAL::CreateTObject() { return (TObject *)new ASysMaterialHAL(); }
TObject *ASysMaterialHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASysMaterialHAL(); }
void ASysMaterialHAL::InitialiseClass() {}
void ASysMaterialHAL::DeinitialiseClass() {}
TClass ASysMaterialHAL::ms_oClass("ASysMaterialHAL", &ASysMaterial::ms_oClass, ASysMaterialHAL::CreateTObject, ASysMaterialHAL::CreateTObjectInPlace,
                       ASysMaterialHAL::InitialiseClass, ASysMaterialHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASysMaterialHAL), 16);

TClass *ASysMeshHAL::GetClass() const { return &ms_oClass; }
TObject *ASysMeshHAL::CreateTObject() { return (TObject *)new ASysMeshHAL(); }
TObject *ASysMeshHAL::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASysMeshHAL(); }
void ASysMeshHAL::InitialiseClass() {}
void ASysMeshHAL::DeinitialiseClass() {}
TClass ASysMeshHAL::ms_oClass("ASysMeshHAL", &ASysMesh::ms_oClass, ASysMeshHAL::CreateTObject, ASysMeshHAL::CreateTObjectInPlace,
                       ASysMeshHAL::InitialiseClass, ASysMeshHAL::DeinitialiseClass, 0x10000,
                       sizeof(ASysMeshHAL), 4);

ASysShaderHAL::ASysShaderHAL()
{
}

ASysShaderHAL::~ASysShaderHAL()
{
}

TBOOL ASysShaderHAL::Create()
{
    m_oOrderTable0.Create(this, -1000);
    m_oOrderTable1.Create(this, 4500);
    m_oOrderTable2.Create(this, 4501);
    m_oOrderTable3.Create(this, -4490);
    return TShader::Create();
}

void ASysShaderHAL::OnDestroy()
{
    TShader::OnDestroy();
}

TBOOL ASysShaderHAL::Validate()
{
    return TShader::Validate();
}

void ASysShaderHAL::Invalidate()
{
    if (m_State & 2) {
        TShader::Invalidate();
    }
}

ASysMesh *ASysShaderHAL::CreateMesh(const TCHAR *a_szName)
{
    Validate();
    ASysMeshHAL *pMesh = new ASysMeshHAL();
    pMesh->m_pOwnerShader = this;
    return pMesh;
}

ASysMaterial *ASysShaderHAL::CreateMaterial(const TCHAR *a_szName)
{
    Validate();
    ASysMaterialHAL *pMaterial = new ASysMaterialHAL();
    pMaterial->m_pShader = this;
    return pMaterial;
}

void ASysShaderHAL::Render(void *a_pRenderPacket)
{
    TRenderPacket *pPacket = (TRenderPacket *)a_pRenderPacket;
    ASysMesh *pMesh = static_cast<ASysMesh *>(pPacket->m_pMesh);
    TRenderInterface::GetSingleton()->GetCurrentContext();

    GXMatrix oModelView;
    TVertexPoolResource *pVertexPool = static_cast<TVertexPoolResource *>(pMesh->GetVertexPool());
    TIndexPoolResource *pIndexPool = static_cast<TIndexPoolResource *>(pMesh->GetIndexPool());

    TUINT8 *pStream0 = pVertexPool->GetStream(0);
    TUINT8 *pStream1 = pVertexPool->GetStream(1);
    TUINT8 *pStream2 = pVertexPool->GetStream(2);
    GXSetArray(GX_VA_POS, pStream0, 0xC);
    GXSetArray(GX_VA_CLR0, pStream1, 4);
    GXSetArray(GX_VA_TEX0, pStream2, 8);
    ConvertMatrixToGX(&oModelView, &pPacket->m_oModelViewMatrix);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, pIndexPool->m_uiNumIndices);

    TUINT8 *pIndices = (TUINT8 *)pIndexPool->GetIndices();
    TUINT32 i = 0;
    while (i < pIndexPool->m_uiNumIndices) {
        GXWGFifo[0].m_usValue = pIndices[0];
        i++;
        GXWGFifo[0].m_usValue = pIndices[1];
        GXWGFifo[0].m_usValue = pIndices[2];
        pIndices += 3;
    }
}

void ASysShaderHAL::Flush()
{
    TRenderInterface::GetSingleton()->GetCurrentContext();
    m_oOrderTable0.Render();
    m_oOrderTable1.Render();
    GXSetZCompLoc(1);
}

void ASysShaderHAL::StartFlush()
{
    g_iSysStateSet = 1;
    GXSetZMode(1, GX_LEQUAL, 0);
    GXSetColorUpdate(1);
    GXSetDstAlpha(1, 0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetAlphaCompare(GX_GEQUAL, 1, GX_AOP_OR, GX_NEVER, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_INDEX16);
    GXSetVtxDesc(GX_VA_CLR0, GX_INDEX16);
    GXSetVtxDesc(GX_VA_TEX0, GX_INDEX16);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    TRenderInterface::GetSingleton()->GetCurrentContext();
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
}

void ASysShaderHAL::EndFlush()
{
    GXColor oColour = { 0, 0, 0, 0 };
    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, oColour);
    GXSetColorUpdate(1);
    GXSetZCompLoc(1);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
}

ASysMaterialHAL::ASysMaterialHAL()
    : m_pAssignedOrderTable(TNULL)
{
}

ASysMaterialHAL::~ASysMaterialHAL()
{
    SetOrderTable(TNULL);
}

TBOOL ASysMaterialHAL::Create(TINT a_eBlendMode)
{
    SetBlendMode(a_eBlendMode);
    return TMaterial::Create();
}

void ASysMaterialHAL::SetBlendMode(TINT a_eBlendMode)
{
    switch (a_eBlendMode) {
    case BLENDMODE_DEFAULT:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable0);
        break;
    case BLENDMODE_ADDITIVE:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable2);
        break;
    case BLENDMODE_5:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable3);
        break;
    default:
        SetOrderTable(&((ASysShaderHAL *)m_pShader)->m_oOrderTable1);
        break;
    }
    ASysMaterial::SetBlendMode(a_eBlendMode);
}

void ASysMaterialHAL::SetOrderTable(TOrderTable *a_pOrderTable)
{
    TOrderTable *pOrderTable = m_pAssignedOrderTable;

    if (a_pOrderTable != pOrderTable) {
        if (pOrderTable)
            pOrderTable->DeregisterMaterial(m_pRegMaterial);
        if (a_pOrderTable)
            a_pOrderTable->RegisterMaterial(this);
        m_pAssignedOrderTable = a_pOrderTable;
    }
}

void ASysMaterialHAL::PreRender()
{
    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pTextures[0];
    g_iSysStateSet = 1;

    if (pTexture) {
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumTevStages(1);
        pTexture->Bind(0, 0);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    } else {
        GXSetNumTexGens(0);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }

    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    switch (m_eBlendMode) {
    case BLENDMODE_DEFAULT:
        if (!pTexture)
            GXSetZCompLoc(1);
        else if (pTexture->m_iFormat == GX_TF_RGB5A3)
            GXSetZCompLoc(0);
        else if (pTexture->m_iFormat == GX_TF_RGBA8)
            GXSetZCompLoc(0);
        else if (pTexture->m_iPaletteFormat != GX_TL_RGB5A3)
            GXSetZCompLoc(1);
        else if (pTexture->m_iFormat == GX_TF_C4)
            GXSetZCompLoc(0);
        else if (pTexture->m_iFormat == GX_TF_C8)
            GXSetZCompLoc(0);
        else if (pTexture->m_iFormat == GX_TF_C14X2)
            GXSetZCompLoc(0);
        else
            GXSetZCompLoc(1);
        break;
    case BLENDMODE_TRANSLUCENT:
        GXSetZCompLoc(0);
        break;
    case BLENDMODE_2:
        GXSetZCompLoc(0);
        break;
    case BLENDMODE_ADDITIVE:
        GXSetZCompLoc(0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_AND);
        break;
    case BLENDMODE_4:
        GXSetZCompLoc(0);
        break;
    case BLENDMODE_5:
        GXSetZCompLoc(0);
        break;
    }
}

void ASysMaterialHAL::PostRender()
{
}

ASysMeshHAL::ASysMeshHAL()
{
}

ASysMeshHAL::~ASysMeshHAL() {}

TBOOL ASysMeshHAL::Render()
{
    if (g_iSkipSysMeshes != 1) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TRegMaterial *pRegMaterial = m_pMaterial->m_pRegMaterial;
        TRenderPacket *pPacket = pRegMaterial->AddRenderPacket(this);
        pPacket->SetModelViewMatrix(pContext->m_oModelViewMatrix);
    }
    return TTRUE;
}

void ASysMeshHAL::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
    ASysMesh::Unlock(a_uiNumVertices, a_uiNumIndices);
}

inline void ASysMeshHAL::SetZBias(TINT a_iZBias)
{
}
