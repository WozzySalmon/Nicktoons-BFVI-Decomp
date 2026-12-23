#ifndef TOSHI_TVIEWPORT_H
#define TOSHI_TVIEWPORT_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"

// The render context's viewport parameters (the part TViewport reads).
// The full TRenderContext is 0x3D0 bytes; only the parameters at 0x14 are
// needed here.
class TPlane;

class TRenderContext {
public:
    struct VIEWPORTPARAMS {
        TFLOAT fX;      // 0x0
        TFLOAT fY;      // 0x4
        TFLOAT fWidth;  // 0x8
        TFLOAT fHeight; // 0xC
        TFLOAT fMinZ;   // 0x10
        TFLOAT fMaxZ;   // 0x14
    };

    void SetCameraMode(TINT a_eMode) __asm__("SetCameraMode__14TRenderContexti");
    const TMatrix44 &GetViewWorldMatrix() __asm__("fn_7F17E064");
    void SetViewportParameters(const VIEWPORTPARAMS &a_rParams) __asm__("fn_7F17E0B4");
    const TPlane *GetUnkPlanes() __asm__("fn_7F17E254");

    TUINT8 m_aUnk00[0x14];
    VIEWPORTPARAMS m_oParams; // 0x14
    TUINT8 m_aUnk2C[0x24];
    TMatrix44 m_oModelView;   // 0x50
};

class TViewport {
public:
    typedef TUINT32 ChangeEvent;
    enum ChangeEvent_ {
        ChangeEvent_BackgroundColor = 0,
        ChangeEvent_MaxZ = 1,
        ChangeEvent_MinZ = 2,
        ChangeEvent_Height = 3,
        ChangeEvent_Width = 4,
        ChangeEvent_X = 5,
        ChangeEvent_Y = 6,
    };

    TViewport(TBOOL a_bFlag);
    virtual ~TViewport();

    virtual void Unk01();
    virtual void BeginSKU();
    virtual void EndSKU();
    virtual void ChangeSKU(ChangeEvent *a_pEvent);
    virtual void Unk05();
    virtual void Unk06();

    TFLOAT GetX();
    TFLOAT GetY();
    TFLOAT GetWidth();
    TFLOAT GetHeight();
    TFLOAT GetMinZ();
    TFLOAT GetMaxZ();

    void GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA);
    TBOOL EnableDefaultBeginRender(TBOOL a_bEnable);

    void *m_pUnk00;                 // 0x0
    TRenderContext *m_pRenderCtx;   // 0x4
    TUINT8 m_aColour[4];            // 0x8
    TBOOL m_bAllowBackgroundClear;  // 0xC
    TBOOL m_aUnk10;                 // 0x10
    TBOOL m_aUnk14;                 // 0x14
    TBOOL m_aUnk18;                 // 0x18
    TBOOL m_bInViewport;            // 0x1C
    TUINT8 m_aUnk20[0x410];         // 0x20: the render context
};

#endif
