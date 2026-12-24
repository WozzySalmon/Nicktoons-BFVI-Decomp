// An entry of a menu with a bar and its value as a number.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/AFontManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F06E174.h"

TUnk7F06EA74::TUnk7F06EA74(const TWCHAR *a_wszLabel, const TUnk7F071360Style *a_pBarStyle, const TUnk7F06EA74Style *a_pNumberStyle, const TUnk7F06E174Style *a_pStyle)
    : TUnk7F06E174(a_wszLabel, a_pStyle), m_pBarStyle(a_pBarStyle), m_pNumberStyle(a_pNumberStyle)
{
    Init();
}

TUnk7F06EA74::~TUnk7F06EA74()
{
    m_oBar.RemoveSelf();
    m_oNumber.RemoveSelf();
}

void TUnk7F06EA74::Init()
{
    UpdateNumber();
    m_oNumber.SetAnchors(5, 5);
    m_oNumber.SetAlign(2);
    m_oBar.SetStyle(m_pBarStyle);
    m_oBar.SetAnchors(3, 5);
    m_oBar.SetActive(TFALSE);
    m_oBar.RemoveSelf();
    m_oNumber.RemoveSelf();
    UpdateSize();
    m_oContent.AddChildTail(&m_oNumber);
    m_oNumber.AddChildTail(&m_oBar);
}

void TUnk7F06EA74::UpdateSize()
{
    TFLOAT fCornerWidth, fCornerHeight;
    GetCornerSize(fCornerWidth, fCornerHeight);
    TFLOAT fLabelWidth, fLabelHeight;
    m_oLabel.GetDimensions(fLabelWidth, fLabelHeight);
    TFLOAT fNumberWidth, fNumberHeight;
    m_oNumber.GetDimensions(fNumberWidth, fNumberHeight);
    TFLOAT fBarWidth, fBarHeight;
    m_oBar.GetDimensions(fBarWidth, fBarHeight);
    TFLOAT fWidth = m_pStyle->m_fWidth;
    TFLOAT fHeight = TMath::Max(fLabelHeight, fNumberHeight, fBarHeight);
    m_oContent.SetDimensions(fWidth, fHeight);
    fWidth = fWidth + fCornerWidth + m_pStyle->m_fMarginX;
    fHeight = fHeight + fCornerHeight + m_pStyle->m_fMarginY;
    SetDimensions(fWidth, fHeight);
}

void TUnk7F06EA74::SetEnabled(TBOOL a_bEnabled)
{
    if (a_bEnabled)
        m_oNumber.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    else
        m_oNumber.SetColour(PackColour(m_pStyle->m_afDisabledColour[0], m_pStyle->m_afDisabledColour[1], m_pStyle->m_afDisabledColour[2], 1.0f));
    m_oBar.SetActive(a_bEnabled);
    TUnk7F06E174::SetEnabled(a_bEnabled);
}

void TUnk7F06EA74::Select()
{
    m_oNumber.SetColour(PackColour(m_pStyle->m_afSelectedColour[0], m_pStyle->m_afSelectedColour[1], m_pStyle->m_afSelectedColour[2], 1.0f));
    m_oBar.SetActive(TTRUE);
    TUnk7F06E174::Select();
}

void TUnk7F06EA74::Deselect()
{
    if (m_bEnabled == TTRUE)
        m_oNumber.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    m_oBar.SetActive(TFALSE);
    TUnk7F06E174::Deselect();
}

void TUnk7F06EA74::Tick(TFLOAT a_fDeltaTime)
{
    UpdateNumber();
    TUnk7F06E174::Tick(a_fDeltaTime);
}

void TUnk7F06EA74::UpdateNumber()
{
    TCHAR szNumber[16];
    TStringManager::String8IntToString(TMath::Round(m_oBar.GetValue() * 10.0f), szNumber, 10);
    TStringManager::StringCharToUnicode(m_awNumber, szNumber, -1);
    m_oNumber.SetFont(AFontManager::GetFont(m_pNumberStyle->m_iFont), m_pNumberStyle->m_fWidth);
    m_oNumber.ShowText(m_awNumber, TTRUE);
    m_oNumber.SetWidth(m_pNumberStyle->m_fWidth);
}

void TUnk7F06EA74::UpdateScale(TFLOAT a_fDeltaTime)
{
    TUnk7F06E174::UpdateScale(a_fDeltaTime);
    SetElementScale(&m_oNumber, 1.0f, m_oScale.GetValue());
    // The bar is in the number's element: it keeps its size.
    SetElementScale(&m_oBar, 1.0f, 1.0f / m_oScale.GetValue());
}
