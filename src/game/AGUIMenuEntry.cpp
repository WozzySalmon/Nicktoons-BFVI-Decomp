// An entry of a menu with a label.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIMenuEntry.h"
#include "game/AGUIManager.h"

AGUIMenuEntry::AGUIMenuEntry(const TWCHAR *a_wszLabel, const AGUIMenuEntryStyle *a_pStyle)
    : AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame), m_pStyle(a_pStyle)
{
    Init(a_wszLabel);
    ShowFrame(TFALSE);
    InitAnimation();
}

AGUIMenuEntry::~AGUIMenuEntry()
{
    m_oLabel.RemoveSelf();
    m_oLabelArea.RemoveSelf();
    m_oUnderline.RemoveSelf();
    m_oUnderlineArea.RemoveSelf();
    m_oContent.RemoveSelf();
}

void AGUIMenuEntry::Tick(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    UpdateScale(a_fDeltaTime);
    T2GUIElement::Tick(a_fDeltaTime);
}

void AGUIMenuEntry::Init(const TWCHAR *a_wszLabel)
{
    T2GUIFont *pFont = AFontManager::GetFont(m_pStyle->m_iFont);
    m_oLabel.SetFont(pFont, m_pStyle->m_fLabelWidth);
    m_oLabel.ShowText(a_wszLabel, TFALSE);
    m_oLabel.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    m_oLabel.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_oLabel.SetAlign(T2GUIFont::ALIGN_Left);
    m_oLabelArea.AddChildTail(&m_oLabel);
    TFLOAT fWidth, fHeight;
    m_oLabel.GetDimensions(fWidth, fHeight);
    m_oLabelArea.SetDimensions(m_pStyle->m_fLabelWidth, fHeight);
    m_oLabelArea.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_oContent.AddChildTail(&m_oLabelArea);
    AddChildTail(&m_oContent);

    m_oUnderlineArea.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    TFLOAT fTextWidth, fTextHeight;
    m_oLabel.GetDimensions(fTextWidth, fTextHeight);
    m_oUnderlineArea.SetDimensions(TMath::Min(fTextWidth, GetLongestLineWidth(a_wszLabel, pFont, fTextWidth, 1.0f)), fTextHeight);
    m_oUnderline.SetElement(&m_oUnderlineArea);
    m_oContent.AddChildTail(&m_oUnderlineArea);
    TFLOAT fAreaWidth, fAreaHeight;
    m_oUnderlineArea.GetDimensions(fAreaWidth, fAreaHeight);

    // Below the last line.
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TINT iNumLines = TMath::FloorToInt(pFont->GetTextHeightWrapped(a_wszLabel, fTextWidth, 1.0f) / pFont->GetLineHeight());
    TFLOAT fMargin = pFont->GetLinesMargin();
    m_oUnderline.m_oTransform.SetTranslation(0.0f, pData->m_fUnderlineOffset * ((iNumLines - 1) * fMargin + fAreaHeight) * 0.5f);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);
}

void AGUIMenuEntry::UpdateSize()
{
    TFLOAT fCornerWidth, fCornerHeight;
    GetCornerSize(fCornerWidth, fCornerHeight);
    TFLOAT fLabelWidth, fLabelHeight;
    m_oLabel.GetDimensions(fLabelWidth, fLabelHeight);
    TFLOAT fValueWidth, fValueHeight;
    GetValueElement()->GetDimensions(fValueWidth, fValueHeight);
    TFLOAT fWidth = m_pStyle->m_fWidth;
    TFLOAT fHeight = TMath::Max(fLabelHeight, fValueHeight);
    m_oContent.SetDimensions(fWidth, fHeight);
    fWidth = fWidth + fCornerWidth + m_pStyle->m_fMarginX;
    fHeight = fHeight + fCornerHeight + m_pStyle->m_fMarginY;
    SetDimensions(fWidth, fHeight);
}

void AGUIMenuEntry::SetEnabled(TBOOL a_bEnabled)
{
    if (a_bEnabled)
        m_oLabel.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    else
        m_oLabel.SetColour(PackColour(m_pStyle->m_afDisabledColour[0], m_pStyle->m_afDisabledColour[1], m_pStyle->m_afDisabledColour[2], 1.0f));
    m_bEnabled = a_bEnabled;
}

void AGUIMenuEntry::Select()
{
    m_oLabel.SetColour(PackColour(m_pStyle->m_afSelectedColour[0], m_pStyle->m_afSelectedColour[1], m_pStyle->m_afSelectedColour[2], 1.0f));
    m_oScale.SetPlaying(TTRUE, TFALSE);
}

void AGUIMenuEntry::Deselect()
{
    if (m_bEnabled == TTRUE) {
        m_oLabel.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
        m_oScale.SetPlaying(TFALSE, TTRUE);
        UpdateScale(0.0f);
        m_oUnderline.RemoveSelf();
    }
}

void AGUIMenuEntry::SetStyle(const AGUIFrameStyle *a_pStyle)
{
    AGUIFrame::SetStyle(a_pStyle);
    UpdateSize();
}

void AGUIMenuEntry::InitAnimation()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    AAnimatedValueSettings oSettings;
    oSettings.m_iHasStopValue = 0;
    oSettings.m_iMode = 2;
    oSettings.m_fMax = pData->m_fSelectAnimation;
    oSettings.m_fPeriod = pData->m_fSelectPeriod;
    oSettings.m_fMin = pData->m_fSelectMin;
    oSettings.m_fStartValue = 1.0f;
    m_oScale.SetSettings(oSettings);
}

void AGUIMenuEntry::UpdateScale(TFLOAT a_fDeltaTime)
{
    m_oScale.Update(a_fDeltaTime);
    SetElementScale(&m_oLabel, 1.0f, m_oScale.GetValue());
}

TBOOL AGUIMenuEntry::IsPressed()
{
    return m_oScale.IsFinished() ? TFALSE : m_oInput.IsJustDown(1);
}
