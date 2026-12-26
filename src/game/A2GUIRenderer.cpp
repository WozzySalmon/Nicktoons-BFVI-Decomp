// The renderer of the game's GUI.
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TUtil.h"
#include "game/A2GUIMaterial.h"
#include "game/ATextureLibraryManager.h"
#include "game/GXDraw.h"
#include "game/PoolBlocks.h"
#include "game/A2GUIRenderer.h"
#include "toshi/TTextureResourceHAL.h"
#include "toshi/TGFX_GC.h"
#include "toshi/T2GUI.h"

A2GUIRenderer::A2GUIRenderer()
    : m_pTransforms(TNULL), m_iTransformCount(0), m_bIsTransformDirty(TFALSE)
{
    m_pTransforms = new (g_apPoolBlocks[0]) T2GUITransform[MAX_NUM_TRANSFORMS];
    m_puiCharSet = new (g_apPoolBlocks[0]) TUINT32[NUM_CHARS / 32];
    TUtil::MemSet(m_puiCharSet, 0, NUM_CHARS / 8);
    SetCharSet(m_puiCharSet, NUM_CHARS);
    AddCharToSet(0x173);
    AddCharToSet(0x174);
    AddCharToSet(0x176);
    AddCharToSet(0x175);
    AddCharToSet(0x170);
    AddCharToSet(0x168);
    AddCharToSet(0x167);
    AddCharToSet(0x169);
    AddCharToSet(0x17D);
}

A2GUIRenderer::~A2GUIRenderer()
{
    delete[] m_puiCharSet;
    delete[] m_pTransforms;
}

T2GUIMaterial *A2GUIRenderer::CreateMaterial(TTexture *a_pTexture)
{
    A2GUIMaterial *pMaterial = new (g_apPoolBlocks[0]) A2GUIMaterial();
    pMaterial->Create();
    pMaterial->SetTexture(0, a_pTexture);
    return (T2GUIMaterial *)pMaterial;
}

T2GUIMaterial *A2GUIRenderer::CreateMaterial(const TCHAR *a_szTextureName)
{
    return CreateMaterial(GetTexture(a_szTextureName));
}

void A2GUIRenderer::DestroyMaterial(T2GUIMaterial *a_pMaterial)
{
    A2GUIMaterial *pMaterial = (A2GUIMaterial *)a_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
    }
}

TTexture *A2GUIRenderer::GetTexture(const TCHAR *a_szTextureName)
{
    AT2TextureNode *pNode = ATextureLibraryManager::ms_pSingleton->FindTexture(a_szTextureName);
    if (pNode)
        return (TTexture *)pNode->m_pTexture;
    return TNULL;
}

TINT A2GUIRenderer::GetWidth(T2GUIMaterial *a_pMaterial)
{
    return ((TTextureResourceHAL *)((A2GUIMaterial *)a_pMaterial)->m_pTextures[0])->m_auiSize98[0];
}

TINT A2GUIRenderer::GetHeight(T2GUIMaterial *a_pMaterial)
{
    return ((TTextureResourceHAL *)((A2GUIMaterial *)a_pMaterial)->m_pTextures[0])->m_auiSize98[1];
}

void A2GUIRenderer::ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TRenderInterface::DisplayParams *pParams = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = pParams->m_iWidth / fWidth;
    TFLOAT fScaleY = pParams->m_iHeight / fHeight;
    a_rfX /= fScaleX;
    a_rfY /= fScaleY;
}

void A2GUIRenderer::BeginScene()
{
    TRenderInterface::ms_pSingleton->BeginEndSceneHAL();
    GXSetViewport(1.0f, 1.0f, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight, 0.0f, 1.0f);
    GXMatrix44 oProjection;
    C_MTXOrtho(&oProjection, 0.0f, g_oVideoState.m_oMode.efbHeight, 0.0f, g_oVideoState.m_oMode.fbWidth, 0.0f, -16777215.0f);
    GXSetProjection(&oProjection, GX_ORTHOGRAPHIC);
    GXMatrix oIdentity;
    PSMTXIdentity(&oIdentity);
    GXLoadNrmMtxImm(&oIdentity, GX_PNMTX0);
    GXLoadPosMtxImm(&oIdentity, GX_PNMTX0);
    GXSetCullMode(GX_CULL_NONE);
    GXSetZMode(0, GX_LEQUAL, 0);
    GXSetZCompLoc(0);
    GXSetColorUpdate(1);
    GXSetAlphaCompare(GX_GEQUAL, 0, GX_AOP_OR, GX_NEVER, 0);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXColor oWhite = { 255, 255, 255, 255 };
    GXSetChanAmbColor(GX_COLOR0A0, oWhite);
    GXSetChanMatColor(GX_COLOR1A1, oWhite);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);

    TRenderInterface::DisplayParams *pParams = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = pParams->m_iWidth / fWidth;
    TFLOAT fScaleY = pParams->m_iHeight / fHeight;
    m_pTransforms[m_iTransformCount].m_aVectors[0].Set(fScaleX, 0.0f);
    m_pTransforms[m_iTransformCount].m_aVectors[1].Set(0.0f, fScaleY);
    m_pTransforms[m_iTransformCount].m_aVectors[2].Set(pParams->m_iWidth * 0.5f, pParams->m_iHeight * 0.5f);
    m_uiColour = 0xFFFFFFFF;
    m_pMaterial = TNULL;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXSetNumTexGens(0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
}

