// Unit game/ASpriteShader: ASpriteShader, ASpriteMaterial and ASpriteMesh.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "game/ASpriteShader.h"
#include "toshi/TRenderInterface.h"
#include "game/GXColor.h"
#include "toshi/TTextureResourceHAL.h"
#include "game/GXDraw.h"

ASpriteShader *TSingleton<ASpriteShader>::ms_pSingleton = TNULL;

extern const TVector2 g_avZero[] __asm__("_8TVector2.VEC_ZERO");

// The transform-enabled flag is bit 26 of m_uiFlags.
TDEFINE_CLASS_NORUNTIME(ASpriteShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMaterial, TMaterial, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASpriteMesh, TMesh, 0x10000, 1);

ASpriteShader::ASpriteShader()
    : m_bTransformChanged(TFALSE), m_itCurrentMesh(TNULL)
{
    TVector2 vUninitialised;
    m_iNumIndices = 0;
    m_iNumVertices = 0;
    m_pLineMaterial = TNULL;
    m_pFillMaterial = TNULL;
    m_uiMaxVertices = 0x28;
    m_uiMeshFlags = 100;
    m_uiMaxIndices = 0x28;
    m_fUnused18 = 1.0f;
    m_uiFlags = ((m_uiFlags & 0x7FFFFFFF) | 0x70000000) & 0xF3FFFFFF | 0x02000000;
    m_pInitialMeshAllocation = TNULL;
    m_uiUnused14 = 4;
    m_uiUnused1C = 4;
    m_uiUnused28 = 4;
    m_uiUnused20 = 5;
    m_uiUnused24 = 0;
    m_pMaterial = TNULL;
    m_uiColour = 0xFFFFFFFF;
    m_vUnused34 = vUninitialised;
    m_vUnused3C = vUninitialised;
    m_mTransform = TMatrix44::IDENTITY;
}

ASpriteShader::~ASpriteShader()
{
    ASpriteMaterial *pMaterial = m_pLineMaterial;
    pMaterial->OnDestroy();
    delete pMaterial;
    pMaterial = m_pFillMaterial;
    pMaterial->OnDestroy();
    delete pMaterial;
    TFree(m_pInitialMeshAllocation);
}

TBOOL ASpriteShader::Create()
{
    TBOOL bCreated = TShader::Create();
    if (bCreated) {
        TUINT32 uiStride;
        m_pInitialMeshAllocation = CreateMeshPool(256, &uiStride);
        for (TINT i = 0; i < 256; i++) {
            ASpriteMesh *pMesh = (ASpriteMesh *)((TUINT8 *)m_pInitialMeshAllocation + i * uiStride);
            pMesh->Create(m_uiMeshFlags | 0x4000, m_uiMaxVertices, m_uiMaxIndices);
            m_lMeshes.InsertTail(new ASpriteMeshNode(pMesh));
        }
    }
    return bCreated;
}

void ASpriteShader::OnDestroy()
{
    TShader::OnDestroy();
}

void ASpriteShader::SetTransformEnabled(TINT a_iEnable)
{
    ((ASpriteShaderFlags *)&m_uiFlags)->m_bTransformEnabled = a_iEnable;
}

void ASpriteShader::SetMaterial(ASpriteMaterial *a_pMaterial)
{
    if (m_pMaterial != a_pMaterial)
        m_pMaterial = a_pMaterial;
}

void ASpriteShader::SetTransform(const TMatrix44 &a_rcTransform)
{
    m_bTransformChanged = TTRUE;
    m_mTransform = a_rcTransform;
}

void ASpriteShader::RenderTriangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                const TVector2 &a_rUV2, const TVector2 &a_rPos3, const TVector2 &a_rUV3, TFLOAT a_fZ)
{
    RenderTriangle(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_rPos3.x, a_rPos3.y, a_fZ, a_rUV1.x, a_rUV1.y,
                a_rUV2.x, a_rUV2.y, a_rUV3.x, a_rUV3.y);
}

