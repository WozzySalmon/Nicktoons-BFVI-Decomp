// A button with a text.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/SoundFunctions.h"
#include "game/TUnk7F0664BC.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F0683D0.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F0683D0_Stripped() { return 0.0f; }

// The controller that pressed a button last.
void *lbl_80135238 = TNULL;

TUnk7F0683D0::TUnk7F0683D0()
    : TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374),
      m_pTextStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C), m_pfnCallback(TNULL), m_pUserData(TNULL),
      m_pFont(Unk7F066560(m_pTextStyle->m_iFont)), m_uiFlags210(0), m_iState(STATE_Wait), m_bNotPressed(TTRUE)
{
    Init();
}

TUnk7F0683D0::TUnk7F0683D0(const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F0683D0Style *a_pTextStyle)
    : TUnk7F07347C(TFALSE, TFALSE, a_pFrameStyle), m_pTextStyle(a_pTextStyle), m_pfnCallback(TNULL), m_pUserData(TNULL),
      m_pFont(Unk7F066560(m_pTextStyle->m_iFont)), m_uiFlags210(0), m_iState(STATE_Wait), m_bNotPressed(TTRUE)
{
    Init();
}

TUnk7F0683D0::~TUnk7F0683D0()
{
    m_oText.RemoveSelf();
    m_oContent.RemoveSelf();
    m_oUnderline.RemoveSelf();
    m_oUnderlineArea.RemoveSelf();
}

void TUnk7F0683D0::Init()
{
    m_oContent.SetAnchors(4, 4);
    m_oUnderlineArea.SetAnchors(7, 7);
    m_oText.SetFont(m_pFont, 0.0f);
    m_oText.SetAnchors(7, 7);
    m_oContent.AddChildTail(&m_oText);
    AddChildTail(&m_oContent);
    ShowFrame(TFALSE);
    InitAnimation();
    AddChildTail(&m_oUnderlineArea);
    m_oUnderline.SetElement(&m_oUnderlineArea);
}

void TUnk7F0683D0::SetTextStyle(const TUnk7F0683D0Style *a_pStyle)
{
    m_pTextStyle = a_pStyle;
    m_pFont = Unk7F066560(a_pStyle->m_iFont);
    m_oText.SetFont(m_pFont);
    SetText(m_wszText);
}

void TUnk7F0683D0::SetStyle(const TUnk7F07347CStyle *a_pStyle)
{
    TUnk7F07347C::SetStyle(a_pStyle);
    SetText(m_wszText);
}

void TUnk7F0683D0::SetText(const TWCHAR *a_wszText)
{
    TFLOAT fScreenWidth, fScreenHeight;
    TUnk80135224::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    TFLOAT fMaxWidth = GetLongestLineWidth(a_wszText, m_pFont, fScreenWidth * 0.85f, 1.0f);
    m_wszText = a_wszText;
    m_oText.SetText(a_wszText);
    SetEnabled(m_bEnabled);
    m_oText.SetWidth(fMaxWidth);

    TFLOAT fCornerWidth, fCornerHeight;
    GetCornerSize(fCornerWidth, fCornerHeight);
    TFLOAT fWidth, fHeight;
    m_oText.GetDimensions(fWidth, fHeight);
    TFLOAT fTextWidth, fTextHeight;
    m_oText.GetDimensions(fTextWidth, fTextHeight);
    TFLOAT fLineWidth = fWidth;
    TFLOAT fMargin = m_pFont->GetLinesMargin();
    m_oContent.SetDimensions(fLineWidth, fHeight + fMargin);
    m_oUnderlineArea.SetDimensions(fTextWidth, fTextHeight);
    fWidth += fCornerWidth + m_pTextStyle->m_fMarginX;
    fHeight += fCornerHeight + m_pTextStyle->m_fMarginY;
    SetDimensions(fWidth, fHeight);

    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TMath::FloorToInt(m_pFont->GetTextHeightWrapped(a_wszText, fLineWidth, 1.0f) / m_pFont->GetLineHeight());
    m_pFont->GetLinesMargin();
    m_oUnderline.m_oTransform.SetTranslation(0.0f, pData->m_fUnk608 * fTextHeight * 0.5f);
}

void TUnk7F0683D0::SetEnabled(TBOOL a_bEnabled)
{
    SetHighlighted(a_bEnabled, TTRUE);
    m_bEnabled = a_bEnabled;
}

