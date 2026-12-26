// A save slot in a menu.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUISaveSlot.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AGUIManager.h"


AGUISaveSlot::AGUISaveSlot(TINT a_iNumber, ASaveSlot *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bNewGame)
    : AGUIFrame(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame)
{
    Create(a_iNumber, a_pSlot, a_wszEmpty, a_bNewGame);
    ShowFrame(TFALSE);
    InitAnimation();
}

AGUISaveSlot::~AGUISaveSlot()
{
    m_aTexts[TEXT_Level].m_oText.RemoveSelf();
    m_aTexts[TEXT_Percent].m_oText.RemoveSelf();
    m_aTexts[TEXT_Count].m_oText.RemoveSelf();
    m_oTextArea.RemoveSelf();
    m_oCursor.RemoveSelf();
    m_aTexts[TEXT_Number].m_oText.RemoveSelf();
    m_oNumberArea.RemoveSelf();
    m_oPicture.RemoveSelf();
}

void AGUISaveSlot::Tick(TFLOAT a_fDeltaTime)
{
    m_oInput.Update(a_fDeltaTime);
    UpdateScale(a_fDeltaTime);
    T2GUIElement::Tick(a_fDeltaTime);
}

void AGUISaveSlot::Create(TINT a_iNumber, ASaveSlot *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bNewGame)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;

    // The cursor.
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(pData->m_aszCursor[0]);
    m_oCursor.AddSection(pSection);
    m_oCursor.AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszCursor[1]));
    m_oCursor.AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszCursor[2]));
    m_oCursor.SetDelay(pData->m_fCursorDelay);
    TFLOAT fCursorWidth = pSection->GetWidth();
    TFLOAT fCursorHeight = pSection->GetHeight();
    m_oCursor.GetTransform().Scale(pData->m_fSlotCursorScale, pData->m_fSlotCursorScale);
    fCursorWidth *= pData->m_fSlotCursorScale;
    fCursorHeight *= pData->m_fSlotCursorScale;
    m_oCursor.SetDimensions(fCursorWidth, fCursorHeight);
    m_oCursor.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_oCursor.Hide();

    // The slot's number.
    TStringManager::String16Format(m_aTexts[TEXT_Number].m_awText, 0x100, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_SlotNumber), a_iNumber);
    m_aTexts[TEXT_Number].m_oText.ShowText(m_aTexts[TEXT_Number].m_awText, TTRUE);
    m_aTexts[TEXT_Number].m_oText.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    TFLOAT fNumberWidth, fNumberHeight;
    m_aTexts[TEXT_Number].m_oText.GetDimensions(fNumberWidth, fNumberHeight);
    m_aTexts[TEXT_Number].m_oText.GetTransform().Scale(pData->m_fSlotNumberScale, pData->m_fSlotNumberScale);
    fNumberWidth *= pData->m_fSlotNumberScale;
    fNumberHeight *= pData->m_fSlotNumberScale;
    m_oNumberArea.SetDimensions(fNumberWidth, fNumberHeight);
    m_oNumberArea.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    m_oNumberArea.GetTransform().SetTranslation(fCursorWidth + pData->m_fSlotGap, 0.0f);

    // The texts.
    TFLOAT fLevelWidth = 0.0f, fLevelHeight = 0.0f;
    TFLOAT fPercentWidth = 0.0f, fPercentHeight = 0.0f;
    TFLOAT fCountWidth = 0.0f, fCountHeight = 0.0f;
    TFLOAT fEmptyWidth = 0.0f, fEmptyHeight = 0.0f;
    T2GUITextureSection *pNoPicture = TNULL;
    TINT iLevel = -1;
    if (a_pSlot->m_iUsed == TTRUE) {
        ASavedGame &rGame = a_pSlot->m_oGame;
        iLevel = rGame.m_iLevel;
        if (iLevel == -1)
            iLevel = 0;
        AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
        TStringManager::String16Copy(m_aTexts[TEXT_Level].m_awText, pGame->GetLevelName(iLevel), 0x100);
        m_aTexts[TEXT_Level].m_oText.ShowText(m_aTexts[TEXT_Level].m_awText, TTRUE);
        m_aTexts[TEXT_Level].m_oText.GetDimensions(fLevelWidth, fLevelHeight);
        m_aTexts[TEXT_Level].m_oText.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        m_aTexts[TEXT_Level].m_oText.GetTransform().Scale(pData->m_fSlotTextScale, pData->m_fSlotTextScale);
        fLevelWidth *= pData->m_fSlotTextScale;
        fLevelHeight *= pData->m_fSlotTextScale;

        TINT iNumDone = pGame->GetNumDone(rGame);
        TFLOAT fNumToDo = pGame->GetNumToDo() - 12;
        TINT iPercent = TMath::Round(iNumDone / fNumToDo * 100.0f);
        TStringManager::String16Format(m_aTexts[TEXT_Percent].m_awText, 0x100, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Level_Completeness), iPercent);
        m_aTexts[TEXT_Percent].m_oText.ShowText(m_aTexts[TEXT_Percent].m_awText, TTRUE);
        m_aTexts[TEXT_Percent].m_oText.GetDimensions(fPercentWidth, fPercentHeight);
        m_aTexts[TEXT_Percent].m_oText.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        m_aTexts[TEXT_Percent].m_oText.GetTransform().SetTranslation(0.0f, fLevelHeight + pData->m_fSlotLineGap);
        m_aTexts[TEXT_Percent].m_oText.GetTransform().Scale(pData->m_fSlotTextScale, pData->m_fSlotTextScale);
        fPercentWidth *= pData->m_fSlotTextScale;
        fPercentHeight *= pData->m_fSlotTextScale;

        TINT iCount = pGame->GetNumFound(rGame);
        TStringManager::String16Format(m_aTexts[TEXT_Count].m_awText, 0x100, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Bonus_Completeness), iCount, 6);
        m_aTexts[TEXT_Count].m_oText.ShowText(m_aTexts[TEXT_Count].m_awText, TTRUE);
        m_aTexts[TEXT_Count].m_oText.GetDimensions(fCountWidth, fCountHeight);
        m_aTexts[TEXT_Count].m_oText.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
        m_aTexts[TEXT_Count].m_oText.GetTransform().SetTranslation(0.0f, fLevelHeight + fPercentHeight + pData->m_fSlotLineGap * 2.0f);
        m_aTexts[TEXT_Count].m_oText.GetTransform().Scale(pData->m_fSlotTextScale, pData->m_fSlotTextScale);
        fCountWidth *= pData->m_fSlotTextScale;
        fCountHeight *= pData->m_fSlotTextScale;
    } else {
        TStringManager::String16Copy(m_aTexts[TEXT_Empty].m_awText, a_wszEmpty, 0x100);
        m_aTexts[TEXT_Empty].m_oText.ShowText(m_aTexts[TEXT_Empty].m_awText, TTRUE);
        m_aTexts[TEXT_Empty].m_oText.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
        m_aTexts[TEXT_Empty].m_oText.GetTransform().Scale(pData->m_fSlotTextScale, pData->m_fSlotTextScale);
        m_aTexts[TEXT_Empty].m_oText.GetDimensions(fEmptyWidth, fEmptyHeight);
    }

    TFLOAT fTextHeight;
    if (a_pSlot->m_iUsed == TTRUE)
        fTextHeight = fLevelHeight + fPercentHeight + fCountHeight + pData->m_fSlotLineGap * 2.0f;
    else
        fTextHeight = fEmptyHeight;
    TFLOAT fTextWidth = pData->m_fSlotTextWidth;
    m_oTextArea.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    TFLOAT fX = fCursorWidth + pData->m_fSlotGap + fNumberWidth + pData->m_fSlotNumberGap;
    m_oTextArea.GetTransform().SetTranslation(fX, 0.0f);
    m_oTextArea.SetDimensions(fTextWidth, fTextHeight);

    // The picture.
    T2GUITextureSection *pPicture = pNoPicture;
    if (iLevel != -1)
        pPicture = GetLevelSection(iLevel);
    else if (a_bNewGame == TTRUE)
        pPicture = T2GUITextureSectionManager::GetTextureSection(pData->m_szEmptySlotPicture);
    else
        pPicture = T2GUITextureSectionManager::GetTextureSection(pData->m_szNoGamePicture);
    SetPictureSection(&m_oPicture, pPicture);
    m_oPicture.SetAnchors(T2GUIATTACHMENT_MIDDLELEFT, T2GUIATTACHMENT_MIDDLELEFT);
    TFLOAT fPictureWidth, fPictureHeight;
    m_oPicture.GetDimensions(fPictureWidth, fPictureHeight);
    TFLOAT fPictureX = fX + fTextWidth + pData->m_fSlotTextGap + fPictureWidth;
    m_oPicture.GetTransform().SetTranslation(fPictureX, 0.0f);
    m_oPicture.GetTransform().Scale(pData->m_fSlotPictureScale, pData->m_fSlotPictureScale);
    fPictureWidth *= pData->m_fSlotPictureScale;
    fPictureHeight *= pData->m_fSlotPictureScale;
    m_oPicture.SetDimensions(fPictureWidth, fPictureHeight);

    // All of it.
    TFLOAT fWidth = fPictureX + fPictureWidth;
    TFLOAT fMaxHeight = TMath::Max(fCursorHeight, fNumberHeight, fTextHeight);
    TFLOAT fHeight = TMath::Max(fMaxHeight, fPictureHeight);
    m_oContent.SetDimensions(fWidth, fHeight);
    m_oContent.AddChildTail(&m_oCursor);
    m_oContent.AddChildTail(&m_oNumberArea);
    m_oContent.AddChildTail(&m_oTextArea);
    m_oContent.AddChildTail(&m_oPicture);
    m_oNumberArea.AddChildTail(&m_aTexts[TEXT_Number].m_oText);
    if (a_pSlot->m_iUsed == TTRUE) {
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Level].m_oText);
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Percent].m_oText);
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Count].m_oText);
    } else {
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Empty].m_oText);
    }
    AddChildTail(&m_oContent);
    SetDimensions(fWidth + pData->m_fSlotMargin, fHeight + pData->m_fSlotMarginY);
    m_oInput.AddMapping(AInputMap::ACTION_Confirm, TFALSE, -1.0f);
}