void A2GUIRenderer::EndScene()
{
    GXSetZCompLoc(1);
    GXSetZMode(1, GX_LEQUAL, 1);
}

void A2GUIRenderer::SetMaterial(T2GUIMaterial *a_pMaterial)
{
    A2GUIMaterial *pMaterial = (A2GUIMaterial *)a_pMaterial;
    if (m_pMaterial != pMaterial) {
        if (pMaterial) {
            TTextureResourceHAL *pTexture = (TTextureResourceHAL *)pMaterial->m_pTextures[0];
            switch (pMaterial->m_eBlendMode) {
            case A2GUIMaterial::BLENDMODE_OPAQUE:
                GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_SET);
                break;
            case A2GUIMaterial::BLENDMODE_TRANSLUCENT:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
                break;
            case A2GUIMaterial::BLENDMODE_ADDITIVE:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_SET);
                break;
            case A2GUIMaterial::BLENDMODE_INVERSEADDITIVE:
                GXSetBlendMode(GX_BM_BLEND, GX_BL_INVSRCALPHA, GX_BL_ONE, GX_LO_SET);
                break;
            }
            pTexture->Bind(0, 0);
            GXSetNumTexGens(1);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
            GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
        } else {
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
            GXSetNumTexGens(0);
            GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
            GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
        }
        m_pMaterial = pMaterial;
    }
}

void A2GUIRenderer::PushTransform(const T2GUITransform &a_rcTransform, const TVector2 &a_rcAnchorPos, const TVector2 &a_rcPivotPos)
{
    T2GUITransform oTransform1;
    T2GUITransform oTransform2;
    m_iTransformCount++;
    oTransform1 = m_pTransforms[m_iTransformCount - 1];
    oTransform2 = a_rcTransform;
    TVector2 vPosition;
    oTransform1.Transform(vPosition, a_rcAnchorPos);
    oTransform1.SetTranslation(vPosition.x, vPosition.y);
    oTransform2.Transform(vPosition, a_rcPivotPos);
    oTransform2.SetTranslation(vPosition.x, vPosition.y);
    T2GUITransform::Multiply(m_pTransforms[m_iTransformCount], oTransform1, oTransform2);
    m_bIsTransformDirty = TTRUE;
}

void A2GUIRenderer::PopTransform()
{
    m_iTransformCount--;
    m_bIsTransformDirty = TTRUE;
}

void A2GUIRenderer::SetTransform(const T2GUITransform &a_rcTransform)
{
    m_pTransforms[m_iTransformCount] = a_rcTransform;
    m_bIsTransformDirty = TTRUE;
}

