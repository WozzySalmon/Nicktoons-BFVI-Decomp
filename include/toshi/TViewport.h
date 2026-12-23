#ifndef TOSHI_TVIEWPORT_H
#define TOSHI_TVIEWPORT_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRenderContext.h"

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