void ASpriteShader::RenderTriangle(const TFLOAT a_fX1, const TFLOAT a_fY1, const TFLOAT a_fX2, const TFLOAT a_fY2,
                                const TFLOAT a_fX3, const TFLOAT a_fY3, const TFLOAT a_fZ, const TFLOAT a_fU1,
                                const TFLOAT a_fV1, const TFLOAT a_fU2, const TFLOAT a_fV2, const TFLOAT a_fU3,
                                const TFLOAT a_fV3)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    ConvertMatrixToGX(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(0, GX_LEQUAL, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);

    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pMaterial->m_pTextures[0];
    GXSetColorUpdate(1);
    if (pTexture != TNULL) {
        pTexture->Bind(0, 0);
        GXSetNumChans(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(1);
        GXSetNumTevStages(1);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }

    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 3);
    GXWGFifo[0].m_fValue = a_fX1;
    GXWGFifo[0].m_fValue = a_fY1;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fU1;
    GXWGFifo[0].m_fValue = a_fV1;
    GXWGFifo[0].m_fValue = a_fX2;
    GXWGFifo[0].m_fValue = a_fY2;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fU2;
    GXWGFifo[0].m_fValue = a_fV2;
    GXWGFifo[0].m_fValue = a_fX3;
    GXWGFifo[0].m_fValue = a_fY3;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fU3;
    GXWGFifo[0].m_fValue = a_fV3;
    GXSetZMode(1, GX_LEQUAL, 0);
}

void ASpriteShader::RenderRectangle(const TVector2 &a_rPos1, const TVector2 &a_rUV1, const TVector2 &a_rPos2,
                                const TVector2 &a_rUV2, TFLOAT a_fZ)
{
    RenderRectangle(a_rPos1.x, a_rPos1.y, a_rPos2.x, a_rPos2.y, a_fZ, a_rUV1.x, a_rUV1.y, a_rUV2.x, a_rUV2.y);
}

void ASpriteShader::RenderRectangle(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ,
                                TFLOAT a_fU1, TFLOAT a_fV1, TFLOAT a_fU2, TFLOAT a_fV2)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;
    a_fZ = -10.0f;
    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    GXColor oWhite = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXSetChanAmbColor(GX_COLOR0A0, oWhite);
    GXSetChanMatColor(GX_COLOR1A1, oWhite);
    ConvertMatrixToGX(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_OR, GX_NEVER, 0);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetColorUpdate(1);

    switch (m_pMaterial->m_eBlendMode) {
    case ASpriteMaterial::BLENDMODE_OPAQUE:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
        break;
    case ASpriteMaterial::BLENDMODE_ADDITIVE:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        break;
    default:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    }

    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Bind(0, 0);
        GXSetNumChans(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }
    GXSetZMode(0, GX_LEQUAL, 0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(a_fX1, a_fY1, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU1, a_fV1);
    GXPosition3f32(a_fX1, a_fY2, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU1, a_fV2);
    GXPosition3f32(a_fX2, a_fY1, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU2, a_fV1);
    GXPosition3f32(a_fX2, a_fY2, a_fZ);
    GXColor1u32(uiColour);
    GXTexCoord2f32(a_fU2, a_fV2);
    GXSetZMode(1, GX_LEQUAL, 0);
    GXSetZCompLoc(1);
}

void ASpriteShader::RenderTriStrip(const TVector2 *a_pPositions, const TVector2 *a_pUVs, TINT a_iNumVertices)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    ConvertMatrixToGX(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetZCompLoc(0);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_OR, GX_NEVER, 0);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);

    switch (m_pMaterial->m_eBlendMode) {
    case ASpriteMaterial::BLENDMODE_OPAQUE:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
        break;
    case ASpriteMaterial::BLENDMODE_ADDITIVE:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
        break;
    default:
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
        break;
    }

    TTextureResourceHAL *pTexture = (TTextureResourceHAL *)m_pMaterial->m_pTextures[0];
    if (pTexture != TNULL) {
        pTexture->Bind(0, 0);
        GXSetNumChans(1);
        GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    } else {
        GXSetNumChans(1);
        GXSetNumTexGens(0);
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
        GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    }
    GXSetZMode(0, GX_LEQUAL, 0);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (TUINT16)a_iNumVertices);

    TFLOAT fZ = -10.0f;
    const TVector2 *pPos = a_pPositions;
    const TVector2 *pUV = a_pUVs;
    for (TINT i = 0; i < a_iNumVertices; i++) {
        GXPosition3f32(pPos->x, pPos->y, fZ);
        GXColor1u32(uiColour);
        GXTexCoord2f32(pUV->x, pUV->y);
        pPos++;
        pUV++;
    }
    GXSetZMode(1, GX_LEQUAL, 0);
    GXSetZCompLoc(1);
}