void A2GUIRenderer::RenderRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB, const TVector2 &a_rcUV1, const TVector2 &a_rcUV2)
{
    if (m_bIsTransformDirty)
        UpdateTransform();
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 4);
    GXPosition3f32(a_rcA.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(a_rcUV1.x, a_rcUV1.y);
    GXPosition3f32(a_rcB.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(a_rcUV2.x, a_rcUV1.y);
    GXPosition3f32(a_rcA.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(a_rcUV1.x, a_rcUV2.y);
    GXPosition3f32(a_rcB.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(a_rcUV2.x, a_rcUV2.y);
}

void A2GUIRenderer::RenderTriStrip(TVector2 *a_pPoints, TVector2 *a_pUVs, TINT a_iCount)
{
    if (m_bIsTransformDirty)
        UpdateTransform();
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, (TUINT16)a_iCount);
    for (TINT i = 0; i < a_iCount; i++) {
        GXPosition3f32(a_pPoints[i].x, a_pPoints[i].y, 0.0f);
        GXColor1u32(m_uiColour);
        GXTexCoord2f32(a_pUVs[i].x, a_pUVs[i].y);
    }
}

void A2GUIRenderer::RenderLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2)
{
    if (m_bIsTransformDirty)
        UpdateTransform();
    A2GUIMaterial *pMaterial = m_pMaterial;
    SetMaterial(TNULL);
    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(a_fX1, a_fY1, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_fX2, a_fY2, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    SetMaterial((T2GUIMaterial *)pMaterial);
}

void A2GUIRenderer::RenderLine(const TVector2 &a_rcA, const TVector2 &a_rcB)
{
    if (m_bIsTransformDirty)
        UpdateTransform();
    A2GUIMaterial *pMaterial = m_pMaterial;
    SetMaterial(TNULL);
    GXBegin(GX_LINES, GX_VTXFMT0, 2);
    GXPosition3f32(a_rcA.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcB.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    SetMaterial((T2GUIMaterial *)pMaterial);
}

void A2GUIRenderer::RenderOutlineRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB)
{
    if (m_bIsTransformDirty)
        UpdateTransform();
    A2GUIMaterial *pMaterial = m_pMaterial;
    SetMaterial(TNULL);
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(a_rcA.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcB.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcB.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcA.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcA.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    SetMaterial((T2GUIMaterial *)pMaterial);
}

void A2GUIRenderer::RenderFilledRectangle(const TVector2 &a_rcA, const TVector2 &a_rcB)
{
    if (m_bIsTransformDirty)
        UpdateTransform();
    A2GUIMaterial *pMaterial = m_pMaterial;
    SetMaterial(TNULL);
    GXBegin(GX_TRIANGLESTRIP, GX_VTXFMT0, 5);
    GXPosition3f32(a_rcA.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcB.x, a_rcA.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcA.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(a_rcB.x, a_rcB.y, 0.0f);
    GXColor1u32(m_uiColour);
    GXTexCoord2f32(0.0f, 0.0f);
    SetMaterial((T2GUIMaterial *)pMaterial);
}

void A2GUIRenderer::UpdateTransform()
{
    GXMatrix oGXMatrix;
    TFLOAT f00 = m_pTransforms[m_iTransformCount].m_aVectors[0].x;
    TFLOAT f01 = m_pTransforms[m_iTransformCount].m_aVectors[0].y;
    TFLOAT f10 = m_pTransforms[m_iTransformCount].m_aVectors[1].x;
    TFLOAT f11 = m_pTransforms[m_iTransformCount].m_aVectors[1].y;
    TFLOAT f30 = m_pTransforms[m_iTransformCount].m_aVectors[2].x;
    TFLOAT f31 = m_pTransforms[m_iTransformCount].m_aVectors[2].y;
    TFLOAT afMatrix[4][4];
    afMatrix[0][0] = f00;
    afMatrix[0][1] = f01;
    afMatrix[0][2] = 0.0f;
    afMatrix[0][3] = 0.0f;
    afMatrix[1][0] = f10;
    afMatrix[1][1] = f11;
    afMatrix[1][2] = 0.0f;
    afMatrix[1][3] = 0.0f;
    afMatrix[2][0] = 0.0f;
    afMatrix[2][1] = 0.0f;
    afMatrix[2][2] = 1.0f;
    afMatrix[2][3] = 0.0f;
    afMatrix[3][0] = f30;
    afMatrix[3][1] = f31;
    afMatrix[3][2] = 0.0f;
    afMatrix[3][3] = 1.0f;
    for (TINT i = 0; i < 3; i++) {
        for (TINT j = 0; j < 4; j++)
            oGXMatrix.m_af[i][j] = afMatrix[j][i];
    }
    GXLoadPosMtxImm(&oGXMatrix, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    m_bIsTransformDirty = TFALSE;
}

void A2GUIRenderer::SetScissor(TFLOAT a_fLeft, TFLOAT a_fTop, TFLOAT a_fRight, TFLOAT a_fBottom)
{
    TVector2 vMin;
    TVector2 vMax;
    m_pTransforms[m_iTransformCount].Transform(vMin, TVector2(a_fLeft, a_fTop));
    m_pTransforms[m_iTransformCount].Transform(vMax, TVector2(a_fRight, a_fBottom));
    TINT iLeft = TMath::FloorToInt(vMin.x);
    TINT iRight = TMath::CeilToInt(vMax.x);
    TINT iTop = TMath::CeilToInt(vMax.y);
    TINT iBottom = TMath::FloorToInt(vMin.y);
    GXSetScissor(iLeft, iTop, iRight - iLeft, iBottom - iTop);
}

void A2GUIRenderer::ClearScissor()
{
    GXSetScissor(0, 0, g_oVideoState.m_oMode.fbWidth, g_oVideoState.m_oMode.efbHeight);
}
