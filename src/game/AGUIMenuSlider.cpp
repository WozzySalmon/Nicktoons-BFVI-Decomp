// An entry of a menu with a bar and its value as a number.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIMenuEntry.h"

AGUIMenuSlider::AGUIMenuSlider(const TWCHAR *a_wszLabel, const AGUISliderStyle *a_pBarStyle, const AGUIMenuSliderStyle *a_pNumberStyle, const AGUIMenuEntryStyle *a_pStyle)
    : AGUIMenuEntry(a_wszLabel, a_pStyle), m_pBarStyle(a_pBarStyle), m_pNumberStyle(a_pNumberStyle)
{
    Init();
}

AGUIMenuSlider::~AGUIMenuSlider()
{
    m_oBar.RemoveSelf();
    m_oNumber.RemoveSelf();
}

void AGUIMenuSlider::Init()
{
    UpdateNumber();
    m_oNumber.SetAnchors(T2GUIATTACHMENT_MIDDLERIGHT, T2GUIATTACHMENT_MIDDLERIGHT);
    m_oNumber.SetAlign(T2GUIFont::ALIGN_Right);
    m_oBar.SetStyle(m_pBarStyle);
    m_oBar.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLERIGHT);
    m_oBar.SetActive(TFALSE);
    m_oBar.RemoveSelf();
    m_oNumber.RemoveSelf();
    UpdateSize();
    m_oContent.AddChildTail(&m_oNumber);
    m_oNumber.AddChildTail(&m_oBar);
}

void AGUIMenuSlider::UpdateSize()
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

void AGUIMenuSlider::SetEnabled(TBOOL a_bEnabled)
{
    if (a_bEnabled)
        m_oNumber.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    else
        m_oNumber.SetColour(PackColour(m_pStyle->m_afDisabledColour[0], m_pStyle->m_afDisabledColour[1], m_pStyle->m_afDisabledColour[2], 1.0f));
    m_oBar.SetActive(a_bEnabled);
    AGUIMenuEntry::SetEnabled(a_bEnabled);
}

void AGUIMenuSlider::Select()
{
    m_oNumber.SetColour(PackColour(m_pStyle->m_afSelectedColour[0], m_pStyle->m_afSelectedColour[1], m_pStyle->m_afSelectedColour[2], 1.0f));
    m_oBar.SetActive(TTRUE);
    AGUIMenuEntry::Select();
}

void AGUIMenuSlider::Deselect()
{
    if (m_bEnabled == TTRUE)
        m_oNumber.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    m_oBar.SetActive(TFALSE);
    AGUIMenuEntry::Deselect();
}

void AGUIMenuSlider::Tick(TFLOAT a_fDeltaTime)
{
    UpdateNumber();
    AGUIMenuEntry::Tick(a_fDeltaTime);
}

void AGUIMenuSlider::UpdateNumber()
{
    TCHAR szNumber[16];
    TStringManager::String8IntToString(TMath::Round(m_oBar.GetValue() * 10.0f), szNumber, 10);
    TStringManager::StringCharToUnicode(m_awNumber, szNumber, -1);
    m_oNumber.SetFont(AFontManager::GetFont(m_pNumberStyle->m_iFont), m_pNumberStyle->m_fWidth);
    m_oNumber.ShowText(m_awNumber, TTRUE);
    m_oNumber.SetWidth(m_pNumberStyle->m_fWidth);
}

void AGUIMenuSlider::UpdateScale(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateScale(a_fDeltaTime);
    SetElementScale(&m_oNumber, 1.0f, m_oScale.GetValue());
    // The bar is in the number's element: it keeps its size.
    SetElementScale(&m_oBar, 1.0f, 1.0f / m_oScale.GetValue());
}