void AGUISaveSlot::SetEnabled(TBOOL a_bEnabled)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    if (a_bEnabled == TTRUE)
        SetTextColour(PackColour(pData->m_afSlotColour[0], pData->m_afSlotColour[1], pData->m_afSlotColour[2], 1.0f));
    else
        SetTextColour(PackColour(pData->m_afSlotDisabledColour[0], pData->m_afSlotDisabledColour[1], pData->m_afSlotDisabledColour[2], 1.0f));
    m_bEnabled = a_bEnabled;
}

void AGUISaveSlot::Select()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    SetTextColour(PackColour(pData->m_afSlotSelectedColour[0], pData->m_afSlotSelectedColour[1], pData->m_afSlotSelectedColour[2], 1.0f));
    m_oCursor.Show();
    m_oScale.SetPlaying(TTRUE, TFALSE);
}

void AGUISaveSlot::Deselect()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    if (m_bEnabled == TTRUE) {
        SetTextColour(PackColour(pData->m_afSlotColour[0], pData->m_afSlotColour[1], pData->m_afSlotColour[2], 1.0f));
        m_oScale.SetPlaying(TFALSE, TTRUE);
        UpdateScale(0.0f);
        m_oCursor.Hide();
    }
}

void AGUISaveSlot::SetTextColour(TUINT32 a_uiColour)
{
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].m_oText.T2GUIElement::SetColour(a_uiColour);
}

