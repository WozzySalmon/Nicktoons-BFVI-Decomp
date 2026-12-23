#ifndef TOSHI_TVIEWPORT_H
#define TOSHI_TVIEWPORT_H

#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"

// The GameCube's render context (0x410 bytes; one is at TViewport+0x20). The
// code is in src/game/Unk7F18499C.cpp.
class TUnk7F2B3F60 : public TRenderContext {
public:
    TUnk7F2B3F60(TRenderInterface *a_pRenderer);
    ~TUnk7F2B3F60();

    void Update();
    void Unk7F184A74();
    void Unk7F184BD8();
    void Unk7F184D64();
    void Unk7F184E44();
    void Unk7F184F34();

    TUINT8 m_aUnk3CC[4];  // 0x3CC
    // The projection matrix (transposed from the one the two projection
    // functions build; passed to fn_8003E9DC with 0 or 1).
    TMatrix44 m_oUnk3D0; // 0x3D0
};

class TViewportBase {
public:
    TViewportBase()
    {
        m_pUnk00 = TNULL;
        m_pRenderCtx = TNULL;
        m_aColour[0] = 0;
        m_aColour[1] = 0;
        m_aColour[2] = 0;
        m_aColour[3] = 0;
    }
    void *m_pUnk00;
    TRenderContext *m_pRenderCtx;
    TUINT8 m_aColour[4];
};

// The GameCube TViewport (OpenBarnyard's TViewport: the same members at
// 0x0-0x10 and the same viewport getters, setters and Begin/End). The object
// at AGUIRenderObject+0x34 is one of these; its vtable pointer is at 0x430,
// after the data of this class. The code is in src/game/Unk7F1818E0.cpp.
class TViewport : public TViewportBase {
public:
    typedef TUINT32 ChangeEvent;
    // The codes in this game have MinZ and MaxZ swapped relative to
    // OpenBarnyard's enum.
    enum ChangeEvent_ {
        ChangeEvent_BackgroundColor = 0,
        ChangeEvent_MaxZ = 1,
        ChangeEvent_MinZ = 2,
        ChangeEvent_Height = 3,
        ChangeEvent_Width = 4,
        ChangeEvent_X = 5,
        ChangeEvent_Y = 6,
        ChangeEvent_Unk7F181EC4 = 7,
        ChangeEvent_AllowBackgroundClear = 8,
        ChangeEvent_AllowDepthClear = 9,
    };

    TViewport(TBOOL a_bFlag);
    virtual ~TViewport();

    virtual void BeginSKU() __asm__("fn_7F187498"); // slot 1
    virtual void EndSKU() __asm__("fn_7F187A50");   // slot 2
    virtual void ChangeSKU(ChangeEvent *a_pEvent) __asm__("fn_7F187494"); // slot 3
    virtual void Unk05() __asm__("fn_7F187468");    // slot 4
    virtual void Unk06() __asm__("fn_7F187490");    // slot 5

    TFLOAT GetX();
    TFLOAT GetY();
    TFLOAT GetWidth();
    TFLOAT GetHeight();
    TFLOAT GetMinZ();
    TFLOAT GetMaxZ();

    void Begin();
    void End();

    TBOOL AllowBackgroundClear(TBOOL a_bAllow);
    TBOOL AllowDepthClear(TBOOL a_bAllow);
    TBOOL EnableDefaultBeginRender(TBOOL a_bEnable);

    TFLOAT SetX(TFLOAT a_fValue);
    TFLOAT SetY(TFLOAT a_fValue);
    TFLOAT SetWidth(TFLOAT a_fValue);
    TFLOAT SetHeight(TFLOAT a_fValue);
    TFLOAT SetMinZ(TFLOAT a_fValue);
    TFLOAT SetMaxZ(TFLOAT a_fValue);

    void Unk7F181EC4(void *a_pUnk);

    void SetBackgroundColor(TUINT8 a_cR, TUINT8 a_cG, TUINT8 a_cB, TUINT8 a_cA);
    void GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA);

    TBOOL m_bAllowBackgroundClear; // 0xC
    TBOOL m_aUnk10;             // 0x10
    TBOOL m_aUnk14;             // 0x14
    TBOOL m_aUnk18;             // 0x18
    TBOOL m_bInViewport;        // 0x1C
    TUnk7F2B3F60 m_oRenderContext; // 0x20
};

#endif
