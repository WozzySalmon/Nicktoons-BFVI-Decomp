// A button with a text.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/AInputMap.h"
#include "game/GUICommon.h"
#include "game/SoundFunctions.h"
#include "game/AFontManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIButton.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"

// The controller that pressed a button last.
void *g_pLastButtonController = TNULL;

AGUIButton::AGUIButton()
    : AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame),
      m_pTextStyle(&AGUIManager::ms_pSingleton->m_pData->m_oButtonText), m_pfnCallback(TNULL), m_pUserData(TNULL),
      m_pFont(AFontManager::GetFont(m_pTextStyle->m_iFont)), m_uiButtonFlags(0), m_iState(STATE_Wait), m_bNotPressed(TTRUE)
{
    Init();
}

AGUIButton::AGUIButton(const AGUIFrameStyle *a_pFrameStyle, const AGUIButtonStyle *a_pTextStyle)
    : AGUIFrame(TFALSE, TFALSE, a_pFrameStyle), m_pTextStyle(a_pTextStyle), m_pfnCallback(TNULL), m_pUserData(TNULL),
      m_pFont(AFontManager::GetFont(m_pTextStyle->m_iFont)), m_uiButtonFlags(0), m_iState(STATE_Wait), m_bNotPressed(TTRUE)
{
    Init();
}

AGUIButton::~AGUIButton()
{
    m_oText.RemoveSelf();
    m_oContent.RemoveSelf();
    m_oUnderline.RemoveSelf();
    m_oUnderlineArea.RemoveSelf();
}

void AGUIButton::Init()
{
    m_oContent.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_oUnderlineArea.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oText.SetFont(m_pFont, 0.0f);
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oContent.AddChildTail(&m_oText);
    AddChildTail(&m_oContent);
    ShowFrame(TFALSE);
    InitAnimation();
    AddChildTail(&m_oUnderlineArea);
    m_oUnderline.SetElement(&m_oUnderlineArea);
}

void AGUIButton::SetTextStyle(const AGUIButtonStyle *a_pStyle)
{
    m_pTextStyle = a_pStyle;
    m_pFont = AFontManager::GetFont(a_pStyle->m_iFont);
    m_oText.SetFont(m_pFont);
    SetText(m_wszText);
}

void AGUIButton::SetStyle(const AGUIFrameStyle *a_pStyle)
{
    AGUIFrame::SetStyle(a_pStyle);
    SetText(m_wszText);
}

void AGUIButton::SetText(const TWCHAR *a_wszText)
{
    TFLOAT fScreenWidth, fScreenHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fScreenWidth, fScreenHeight);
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

    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TMath::FloorToInt(m_pFont->GetTextHeightWrapped(a_wszText, fLineWidth, 1.0f) / m_pFont->GetLineHeight());
    m_pFont->GetLinesMargin();
    m_oUnderline.m_oTransform.SetTranslation(0.0f, pData->m_fUnderlineOffset * fTextHeight * 0.5f);
}

void AGUIButton::SetEnabled(TBOOL a_bEnabled)
{
    SetHighlighted(a_bEnabled, TTRUE);
    m_bEnabled = a_bEnabled;
}

void AGUIButton::SetHighlighted(TBOOL a_bHighlighted, TBOOL a_bForce)
{
    SetButtonFlag(BUTTONFLAG_Highlighted, a_bHighlighted);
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

void AGUIButton::Select()
{
    SetHighlighted(TTRUE, TFALSE);
    m_oText.SetColour(PackColour(m_pTextStyle->m_afSelectedColour[0], m_pTextStyle->m_afSelectedColour[1], m_pTextStyle->m_afSelectedColour[2], 1.0f));
    m_uiButtonFlags |= BUTTONFLAG_Selected;
}

void AGUIButton::Deselect()
{
    SetHighlighted(TFALSE, TTRUE);
    m_oText.SetColour(PackColour(m_pTextStyle->m_afHighlightedColour[0], m_pTextStyle->m_afHighlightedColour[1], m_pTextStyle->m_afHighlightedColour[2], 1.0f));
    m_uiButtonFlags &= ~BUTTONFLAG_Selected;
}

void AGUIButton::Tick(TFLOAT a_fDeltaTime)
{
    m_uiButtonFlags &= ~BUTTONFLAG_Down;
    if (IsFlagged(BUTTONFLAG_Highlighted) == TTRUE && !IsFlagged(BUTTONFLAG_Locked)) {
        AInputManager2 *pInput = AInputManager2::ms_pSingleton;
        switch (m_iState) {
        case STATE_Wait:
            if (!pInput->Unk7F00A9E4() && !pInput->GetButtonDown(AInputMap::ACTION_Confirm))
                m_iState = STATE_Ready;
            break;
        case STATE_Ready:
            if (pInput->GetButtonDown(AInputMap::ACTION_Confirm) == TTRUE) {
                g_pLastButtonController = pInput->m_pLastController;
                m_iState = STATE_Pressed;
                if (m_pfnCallback)
                    m_pfnCallback(this, m_pUserData);
                m_oText.SetColour(PackColour(m_pTextStyle->m_afPressedColour[0], m_pTextStyle->m_afPressedColour[1], m_pTextStyle->m_afPressedColour[2], 1.0f));
                m_bNotPressed = TFALSE;
                PlaySound(3, -1);
            }
            break;
        case STATE_Pressed:
            if (!pInput->Unk7F00A9E4() && !pInput->GetButtonDown(AInputMap::ACTION_Confirm)) {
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
    T2GUIElement::Tick(a_fDeltaTime);
}

void AGUIButton::ResetColour()
{
    m_oText.SetColour(PackColour(m_pTextStyle->m_afHighlightedColour[0], m_pTextStyle->m_afHighlightedColour[1], m_pTextStyle->m_afHighlightedColour[2], 1.0f));
    m_bNotPressed = TTRUE;
    if (IsFlagged(BUTTONFLAG_Selected) == TTRUE)
        m_oText.SetColour(PackColour(m_pTextStyle->m_afSelectedColour[0], m_pTextStyle->m_afSelectedColour[1], m_pTextStyle->m_afSelectedColour[2], 1.0f));
}

void AGUIButton::Release()
{
    m_iState = STATE_Wait;
    ResetColour();
}

void AGUIButton::InitAnimation()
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

void AGUIButton::UpdateScale(TFLOAT a_fDeltaTime)
{
    m_oScale.Update(a_fDeltaTime);
    SetElementScale(&m_oContent, 1.0f, m_oScale.GetValue());
}

void AGUIButton::SetLocked(TBOOL a_bLocked)
{
    SetButtonFlag(BUTTONFLAG_Locked, a_bLocked);
}

TBOOL AGUIButton::IsPressed()
{
    return m_iState == STATE_Pressed;
}
