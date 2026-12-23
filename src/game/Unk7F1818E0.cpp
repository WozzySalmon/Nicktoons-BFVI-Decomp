// Registers class TIndexFactoryResource.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TPlane.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TIndexPoolResource.h"
#include "toshi/TModel.h"
#include "toshi/TRenderInterface.h"

class TIndexFactoryFormat;
class TIndexFactoryResourceInterface;
class TMatrix44;
class TModel;

class TUnk7F2B3F60 : public TRenderContext {
public:
    TUnk7F2B3F60(TRenderInterface *a_pRenderer) __asm__("__12TUnk7F2B3F60P16TRenderInterface");
    virtual ~TUnk7F2B3F60();
    virtual void Update();

    TUINT8 m_aUnk[0x44];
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

class TViewport : public TViewportBase {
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
        ChangeEvent_Unk00 = 7,
        ChangeEvent_AllowBackgroundClear = 8,
        ChangeEvent_AllowDepthClear = 9,
    };

    TViewport(TBOOL a_bFlag);
    virtual ~TViewport();

    virtual void BeginSKU() __asm__("fn_7F187498");
    virtual void EndSKU() __asm__("fn_7F187A50");
    virtual void ChangeSKU(ChangeEvent *a_pEvent) __asm__("fn_7F187494");
    virtual void Unk05() __asm__("fn_7F187468");
    virtual void Unk06() __asm__("fn_7F187490");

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

    void SetBackgroundColor(TUINT8 a_cR, TUINT8 a_cG, TUINT8 a_cB, TUINT8 a_cA);
    void GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA);

    TBOOL m_bAllowBackgroundClear;
    TBOOL m_aUnk10;
    TBOOL m_aUnk14;
    TBOOL m_aUnk18;
    TBOOL m_bInViewport;
    TUnk7F2B3F60 m_oRenderContext;
};

class TIndexFactoryResourceInterface : public TObject {
public:
    virtual ~TIndexFactoryResourceInterface();
    virtual TBOOL Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags) __asm__("fn_7F17C5AC");
    TIndexPoolResourceInterface *CreatePool(TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags) __asm__("fn_7F17C5E0");
    static TClass ms_oClass;
};

class TIndexFactoryResource : public TIndexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    virtual ~TIndexFactoryResource();
    virtual TBOOL Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags);

    TIndexFactoryResource() __asm__("fn_7F183094");

    TRenderInterface *GetRenderer() const __asm__("GetRenderer__C9TResource");
    TIndexPoolResourceInterface *CreatePoolResource(TUINT16 a_uiMaxStaticIndices, TUINT16 a_uiFlags);

    TUINT8 m_aUnk[0x38];
};

TClass *TIndexFactoryResource::GetClass() const { return &ms_oClass; }
TObject *TIndexFactoryResource::CreateTObject() { return (TObject *)new TIndexFactoryResource(); }
TObject *TIndexFactoryResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TIndexFactoryResource(); }
void TIndexFactoryResource::InitialiseClass() {}
void TIndexFactoryResource::DeinitialiseClass() {}
TClass TIndexFactoryResource::ms_oClass("TIndexFactoryResource", &TIndexFactoryResourceInterface::ms_oClass, TIndexFactoryResource::CreateTObject, TIndexFactoryResource::CreateTObjectInPlace,
                       TIndexFactoryResource::InitialiseClass, TIndexFactoryResource::DeinitialiseClass, 0x10000,
                       sizeof(TIndexFactoryResource), 4);

TIndexFactoryResource::~TIndexFactoryResource() {}

TBOOL TIndexFactoryResource::Create(TIndexFactoryFormat *a_pIndexFormat, TUINT16 a_uiMaxStaticIndices, TUINT32 a_uiFlags)
{
    return TIndexFactoryResourceInterface::Create(a_pIndexFormat, a_uiMaxStaticIndices, a_uiFlags);
}

TIndexPoolResourceInterface *TIndexFactoryResource::CreatePoolResource(TUINT16 a_uiMaxStaticIndices,
                                                                        TUINT16 a_uiFlags)
{
    TIndexPoolResourceInterface *pPool =
        static_cast<TIndexPoolResourceInterface *>(GetRenderer()->CreateResource(&TIndexPoolResource::ms_oClass, TNULL, (TResource *)this));
    pPool->Create(this, a_uiMaxStaticIndices, a_uiFlags);
    CreatePool(a_uiMaxStaticIndices, a_uiFlags);
    return pPool;
}

