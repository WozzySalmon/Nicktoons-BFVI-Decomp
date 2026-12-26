// Unit 0x7F18BC70-0x7F18C78C: the GUI elements (include/toshi/T2GUIElement.h),
// T2GUIElement in Nicktoons Unite!.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"
#include "toshi/T2GUI.h"
#include "toshi/T2GUIElement.h"

TINT g_iRenderMask = -1;

// Set by the static initialiser and not used by any code. Perhaps a white
// colour constant.
struct TUnusedColour {
    TUnusedColour(TUINT32 a_uiValue) : m_uiValue(a_uiValue) {}

    TUINT32 m_uiValue;
};
const TUnusedColour g_oUnusedColour(0xFFFFFFFF);

T2GUIElementNode::T2GUIElementNode()
{
    m_pNext = this;
    m_pPrev = this;
}

T2GUIElementNode::~T2GUIElementNode()
{
    Unlink();
}

void T2GUIElementNode::LinkBefore(T2GUIElementNode &a_rNode)
{
    m_pNext = a_rNode.m_pNext;
    m_pPrev = &a_rNode;
    m_pNext->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GUIElementNode::LinkAfter(T2GUIElementNode &a_rNode)
{
    m_pNext = &a_rNode;
    m_pPrev = a_rNode.m_pPrev;
    a_rNode.m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void T2GUIElementNode::Unlink()
{
    m_pNext->m_pPrev = m_pPrev;
    m_pPrev->m_pNext = m_pNext;
    m_pNext = this;
    m_pPrev = this;
}

T2GUIElement::T2GUIElement() : m_pParent(TNULL)
{
    m_iAnchor = T2GUIATTACHMENT_MIDDLECENTER;
    m_iPivot = T2GUIATTACHMENT_MIDDLECENTER;
    m_fWidth = 0.0f;
    m_fHeight = 0.0f;
    m_uiColour = 0xFFFFFFFF;
    m_uiFlags = FLAG_VISIBLE | FLAG_FOCUSED;
    m_fnOnRender = TNULL;
    m_iGroups = -1;
}

T2GUIElement::~T2GUIElement()
{
}

void T2GUIElement::AddChildHead(T2GUIElement *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkAfter(m_oChildren);
}

void T2GUIElement::AddChildTail(T2GUIElement *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkBefore(m_oChildren);
}

T2GUIElement *T2GUIElement::GetFirstChild()
{
    if (m_oChildren.m_pPrev == &m_oChildren)
        return TNULL;
    return (T2GUIElement *)m_oChildren.m_pPrev;
}

T2GUIElement *T2GUIElement::GetNextChild(T2GUIElement *a_pChild)
{
    if (a_pChild->m_pPrev == &m_oChildren)
        return TNULL;
    return (T2GUIElement *)a_pChild->m_pPrev;
}

void T2GUIElement::Tick(TFLOAT a_fDeltaTime)
{
    T2GUIElement *pChild = GetFirstChild();
    while (pChild) {
        T2GUIElement *pNext = GetNextChild(pChild);
        pChild->Tick(a_fDeltaTime);
        pChild = pNext;
    }
}

void T2GUIElement::PreRender()
{
    TVector2 vecAnchorPos(0.0f, 0.0f);
    TVector2 vecPivotPos(0.0f, 0.0f);
    TFLOAT fWidth, fHeight;
    if (m_pParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        switch (m_iAnchor) {
        case T2GUIATTACHMENT_TOPLEFT:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case T2GUIATTACHMENT_TOPCENTER:
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case T2GUIATTACHMENT_TOPRIGHT:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case T2GUIATTACHMENT_MIDDLELEFT:
            vecAnchorPos.x -= fWidth * 0.5f;
            break;
        case T2GUIATTACHMENT_MIDDLECENTER:
            break;
        case T2GUIATTACHMENT_MIDDLERIGHT:
            vecAnchorPos.x += fWidth * 0.5f;
            break;
        case T2GUIATTACHMENT_BOTTOMLEFT:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case T2GUIATTACHMENT_BOTTOMCENTER:
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case T2GUIATTACHMENT_BOTTOMRIGHT:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        }
    }
    GetDimensions(fWidth, fHeight);
    switch (m_iPivot) {
    case T2GUIATTACHMENT_TOPLEFT:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case T2GUIATTACHMENT_TOPCENTER:
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case T2GUIATTACHMENT_TOPRIGHT:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case T2GUIATTACHMENT_MIDDLELEFT:
        vecPivotPos.x += fWidth * 0.5f;
        break;
    case T2GUIATTACHMENT_MIDDLECENTER:
        break;
    case T2GUIATTACHMENT_MIDDLERIGHT:
        vecPivotPos.x -= fWidth * 0.5f;
        break;
    case T2GUIATTACHMENT_BOTTOMLEFT:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case T2GUIATTACHMENT_BOTTOMCENTER:
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case T2GUIATTACHMENT_BOTTOMRIGHT:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    }
    g_pGUI->GetRenderer()->PushTransform(m_oTransform, vecAnchorPos, vecPivotPos);
}

void T2GUIElement::Render()
{
    T2GUIElement *pChild = GetFirstChild();
    while (pChild) {
        if (pChild->IsVisible()) {
            pChild->PreRender();
            pChild->Render();
            pChild->PostRender();
        }
        pChild = GetNextChild(pChild);
    }
    if (m_fnOnRender)
        m_fnOnRender();
}

void T2GUIElement::PostRender()
{
    g_pGUI->GetRenderer()->PopTransform();
}

void T2GUIElement::SetTransform(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fAngle)
{
    m_oTransform.SetIdentity();
    m_oTransform.Rotate(a_fAngle);
    m_oTransform.SetTranslation(a_fX, a_fY);
}

void T2GUIElement::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfWidth = m_fWidth;
    a_rfHeight = m_fHeight;
}

void T2GUIElement::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fWidth = a_fWidth;
    m_fHeight = a_fHeight;
}