void AGUISaveSlot::InitAnimation()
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

void AGUISaveSlot::UpdateScale(TFLOAT a_fDeltaTime)
{
    m_oScale.Update(a_fDeltaTime);
    SetElementScale(&m_oNumberArea, 1.0f, m_oScale.GetValue());
}

T2GUITextureSection *AGUISaveSlot::GetLevelSection(TINT a_iLevel)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    const TCHAR *szName = TNULL;
    switch (a_iLevel) {
    case AGameEventManager::LEVEL_A1L1:
        szName = pData->m_aszLevelPictures[0];
        break;
    case AGameEventManager::LEVEL_A1L2:
        szName = pData->m_aszLevelPictures[1];
        break;
    case AGameEventManager::LEVEL_A1L3:
        szName = pData->m_aszLevelPictures[2];
        break;
    case AGameEventManager::LEVEL_A1L4:
        szName = pData->m_aszLevelPictures[3];
        break;
    case AGameEventManager::LEVEL_A1L5:
        szName = pData->m_aszLevelPictures[4];
        break;
    case AGameEventManager::LEVEL_A2L1:
        szName = pData->m_aszLevelPictures[5];
        break;
    case AGameEventManager::LEVEL_A2L2:
        szName = pData->m_aszLevelPictures[6];
        break;
    case AGameEventManager::LEVEL_A2L4:
        szName = pData->m_aszLevelPictures[7];
        break;
    case AGameEventManager::LEVEL_A3L2:
        szName = pData->m_aszLevelPictures[8];
        break;
    case AGameEventManager::LEVEL_A3L3:
        szName = pData->m_aszLevelPictures[9];
        break;
    case AGameEventManager::LEVEL_BaseCamp1:
        szName = pData->m_aszMoreLevelPictures[0];
        break;
    case AGameEventManager::LEVEL_BaseCamp2:
        szName = pData->m_aszMoreLevelPictures[1];
        break;
    case AGameEventManager::LEVEL_BaseCamp3:
        szName = pData->m_aszMoreLevelPictures[2];
        break;
    }
    TCHAR szBuffer[0x100];
    TStringManager::String8Copy(szBuffer, szName, 0x100);
    return T2GUITextureSectionManager::GetTextureSection(szBuffer);
}

TBOOL AGUISaveSlot::IsPressed()
{
    return m_oScale.IsFinished() ? TFALSE : m_oInput.IsJustDown(1);
}
