// Unit 0x7F187468-0x7F187A54: the GameCube part of TViewport (as OpenBarnyard's
// TViewport_DX8.cpp).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "game/GXDraw.h"
#include "game/TVideoState.h"

// Set by the GameCube renderer's BeginScene: the next viewport clears the
// frame through the copy clear colour (game/TRenderGCInterface.cpp).
extern TINT g_iClearWithCopy;
// The depth of the clear quad.
extern TFLOAT g_fClearDepth;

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

    const TVideoState::Mode &rcMode = g_oVideoState.m_oMode;
    TFLOAT fScale = (TFLOAT)rcMode.m_uiHeight / (TFLOAT)rcMode.m_uiXfbHeight;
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
        GXSetCopyClear(oColour, 0xFFFFFF);
        g_iClearWithCopy = 0;
        return;
    }

    TUINT8 r, g, b, a;
    GetBackgroundColor(r, g, b, a);
    a = 0;
    GXColor oColour = { r, g, b };
    GXSetCopyClear(oColour, 0xFFFFFF);

    TMatrix44 oProjection;
    TFLOAT afSavedProjection[8];
    GXMatrix oIdentity;

    GXSetCullMode(0);
    GXSetColorUpdate((TUINT8)m_bAllowBackgroundClear);
    GXSetZMode(1, 7, (TUINT8)m_bAllowDepthClear);
    GXSetAlphaCompare(7, 0x80, 1, 0, 0);
    GXSetChanCtrl(0, 0, 0, 1, 1, 0, 2);
    GXSetChanCtrl(2, 0, 1, 1, 0, 0, 2);
    GXSetViewport(fX, fY, fWidth, fHeight, 0.0f, 1.0f);
    C_MTXOrtho(&oProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    GXGetProjectionv(afSavedProjection);
    GXSetProjection(oProjection, 1);
    PSMTXIdentity(&oIdentity);
    GXLoadNrmMtxImm(&oIdentity, 0);
    GXLoadPosMtxImm(&oIdentity, 0);
    GXSetVtxAttrFmt(1, 9, 1, 4, 0);
    GXSetVtxAttrFmt(1, 0xB, 1, 5, 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 0x3C, 0, 0x7D);
    GXSetNumChans(1);
    GXSetNumTevStages(1);
    GXSetTevOp(0, 4);
    GXSetTevOrder(0, 0, 0, 4);
    GXSetBlendMode(1, 4, 5, 0xF);
    GXClearVtxDesc();
    GXSetVtxDesc(9, 1);
    GXSetVtxDesc(0xB, 1);
    GXBegin(0x80, 1, 4);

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
    GXSetZMode(1, 3, 1);
    GXSetColorUpdate(1);
    GXSetViewport(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    m_pRenderCtx->Update();
}

void TViewport::EndSKU()
{
}