void TUnk7F0683D0::SetHighlighted(TBOOL a_bHighlighted, TBOOL a_bForce)
{
    SetFlag210(FLAG210_Highlighted, a_bHighlighted);
    if (a_bHighlighted) {
        if (m_bNotPressed == TTRUE || a_bForce == TTRUE)
            m_oText.SetColour(PackColour(m_pTextStyle->m_afHighlightedColour[0], m_pTextStyle->m_afHighlightedColour[1], m_pTextStyle->m_afHighlightedColour[2], 1.0f));
        m_oScale.SetPlaying(TTRUE, TFALSE);
    } else {
        if (m_bNotPressed == TTRUE || a_bForce == TTRUE)
            m_oText.SetColour(PackColour(m_pTextStyle->m_afColour[0], m_pTextStyle->m_afColour[1], m_pTextStyle->m_afColour[2], 1.0f));
        m_oScale.SetPlaying(TFALSE, TTRUE);
        UpdateScale(0.0f);
        m_oUnderline.RemoveSelf();
    }
}

void TUnk7F0683D0::Select()
{
    SetHighlighted(TTRUE, TFALSE);
    m_oText.SetColour(PackColour(m_pTextStyle->m_afSelectedColour[0], m_pTextStyle->m_afSelectedColour[1], m_pTextStyle->m_afSelectedColour[2], 1.0f));
    m_uiFlags210 |= FLAG210_Selected;
}

void TUnk7F0683D0::Deselect()
{
    SetHighlighted(TFALSE, TTRUE);
    m_oText.SetColour(PackColour(m_pTextStyle->m_afHighlightedColour[0], m_pTextStyle->m_afHighlightedColour[1], m_pTextStyle->m_afHighlightedColour[2], 1.0f));
    m_uiFlags210 &= ~FLAG210_Selected;
}

void TUnk7F0683D0::Tick(TFLOAT a_fDeltaTime)
{
    m_uiFlags210 &= ~FLAG210_Down;
    if (IsFlagged(FLAG210_Highlighted) == TTRUE && !IsFlagged(FLAG210_Locked)) {
        TUnk80135098 *pInput = TUnk80135098::ms_pSingleton;
        switch (m_iState) {
        case STATE_Wait:
            if (!pInput->Unk7F00A9E4() && !pInput->Unk7F00A960(1))
                m_iState = STATE_Ready;
            break;
        case STATE_Ready:
            if (pInput->Unk7F00A960(1) == TTRUE) {
                lbl_80135238 = pInput->m_pLastController;
                m_iState = STATE_Pressed;
                if (m_pfnCallback)
                    m_pfnCallback(this, m_pUserData);
                m_oText.SetColour(PackColour(m_pTextStyle->m_afPressedColour[0], m_pTextStyle->m_afPressedColour[1], m_pTextStyle->m_afPressedColour[2], 1.0f));
                m_bNotPressed = TFALSE;
                fn_7F015A34(3, -1);
            }
            break;
        case STATE_Pressed:
            if (!pInput->Unk7F00A9E4() && !pInput->Unk7F00A960(1)) {
                m_iState = STATE_Ready;
                ResetColour();
            }
            break;
        }
        UpdateScale(a_fDeltaTime);
    } else {
        m_bNotPressed = TTRUE;
        m_iState = STATE_Ready;
    }
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F0683D0::ResetColour()
{
    m_oText.SetColour(PackColour(m_pTextStyle->m_afHighlightedColour[0], m_pTextStyle->m_afHighlightedColour[1], m_pTextStyle->m_afHighlightedColour[2], 1.0f));
    m_bNotPressed = TTRUE;
    if (IsFlagged(FLAG210_Selected) == TTRUE)
        m_oText.SetColour(PackColour(m_pTextStyle->m_afSelectedColour[0], m_pTextStyle->m_afSelectedColour[1], m_pTextStyle->m_afSelectedColour[2], 1.0f));
}

void TUnk7F0683D0::Release()
{
    m_iState = STATE_Wait;
    ResetColour();
}

void TUnk7F0683D0::InitAnimation()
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

void TUnk7F0683D0::UpdateScale(TFLOAT a_fDeltaTime)
{
    m_oScale.Update(a_fDeltaTime);
    SetElementScale(&m_oContent, 1.0f, m_oScale.GetValue());
}

void TUnk7F0683D0::SetLocked(TBOOL a_bLocked)
{
    SetFlag210(FLAG210_Locked, a_bLocked);
}

TBOOL TUnk7F0683D0::IsPressed()
{
    return m_iState == STATE_Pressed;
}
