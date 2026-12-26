// Unit 0x7F187468-0x7F187A54: the GameCube part of TViewport (as OpenBarnyard's
// TViewport_DX8.cpp).
#include <new>
#include "dolphin/gxenum.h"
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "game/GXDraw.h"
#include "toshi/TGFX_GC.h"

// Set by the GameCube renderer's BeginScene: the next viewport clears the
// frame through the copy clear colour (toshi/TRenderGCInterface.cpp).
TINT g_iClearWithCopy = 1;
// The depth of the clear quad.
TFLOAT g_fClearDepth = 16777214.0f;

// More of Nintendo's GX and matrix libraries; no names are known.
void GXSetViewport(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fMinZ, TFLOAT a_fMaxZ)
    __asm__("GXSetViewport");
void GXSetScissor(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight) __asm__("GXSetScissor");
void GXSetCopyClear(GXColor a_oColour, TUINT32 a_uiZ) __asm__("GXSetCopyClear");
void C_MTXOrtho(TMatrix44 *a_pMatrix, TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear,
                 TFLOAT a_fFar) __asm__("C_MTXOrtho");
void GXGetProjectionv(TFLOAT *a_pProjection) __asm__("GXGetProjectionv");
void GXSetProjectionv(const TFLOAT *a_pProjection) __asm__("GXSetProjectionv");
void GXSetProjection(const TMatrix44 &a_rcMatrix, TINT a_eType) __asm__("GXSetProjection");
void PSMTXIdentity(GXMatrix *a_pMatrix) __asm__("PSMTXIdentity");
void GXSetAlphaUpdate(TINT a_iEnable) __asm__("GXSetAlphaUpdate");
void GXSetDstAlpha(TINT a_iEnable, TINT a_iAlpha) __asm__("GXSetDstAlpha");

void TViewport::InitialiseSKU()
{
    m_oRenderContext.SetCameraMode(1);
}

void TViewport::DeinitialiseSKU()
{
}

void TViewport::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void TViewport::BeginSKU()
{
    if (m_bDefaultBeginRender != TTRUE)
        return;

    const GXRenderModeObj &rcMode = g_oVideoState.m_oMode;
    TFLOAT fScale = (TFLOAT)rcMode.efbHeight / (TFLOAT)rcMode.xfbHeight;
    TINT iX = (TINT)GetX();
    TINT iY = (TINT)GetY();
    TINT iWidth = (TINT)GetWidth();
    TINT iHeight = (TINT)(GetHeight() * fScale);

    if (iX < 0) {
        iWidth += iX;
        iX = 0;
    }
    if (iY < 0) {
        iHeight += iY;
        iY = 0;
    }
    if (iWidth < 0)
        iWidth = 0;
    if (iHeight < 0)
        iHeight = 0;
    if (iX + iWidth > 0x6AB) {
        if (iX > 0x6AB)
            iX = 0;
        iWidth = 0x6AC - iX;
    }
    if (iY + iHeight > 0x6AB) {
        if (iY > 0x6AB)
            iY = 0;
        iHeight = 0x6AC - iY;
    }

    TFLOAT fX = (TFLOAT)iX;
    TFLOAT fY = (TFLOAT)iY;
    TFLOAT fWidth = (TFLOAT)iWidth;
    TFLOAT fHeight = (TFLOAT)iHeight;
    GXSetViewport(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    GXSetScissor(iX, iY, iWidth, iHeight);

    TINT iClear = (m_bAllowBackgroundClear == TTRUE);
    if (m_bAllowDepthClear == TTRUE)
        iClear |= 2;

    GXSetAlphaUpdate(1);
    GXSetDstAlpha(1, 0);

    if (iClear == 0)
        return;

    if (g_iClearWithCopy) {
        TUINT8 r, g, b, a;
        GetBackgroundColor(r, g, b, a);
        GXColor oColour = { r, g, b };
        GXSetCopyClear(oColour, GX_MAX_Z24);
        g_iClearWithCopy = 0;
        return;
    }

    TUINT8 r, g, b, a;
    GetBackgroundColor(r, g, b, a);
    a = 0;
    GXColor oColour = { r, g, b };
    GXSetCopyClear(oColour, GX_MAX_Z24);

    TMatrix44 oProjection;
    TFLOAT afSavedProjection[8];
    GXMatrix oIdentity;

    GXSetCullMode(GX_CULL_NONE);
    GXSetColorUpdate((TUINT8)m_bAllowBackgroundClear);
    GXSetZMode(1, GX_ALWAYS, (TUINT8)m_bAllowDepthClear);
    GXSetAlphaCompare(GX_ALWAYS, 0x80, GX_AOP_OR, GX_NEVER, 0);
    GXSetChanCtrl(GX_COLOR0, 0, GX_SRC_REG, GX_SRC_VTX, 1, GX_DF_NONE, GX_AF_NONE);
    GXSetChanCtrl(GX_ALPHA0, 0, GX_SRC_VTX, GX_SRC_VTX, 0, GX_DF_NONE, GX_AF_NONE);
    GXSetViewport(fX, fY, fWidth, fHeight, 0.0f, 1.0f);
    C_MTXOrtho(&oProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    GXGetProjectionv(afSavedProjection);
    GXSetProjection(oProjection, GX_ORTHOGRAPHIC);
    PSMTXIdentity(&oIdentity);
    GXLoadNrmMtxImm(&oIdentity, GX_PNMTX0);
    GXLoadPosMtxImm(&oIdentity, GX_PNMTX0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT1, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_SET);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
    GXBegin(GX_QUADS, GX_VTXFMT1, 4);

    TUINT32 uiColour = (r << 24) | (g << 16) | (b << 8);
    GXPosition3f32(0.0f, 0.0f, g_fClearDepth);
    GXColor1u32(uiColour);
    GXPosition3f32(fWidth, 0.0f, g_fClearDepth);
    GXColor1u32(uiColour);
    GXPosition3f32(fWidth, fHeight, g_fClearDepth);
    GXColor1u32(uiColour);
    GXPosition3f32(0.0f, fHeight, g_fClearDepth);
    GXColor1u32(uiColour);

    GXSetProjectionv(afSavedProjection);
    GXSetZMode(1, GX_LEQUAL, 1);
    GXSetColorUpdate(1);
    GXSetViewport(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    m_pRenderCtx->Update();
}

void TViewport::EndSKU()
{
}