void T2GUIElement::GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * -0.5f;
    a_rfY = fHeight * -0.5f;
}

void T2GUIElement::GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * 0.5f;
    a_rfY = fHeight * 0.5f;
}

TBOOL T2GUIElement::IsPointInside(const TFLOAT *a_pfPoint)
{
    TFLOAT fMinX, fMinY;
    TFLOAT fMaxX, fMaxY;
    GetMins(fMinX, fMinY);
    GetMaxs(fMaxX, fMaxY);
    if (a_pfPoint[0] < fMinX)
        return TFALSE;
    if (a_pfPoint[0] > fMaxX)
        return TFALSE;
    if (a_pfPoint[1] < fMinY)
        return TFALSE;
    return a_pfPoint[1] <= fMaxY;
}

// Stand-ins for functions the linker left out (their constants are in
// .rodata); Nicktoons Unite! still has the first, the transform from the
// element's coordinates to the screen's.
static TSTRIPPED TFLOAT T2GUIElement_StrippedA(T2GUITransform &a_rTransform, TFLOAT a_fValue)
{
    TFLOAT fResult = 0.0f;
    if (a_fValue != fResult)
        fResult = a_fValue * 0.5f;
    a_rTransform.SetIdentity();
    return fResult;
}

static TSTRIPPED TFLOAT T2GUIElement_StrippedB()
{
    return 0.5f;
}

void T2GUIElement::SetFocus(TBOOL a_bFocused)
{
    if (a_bFocused == TTRUE)
        m_uiFlags |= FLAG_FOCUSED;
    else
        m_uiFlags &= ~FLAG_FOCUSED;
}

void T2GUIElement::SetAlpha(TFLOAT a_fAlpha)
{
    m_uiColour &= 0xFFFFFF00;
    m_uiColour |= (TUINT32)(a_fAlpha * 255.0f);
}

void SetRenderMask(TINT a_iMask)
{
    g_iRenderMask = a_iMask;
}
