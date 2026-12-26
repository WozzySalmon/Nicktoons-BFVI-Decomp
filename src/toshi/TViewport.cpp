// Unit 0x7F1818E0-0x7F1820B0: TViewport, as in Nicktoons Unite!.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "toshi/TMemory.h"

TViewport::TViewport(TBOOL a_bFlag)
    : m_bAllowBackgroundClear(TTRUE), m_bAllowDepthClear(TTRUE), m_bDefaultBeginRender(TTRUE), m_bUnused18(TTRUE), m_bInViewport(TFALSE),
      m_oRenderContext(TRenderInterface::GetSingleton())
{
    m_pRenderCtx = TRenderInterface::GetSingleton()->CreateRenderContext();
    SetWidth(-1.0f);
    SetHeight(-1.0f);
    TViewport::InitialiseSKU();
    if (a_bFlag == 1)
        TRenderInterface::GetSingleton()->ConnectDefaultViewportHandlers(this);
}

TViewport::~TViewport()
{
    TViewport::DeinitialiseSKU();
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

void TViewport::SetMemBlock(void *a_pMemBlock)
{
    m_pMemBlock = a_pMemBlock;
    ChangeEvent aEvent[1] = { ChangeEvent_MemBlock };
    ChangeSKU(aEvent);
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
    TBOOL bOld = m_bAllowDepthClear;
    m_bAllowDepthClear = a_bAllow;
    ChangeEvent aEvent[1] = { ChangeEvent_AllowDepthClear };
    ChangeSKU(aEvent);
    return bOld;
}

TBOOL TViewport::EnableDefaultBeginRender(TBOOL a_bEnable)
{
    TBOOL bOld = m_bDefaultBeginRender;
    m_bDefaultBeginRender = a_bEnable;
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
