// An entry of a menu with a label.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/TUnk7F0664BC.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F06E174.h"
#include "game/TUnk80135224.h"

TUnk7F06E174::TUnk7F06E174(const TWCHAR *a_wszLabel, const TUnk7F06E174Style *a_pStyle)
    : TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374), m_pStyle(a_pStyle)
{
    Init(a_wszLabel);
    ShowFrame(TFALSE);
    InitAnimation();
}

TUnk7F06E174::~TUnk7F06E174()
{
    m_oLabel.RemoveSelf();
    m_oLabelArea.RemoveSelf();
    m_oUnderline.RemoveSelf();
    m_oUnderlineArea.RemoveSelf();
    m_oContent.RemoveSelf();
}

void TUnk7F06E174::Tick(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    UpdateScale(a_fDeltaTime);
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F06E174::Init(const TWCHAR *a_wszLabel)
{
    T2GUIFont *pFont = Unk7F066560(m_pStyle->m_iFont);
    m_oLabel.SetFont(pFont, m_pStyle->m_fLabelWidth);
    m_oLabel.ShowText(a_wszLabel, TFALSE);
    m_oLabel.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    m_oLabel.SetAnchors(3, 3);
    m_oLabel.SetAlign(0);
    m_oLabelArea.AddChildTail(&m_oLabel);
    TFLOAT fWidth, fHeight;
    m_oLabel.GetDimensions(fWidth, fHeight);
    m_oLabelArea.SetDimensions(m_pStyle->m_fLabelWidth, fHeight);
    m_oLabelArea.SetAnchors(3, 3);
    m_oContent.AddChildTail(&m_oLabelArea);
    AddChildTail(&m_oContent);

    m_oUnderlineArea.SetAnchors(3, 3);
    TFLOAT fTextWidth, fTextHeight;
    m_oLabel.GetDimensions(fTextWidth, fTextHeight);
    m_oUnderlineArea.SetDimensions(TMath::Min(fTextWidth, GetLongestLineWidth(a_wszLabel, pFont, fTextWidth, 1.0f)), fTextHeight);
    m_oUnderline.SetElement(&m_oUnderlineArea);
    m_oContent.AddChildTail(&m_oUnderlineArea);
    TFLOAT fAreaWidth, fAreaHeight;
    m_oUnderlineArea.GetDimensions(fAreaWidth, fAreaHeight);

    // Below the last line.
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TINT iNumLines = TMath::FloorToInt(pFont->GetTextHeightWrapped(a_wszLabel, fTextWidth, 1.0f) / pFont->GetLineHeight());
    TFLOAT fMargin = pFont->GetLinesMargin();
    m_oUnderline.m_oTransform.SetTranslation(0.0f, pData->m_fUnk608 * ((iNumLines - 1) * fMargin + fAreaHeight) * 0.5f);
    m_oInput.Unk7F00976C(1, TFALSE, -1.0f);
}

void TUnk7F06E174::UpdateSize()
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

void TUnk7F06E174::SetEnabled(TBOOL a_bEnabled)
{
    if (a_bEnabled)
        m_oLabel.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
    else
        m_oLabel.SetColour(PackColour(m_pStyle->m_afDisabledColour[0], m_pStyle->m_afDisabledColour[1], m_pStyle->m_afDisabledColour[2], 1.0f));
    m_bEnabled = a_bEnabled;
}

void TUnk7F06E174::Select()
{
    m_oLabel.SetColour(PackColour(m_pStyle->m_afSelectedColour[0], m_pStyle->m_afSelectedColour[1], m_pStyle->m_afSelectedColour[2], 1.0f));
    m_oScale.SetPlaying(TTRUE, TFALSE);
}

void TUnk7F06E174::Deselect()
{
    if (m_bEnabled == TTRUE) {
        m_oLabel.SetColour(PackColour(m_pStyle->m_afHighlightedColour[0], m_pStyle->m_afHighlightedColour[1], m_pStyle->m_afHighlightedColour[2], 1.0f));
        m_oScale.SetPlaying(TFALSE, TTRUE);
        UpdateScale(0.0f);
        m_oUnderline.RemoveSelf();
    }
}

void TUnk7F06E174::SetStyle(const TUnk7F07347CStyle *a_pStyle)
{
    TUnk7F07347C::SetStyle(a_pStyle);
    UpdateSize();
}

void TUnk7F06E174::InitAnimation()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TUnk7F0676F4 oSettings;
    oSettings.m_iUnk0C = 0;
    oSettings.m_iUnk18 = 2;
    oSettings.m_fUnk00 = pData->m_fUnk5E8;
    oSettings.m_fUnk14 = pData->m_fUnk5F0;
    oSettings.m_fUnk04 = pData->m_fUnk5EC;
    oSettings.m_fUnk10 = 1.0f;
    m_oScale.SetSettings(oSettings);
}

void TUnk7F06E174::UpdateScale(TFLOAT a_fDeltaTime)
{
    m_oScale.Update(a_fDeltaTime);
    SetElementScale(&m_oLabel, 1.0f, m_oScale.GetValue());
}

TBOOL TUnk7F06E174::IsPressed()
{
    return m_oScale.IsFinished() ? TFALSE : m_oInput.Unk7F0097D0(1);
}
