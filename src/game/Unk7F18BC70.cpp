// Unit 0x7F18BC70-0x7F18C78C: the GUI elements (include/game/TUnk7F18BD34.h),
// TUnk7F18BD34 in Nicktoons Unite!.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TVector2.h"
#include "game/TUnk80135760.h"
#include "game/TUnk7F18BD34.h"

// Set by the static initialiser and not used by any code. Perhaps a white
// colour constant.
struct TUnk801363A8 {
    TUnk801363A8(TUINT32 a_uiValue) : m_uiValue(a_uiValue) {}

    TUINT32 m_uiValue;
};
const TUnk801363A8 lbl_801363A8(0xFFFFFFFF) __asm__("lbl_801363A8");

TUnk7F18BD34Node::TUnk7F18BD34Node()
{
    m_pNext = this;
    m_pPrev = this;
}

TUnk7F18BD34Node::~TUnk7F18BD34Node()
{
    Unlink();
}

void TUnk7F18BD34Node::LinkBefore(TUnk7F18BD34Node &a_rNode)
{
    m_pNext = a_rNode.m_pNext;
    m_pPrev = &a_rNode;
    m_pNext->m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void TUnk7F18BD34Node::LinkAfter(TUnk7F18BD34Node &a_rNode)
{
    m_pNext = &a_rNode;
    m_pPrev = a_rNode.m_pPrev;
    a_rNode.m_pPrev = this;
    m_pPrev->m_pNext = this;
}

void TUnk7F18BD34Node::Unlink()
{
    m_pNext->m_pPrev = m_pPrev;
    m_pPrev->m_pNext = m_pNext;
    m_pNext = this;
    m_pPrev = this;
}

TUnk7F18BD34::TUnk7F18BD34() : m_pParent(TNULL)
{
    m_iAnchor = 4;
    m_iPivot = 4;
    m_fWidth = 0.0f;
    m_fHeight = 0.0f;
    m_uiColour = 0xFFFFFFFF;
    m_uiFlags = FLAG_VISIBLE | FLAG_FOCUSED;
    m_fnOnRender = TNULL;
    m_iUnk50 = -1;
}

TUnk7F18BD34::~TUnk7F18BD34()
{
}

void TUnk7F18BD34::AddChildHead(TUnk7F18BD34 *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkAfter(m_oChildren);
}

void TUnk7F18BD34::AddChildTail(TUnk7F18BD34 *a_pChild)
{
    a_pChild->Unlink();
    a_pChild->m_pParent = this;
    a_pChild->LinkBefore(m_oChildren);
}

TUnk7F18BD34 *TUnk7F18BD34::GetFirstChild()
{
    if (m_oChildren.m_pPrev == &m_oChildren)
        return TNULL;
    return (TUnk7F18BD34 *)m_oChildren.m_pPrev;
}

TUnk7F18BD34 *TUnk7F18BD34::GetNextChild(TUnk7F18BD34 *a_pChild)
{
    if (a_pChild->m_pPrev == &m_oChildren)
        return TNULL;
    return (TUnk7F18BD34 *)a_pChild->m_pPrev;
}

void TUnk7F18BD34::Tick(TFLOAT a_fDeltaTime)
{
    TUnk7F18BD34 *pChild = GetFirstChild();
    while (pChild) {
        TUnk7F18BD34 *pNext = GetNextChild(pChild);
        pChild->Tick(a_fDeltaTime);
        pChild = pNext;
    }
}

void TUnk7F18BD34::PreRender()
{
    TVector2 vecAnchorPos(0.0f, 0.0f);
    TVector2 vecPivotPos(0.0f, 0.0f);
    TFLOAT fWidth, fHeight;
    if (m_pParent) {
        m_pParent->GetDimensions(fWidth, fHeight);
        switch (m_iAnchor) {
        case 0:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 1:
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 2:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y -= fHeight * 0.5f;
            break;
        case 3:
            vecAnchorPos.x -= fWidth * 0.5f;
            break;
        case 4:
            break;
        case 5:
            vecAnchorPos.x += fWidth * 0.5f;
            break;
        case 6:
            vecAnchorPos.x -= fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case 7:
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        case 8:
            vecAnchorPos.x += fWidth * 0.5f;
            vecAnchorPos.y += fHeight * 0.5f;
            break;
        }
    }
    GetDimensions(fWidth, fHeight);
    switch (m_iPivot) {
    case 0:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 1:
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 2:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y += fHeight * 0.5f;
        break;
    case 3:
        vecPivotPos.x += fWidth * 0.5f;
        break;
    case 4:
        break;
    case 5:
        vecPivotPos.x -= fWidth * 0.5f;
        break;
    case 6:
        vecPivotPos.x += fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case 7:
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    case 8:
        vecPivotPos.x -= fWidth * 0.5f;
        vecPivotPos.y -= fHeight * 0.5f;
        break;
    }
    lbl_80135760->Unk7F18BAC4()->PushTransform(m_oTransform, vecAnchorPos, vecPivotPos);
}

inline TBOOL TUnk7F18BD34::IsVisible() const
{
    return (m_uiFlags & FLAG_VISIBLE) && (m_iUnk50 & lbl_80135764);
}

void TUnk7F18BD34::Render()
{
    TUnk7F18BD34 *pChild = GetFirstChild();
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

void TUnk7F18BD34::PostRender()
{
    lbl_80135760->Unk7F18BAC4()->PopTransform();
}

void TUnk7F18BD34::SetTransform(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fAngle)
{
    m_oTransform.SetIdentity();
    m_oTransform.Rotate(a_fAngle);
    m_oTransform.SetTranslation(a_fX, a_fY);
}

void TUnk7F18BD34::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    a_rfWidth = m_fWidth;
    a_rfHeight = m_fHeight;
}

void TUnk7F18BD34::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_fWidth = a_fWidth;
    m_fHeight = a_fHeight;
}

void TUnk7F18BD34::GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * -0.5f;
    a_rfY = fHeight * -0.5f;
}

void TUnk7F18BD34::GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    a_rfX = fWidth * 0.5f;
    a_rfY = fHeight * 0.5f;
}

TBOOL TUnk7F18BD34::IsPointInside(const TFLOAT *a_pfPoint)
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
static TSTRIPPED TFLOAT TUnk7F18BD34_StrippedA(T2GUITransform &a_rTransform, TFLOAT a_fValue)
{
    TFLOAT fResult = 0.0f;
    if (a_fValue != fResult)
        fResult = a_fValue * 0.5f;
    a_rTransform.SetIdentity();
    return fResult;
}

static TSTRIPPED TFLOAT TUnk7F18BD34_StrippedB()
{
    return 0.5f;
}

void TUnk7F18BD34::SetFocus(TBOOL a_bFocused)
{
    if (a_bFocused == TTRUE)
        m_uiFlags |= FLAG_FOCUSED;
    else
        m_uiFlags &= ~FLAG_FOCUSED;
}

void TUnk7F18BD34::SetAlpha(TFLOAT a_fAlpha)
{
    m_uiColour &= 0xFFFFFF00;
    m_uiColour |= (TUINT32)(a_fAlpha * 255.0f);
}

void Unk7F18C6E4(TINT a_iMask)
{
    lbl_80135764 = a_iMask;
}