void ASpriteShader::RenderLine(const TVector2 &a_rFrom, const TVector2 &a_rTo, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    RenderLineImpl(a_rFrom.x, a_rFrom.y, a_rTo.x, a_rTo.y, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    RenderLineImpl(a_fX1, a_fY1, a_fX2, a_fY2, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderOutlineRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pLineMaterial);
    TFLOAT fMinX = a_rMin.x;
    TFLOAT fMinY = a_rMin.y;
    TFLOAT fMaxX = a_rMax.x;
    TFLOAT fMaxY = a_rMax.y;
    RenderLineImpl(fMinX, fMinY, fMaxX, fMinY, a_fZ);
    RenderLineImpl(fMaxX, fMinY, fMaxX, fMaxY, a_fZ);
    RenderLineImpl(fMaxX, fMaxY, fMinX, fMaxY, a_fZ);
    RenderLineImpl(fMinX, fMaxY, fMinX, fMinY, a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderFilledRectangle(const TVector2 &a_rMin, const TVector2 &a_rMax, TFLOAT a_fZ)
{
    ASpriteMaterial *pOldMaterial = m_pMaterial;
    SetMaterial(m_pFillMaterial);
    RenderRectangle(a_rMin, g_avZero[0], a_rMax, g_avZero[0], a_fZ);
    SetMaterial(pOldMaterial);
}

void ASpriteShader::RenderLineImpl(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2, TFLOAT a_fZ)
{
    GXMatrix oModelView;
    TMatrix44 oTransform;
    TUINT32 uiColour = m_uiColour;

    TRenderInterface::GetSingleton()->GetCurrentContext();
    oTransform = m_mTransform;
    ConvertMatrixToGX(&oModelView, &oTransform);
    GXLoadPosMtxImm(&oModelView, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetNumChans(1);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetZMode(0, GX_LEQUAL, 0);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);

    GXWGFifo[0].m_fValue = a_fX1;
    GXWGFifo[0].m_fValue = a_fY1;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXWGFifo[0].m_fValue = a_fX2;
    GXWGFifo[0].m_fValue = a_fY2;
    GXWGFifo[0].m_fValue = a_fZ;
    GXWGFifo[0].m_uiValue = uiColour;
    GXSetZMode(1, GX_LEQUAL, 1);
}

void ASpriteShader::BeginMeshGeneration()
{
    m_iNumIndices = 0;
    m_itCurrentMesh = m_lMeshes.End();
    m_iNumVertices = 0;
}

void ASpriteShader::EndMeshGeneration()
{
    if (m_itCurrentMesh != m_lMeshes.End()) {
        ASpriteMesh *pMesh = GetCurrentMesh();
        pMesh->Unlock((TUINT16)m_iNumVertices, (TUINT16)m_iNumIndices);
        if (pMesh->m_uiNumIndices != 0) {
            pMesh->Validate();
            pMesh->Render();
        }
    }
}

ASpriteMesh *ASpriteShader::GetCurrentMesh()
{
    return m_itCurrentMesh->m_pMesh;
}

ASpriteMaterial::ASpriteMaterial()
    : m_ePrimitiveType(0), m_eBlendMode(BLENDMODE_DEFAULT)
{
}

ASpriteMaterial::~ASpriteMaterial() {}

void ASpriteMaterial::SetBlendMode(TINT a_eBlendMode)
{
    m_eBlendMode = a_eBlendMode;
}

void ASpriteMaterial::SetPrimitiveType(TINT a_ePrimitiveType)
{
    m_ePrimitiveType = a_ePrimitiveType;
}

ASpriteMesh::ASpriteMesh()
    : m_uiFlags(0), m_uiNumVertices(0), m_uiNumIndices(0), m_pVertexPool(TNULL), m_pIndexPool(TNULL)
{
}

ASpriteMesh::~ASpriteMesh() {}

TBOOL ASpriteMesh::Validate()
{
    if (m_State & State_Validated)
        return TTRUE;

    if (m_pVertexPool == TNULL || m_pIndexPool == TNULL)
        return TFALSE;

    m_pVertexPool->Validate();
    m_pIndexPool->Validate();
    m_State |= State_Validated;
    return TTRUE;
}

void ASpriteMesh::Invalidate()
{
    if (m_State & State_Validated)
        m_State &= ~State_Validated;
}

TBOOL ASpriteMesh::Lock(void *a_pLockBuffer)
{
    return TTRUE;
}

void ASpriteMesh::Unlock(TUINT16 a_uiNumVertices, TUINT16 a_uiNumIndices)
{
}