TViewport::TViewport(TBOOL a_bFlag)
    : m_bAllowBackgroundClear(TTRUE), m_aUnk10(TTRUE), m_aUnk14(TTRUE), m_aUnk18(TTRUE), m_bInViewport(TFALSE),
      m_oRenderContext(TRenderInterface::GetSingleton())
{
    m_pRenderCtx = TRenderInterface::GetSingleton()->CreateRenderContext();
    SetWidth(-1.0f);
    SetHeight(-1.0f);
    TViewport::Unk05();
    if (a_bFlag == 1)
        TRenderInterface::GetSingleton()->ConnectDefaultViewportHandlers(this);
}

TViewport::~TViewport()
{
    TViewport::Unk06();
    if (m_pRenderCtx != TNULL) {
        delete m_pRenderCtx;
        m_pRenderCtx = TNULL;
    }
}

TFLOAT TViewport::SetX(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fX;
    if (fOld == a_fValue)
        return a_fValue;
    oParams.fX = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_X };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetY(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fY;
    if (fOld == a_fValue)
        return a_fValue;
    oParams.fY = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_Y };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetWidth(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fWidth;
    if (fOld == a_fValue)
        return a_fValue;
    oParams.fWidth = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_Width };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetHeight(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fHeight;
    if (fOld == a_fValue)
        return a_fValue;
    oParams.fHeight = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_Height };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetMinZ(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fMinZ;
    if (fOld == a_fValue)
        return a_fValue;
    oParams.fMinZ = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_MinZ };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetMaxZ(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fMaxZ;
    if (fOld == a_fValue)
        return a_fValue;
    oParams.fMaxZ = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_MaxZ };
    ChangeSKU(aEvent);
    return fOld;
}

void TViewport::SetBackgroundColor(TUINT8 a_cR, TUINT8 a_cG, TUINT8 a_cB, TUINT8 a_cA)
{
    if (m_aColour[0] != a_cR || m_aColour[1] != a_cG || m_aColour[2] != a_cB || m_aColour[3] != a_cA) {
        m_aColour[0] = a_cR;
        m_aColour[1] = a_cG;
        m_aColour[2] = a_cB;
        m_aColour[3] = a_cA;
        ChangeEvent aEvent[1] = { ChangeEvent_BackgroundColor };
        ChangeSKU(aEvent);
    }
}

TFLOAT TViewport::GetX() { return m_pRenderCtx->m_oParams.fX; }
TFLOAT TViewport::GetY() { return m_pRenderCtx->m_oParams.fY; }
TFLOAT TViewport::GetWidth() { return m_pRenderCtx->m_oParams.fWidth; }
TFLOAT TViewport::GetHeight() { return m_pRenderCtx->m_oParams.fHeight; }
TFLOAT TViewport::GetMinZ() { return m_pRenderCtx->m_oParams.fMinZ; }
TFLOAT TViewport::GetMaxZ() { return m_pRenderCtx->m_oParams.fMaxZ; }

void TViewport::GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA)
{
    a_cR = m_aColour[0];
    a_cG = m_aColour[1];
    a_cB = m_aColour[2];
    a_cA = m_aColour[3];
}

TBOOL TViewport::AllowBackgroundClear(TBOOL a_bAllow)
{
    TBOOL bOld = m_bAllowBackgroundClear;
    m_bAllowBackgroundClear = a_bAllow;
    ChangeEvent aEvent[1] = { ChangeEvent_AllowBackgroundClear };
    ChangeSKU(aEvent);
    return bOld;
}

TBOOL TViewport::AllowDepthClear(TBOOL a_bAllow)
{
    TBOOL bOld = m_aUnk10;
    m_aUnk10 = a_bAllow;
    ChangeEvent aEvent[1] = { ChangeEvent_AllowDepthClear };
    ChangeSKU(aEvent);
    return bOld;
}

TBOOL TViewport::EnableDefaultBeginRender(TBOOL a_bEnable)
{
    TBOOL bOld = m_aUnk14;
    m_aUnk14 = a_bEnable;
    return bOld;
}

void TViewport::Begin()
{
    m_bInViewport = TTRUE;
    BeginSKU();
}

void TViewport::End()
{
    EndSKU();
    m_bInViewport = TFALSE;
}

struct TUnk7F1820B0Plane {
    TPlane m_oPlane;
    TINT m_iUnk10;
    TUINT8 m_aUnk14[0xC];
    TUnk7F1820B0Plane() : m_iUnk10(0) {}
};

class TUnk7F1820B0 {
public:
    TUnk7F1820B0();

    TUINT8 m_aUnk00[0x10];
    TUnk7F1820B0Plane m_aPlanes[6];
    TUnk7F1820B0Plane *m_apPlanes[6];
    TINT m_iCount;
};

TUnk7F1820B0::TUnk7F1820B0() : m_iCount(0) {}
