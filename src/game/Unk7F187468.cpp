// Unit 0x7F187468-0x7F187A54: the GameCube part of TViewport (as OpenBarnyard's
// TViewport_DX8.cpp).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "game/GXDraw.h"

// Nintendo's video mode description (GXRenderModeObj), with only the sizes
// BeginSKU reads.
struct GXRenderModeObj {
    TUINT32 viTVmode;     // 0x0
    TUINT16 fbWidth;      // 0x4
    TUINT16 efbHeight;    // 0x6
    TUINT16 xfbHeight;    // 0x8
    TUINT8 m_aUnkA[0x36]; // 0xA
};
extern GXRenderModeObj lbl_800AD504 __asm__("lbl_800AD504");

// Set by the GameCube renderer's BeginScene: the next viewport clears the
// frame through the copy clear colour (game/Unk7F184F78.cpp).
extern TINT lbl_80135750 __asm__("lbl_80135750");
// The depth of the clear quad.
extern TFLOAT lbl_80135754 __asm__("lbl_80135754");

// More of Nintendo's GX and matrix libraries; no names are known.
void fn_8003EDC4(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight, TFLOAT a_fMinZ, TFLOAT a_fMaxZ)
    __asm__("fn_8003EDC4");
void fn_8003EE0C(TINT a_iX, TINT a_iY, TINT a_iWidth, TINT a_iHeight) __asm__("fn_8003EE0C");
void fn_8003C104(GXColor a_oColour, TUINT32 a_uiZ) __asm__("fn_8003C104");
void fn_8001F160(TMatrix44 *a_pMatrix, TFLOAT a_fTop, TFLOAT a_fBottom, TFLOAT a_fLeft, TFLOAT a_fRight, TFLOAT a_fNear,
                 TFLOAT a_fFar) __asm__("fn_8001F160");
void fn_8003EB0C(TFLOAT *a_pProjection) __asm__("fn_8003EB0C");
void fn_8003EA80(const TFLOAT *a_pProjection) __asm__("fn_8003EA80");
void fn_8003E9DC(const TMatrix44 &a_rcMatrix, TINT a_eType) __asm__("fn_8003E9DC");
void fn_8001EFE0(TUnk30 *a_pMatrix) __asm__("fn_8001EFE0");
void fn_8003EBA4(const TUnk30 *a_pMatrix, TINT a_iType) __asm__("fn_8003EBA4");
void fn_8003E6EC(TINT a_i0) __asm__("fn_8003E6EC");
void fn_8003E880(TINT a_i0, TINT a_i1) __asm__("fn_8003E880");

void TViewport::Unk05()
{
    m_oRenderContext.SetCameraMode(1);
}

void TViewport::Unk06()
{
}

void TViewport::ChangeSKU(ChangeEvent *a_pEvent)
{
}

void TViewport::BeginSKU()
{
    if (m_aUnk14 != TTRUE)
        return;

    TFLOAT fScale = (TFLOAT)lbl_800AD504.efbHeight / (TFLOAT)lbl_800AD504.xfbHeight;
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
    fn_8003EDC4(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    fn_8003EE0C(iX, iY, iWidth, iHeight);

    TINT iClear = (m_bAllowBackgroundClear == TTRUE);
    if (m_aUnk10 == TTRUE)
        iClear |= 2;

    fn_8003E6EC(1);
    fn_8003E880(1, 0);

    if (iClear == 0)
        return;

    if (lbl_80135750) {
        TUINT8 r, g, b, a;
        GetBackgroundColor(r, g, b, a);
        GXColor oColour = { r, g, b };
        fn_8003C104(oColour, 0xFFFFFF);
        lbl_80135750 = 0;
        return;
    }

    TUINT8 r, g, b, a;
    GetBackgroundColor(r, g, b, a);
    a = 0;
    GXColor oColour = { r, g, b };
    fn_8003C104(oColour, 0xFFFFFF);

    TMatrix44 oProjection;
    TFLOAT afSavedProjection[8];
    TUnk30 oIdentity;

    fn_8003BAF4(0);
    fn_8003E6C0((TUINT8)m_bAllowBackgroundClear);
    fn_8003E718(1, 7, (TUINT8)m_aUnk10);
    fn_8003E0A0(7, 0x80, 1, 0, 0);
    fn_8003C96C(0, 0, 0, 1, 1, 0, 2);
    fn_8003C96C(2, 0, 1, 1, 0, 0, 2);
    fn_8003EDC4(fX, fY, fWidth, fHeight, 0.0f, 1.0f);
    fn_8001F160(&oProjection, 0.0f, fHeight, 0.0f, fWidth, 0.0f, -16777215.0f);
    fn_8003EB0C(afSavedProjection);
    fn_8003E9DC(oProjection, 1);
    fn_8001EFE0(&oIdentity);
    fn_8003EBA4(&oIdentity, 0);
    fn_8003EB54(&oIdentity, 0);
    fn_8003A594(1, 9, 1, 4, 0);
    fn_8003A594(1, 0xB, 1, 5, 0);
    fn_8003B04C(1);
    fn_8003ADCC(0, 1, 4, 0x3C, 0, 0x7D);
    fn_8003C930(1);
    fn_8003E30C(1);
    fn_8003DCDC(0, 4);
    fn_8003E170(0, 0, 0, 4);
    fn_8003E66C(1, 4, 5, 0xF);
    fn_8003A55C();
    fn_80039CD4(9, 1);
    fn_80039CD4(0xB, 1);
    fn_8003B8D4(0x80, 1, 4);

    TUINT32 uiColour = (r << 24) | (g << 16) | (b << 8);
    GXPosition3f32(0.0f, 0.0f, lbl_80135754);
    GXColor1u32(uiColour);
    GXPosition3f32(fWidth, 0.0f, lbl_80135754);
    GXColor1u32(uiColour);
    GXPosition3f32(fWidth, fHeight, lbl_80135754);
    GXColor1u32(uiColour);
    GXPosition3f32(0.0f, fHeight, lbl_80135754);
    GXColor1u32(uiColour);

    fn_8003EA80(afSavedProjection);
    fn_8003E718(1, 3, 1);
    fn_8003E6C0(1);
    fn_8003EDC4(fX, fY, fWidth, fHeight, GetMinZ(), GetMaxZ());
    m_pRenderCtx->Update();
}

void TViewport::EndSKU()
{
}
