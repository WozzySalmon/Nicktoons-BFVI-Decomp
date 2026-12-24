// A save slot in a menu.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F06CE24.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk80135224.h"

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TUnk7F06CE24::TUnk7F06CE24(TINT a_iNumber, TUnk7F0A7C28Record *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bUnk)
    : TUnk7F07347C(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374)
{
    Create(a_iNumber, a_pSlot, a_wszEmpty, a_bUnk);
    ShowFrame(TFALSE);
    InitAnimation();
}

TUnk7F06CE24::~TUnk7F06CE24()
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

void TUnk7F06CE24::Tick(TFLOAT a_fDeltaTime)
{
    m_oInput.Unk7F008E50(a_fDeltaTime);
    UpdateScale(a_fDeltaTime);
    TUnk7F18BD34::Tick(a_fDeltaTime);
}

void TUnk7F06CE24::Create(TINT a_iNumber, TUnk7F0A7C28Record *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bUnk)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;

    // The cursor.
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk664[0]);
    m_oCursor.AddSection(pSection);
    m_oCursor.AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk664[1]));
    m_oCursor.AddSection(T2GUITextureSectionManager::GetTextureSection(pData->m_aszUnk664[2]));
    m_oCursor.SetDelay(pData->m_fUnk670);
    TFLOAT fCursorWidth = pSection->GetWidth();
    TFLOAT fCursorHeight = pSection->GetHeight();
    m_oCursor.GetTransform().Scale(pData->m_fUnk660, pData->m_fUnk660);
    fCursorWidth *= pData->m_fUnk660;
    fCursorHeight *= pData->m_fUnk660;
    m_oCursor.SetDimensions(fCursorWidth, fCursorHeight);
    m_oCursor.SetAnchors(3, 3);
    m_oCursor.Hide();

    // The slot's number.
    TStringManager::String16Format(m_aTexts[TEXT_Number].m_awText, 0x100, T2Locale::ms_pSingleton->GetString(0x6A), a_iNumber);
    m_aTexts[TEXT_Number].m_oText.ShowText(m_aTexts[TEXT_Number].m_awText, TTRUE);
    m_aTexts[TEXT_Number].m_oText.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    TFLOAT fNumberWidth, fNumberHeight;
    m_aTexts[TEXT_Number].m_oText.GetDimensions(fNumberWidth, fNumberHeight);
    m_aTexts[TEXT_Number].m_oText.GetTransform().Scale(pData->m_fUnk654, pData->m_fUnk654);
    fNumberWidth *= pData->m_fUnk654;
    fNumberHeight *= pData->m_fUnk654;
    m_oNumberArea.SetDimensions(fNumberWidth, fNumberHeight);
    m_oNumberArea.SetAnchors(3, 3);
    m_oNumberArea.GetTransform().SetTranslation(fCursorWidth + pData->m_fUnk63C, 0.0f);

    // The texts.
    TFLOAT fLevelWidth = 0.0f, fLevelHeight = 0.0f;
    TFLOAT fPercentWidth = 0.0f, fPercentHeight = 0.0f;
    TFLOAT fCountWidth = 0.0f, fCountHeight = 0.0f;
    TFLOAT fEmptyWidth = 0.0f, fEmptyHeight = 0.0f;
    T2GUITextureSection *pNoPicture = TNULL;
    TINT iLevel = -1;
    if (a_pSlot->m_iUnk0 == TTRUE) {
        TUnk7F0A7A5C &rGame = a_pSlot->m_oUnk4;
        iLevel = rGame.m_iUnk0;
        if (iLevel == -1)
            iLevel = 0;
        TUnk7F086C1C *pGame = lbl_801352C8;
        TStringManager::String16Copy(m_aTexts[TEXT_Level].m_awText, pGame->GetLevelName(iLevel), 0x100);
        m_aTexts[TEXT_Level].m_oText.ShowText(m_aTexts[TEXT_Level].m_awText, TTRUE);
        m_aTexts[TEXT_Level].m_oText.GetDimensions(fLevelWidth, fLevelHeight);
        m_aTexts[TEXT_Level].m_oText.SetAnchors(0, 0);
        m_aTexts[TEXT_Level].m_oText.GetTransform().Scale(pData->m_fUnk658, pData->m_fUnk658);
        fLevelWidth *= pData->m_fUnk658;
        fLevelHeight *= pData->m_fUnk658;

        TINT iNumDone = pGame->GetNumDone(rGame);
        TFLOAT fNumToDo = pGame->GetNumToDo() - 12;
        TINT iPercent = TMath::Round(iNumDone / fNumToDo * 100.0f);
        TStringManager::String16Format(m_aTexts[TEXT_Percent].m_awText, 0x100, T2Locale::ms_pSingleton->GetString(0x68), iPercent);
        m_aTexts[TEXT_Percent].m_oText.ShowText(m_aTexts[TEXT_Percent].m_awText, TTRUE);
        m_aTexts[TEXT_Percent].m_oText.GetDimensions(fPercentWidth, fPercentHeight);
        m_aTexts[TEXT_Percent].m_oText.SetAnchors(0, 0);
        m_aTexts[TEXT_Percent].m_oText.GetTransform().SetTranslation(0.0f, fLevelHeight + pData->m_fUnk648);
        m_aTexts[TEXT_Percent].m_oText.GetTransform().Scale(pData->m_fUnk658, pData->m_fUnk658);
        fPercentWidth *= pData->m_fUnk658;
        fPercentHeight *= pData->m_fUnk658;

        TINT iCount = pGame->GetNumFound(rGame);
        TStringManager::String16Format(m_aTexts[TEXT_Count].m_awText, 0x100, T2Locale::ms_pSingleton->GetString(0x69), iCount, 6);
        m_aTexts[TEXT_Count].m_oText.ShowText(m_aTexts[TEXT_Count].m_awText, TTRUE);
        m_aTexts[TEXT_Count].m_oText.GetDimensions(fCountWidth, fCountHeight);
        m_aTexts[TEXT_Count].m_oText.SetAnchors(0, 0);
        m_aTexts[TEXT_Count].m_oText.GetTransform().SetTranslation(0.0f, fLevelHeight + fPercentHeight + pData->m_fUnk648 * 2.0f);
        m_aTexts[TEXT_Count].m_oText.GetTransform().Scale(pData->m_fUnk658, pData->m_fUnk658);
        fCountWidth *= pData->m_fUnk658;
        fCountHeight *= pData->m_fUnk658;
    } else {
        TStringManager::String16Copy(m_aTexts[TEXT_Empty].m_awText, a_wszEmpty, 0x100);
        m_aTexts[TEXT_Empty].m_oText.ShowText(m_aTexts[TEXT_Empty].m_awText, TTRUE);
        m_aTexts[TEXT_Empty].m_oText.SetAnchors(3, 3);
        m_aTexts[TEXT_Empty].m_oText.GetTransform().Scale(pData->m_fUnk658, pData->m_fUnk658);
        m_aTexts[TEXT_Empty].m_oText.GetDimensions(fEmptyWidth, fEmptyHeight);
    }

    TFLOAT fTextHeight;
    if (a_pSlot->m_iUnk0 == TTRUE)
        fTextHeight = fLevelHeight + fPercentHeight + fCountHeight + pData->m_fUnk648 * 2.0f;
    else
        fTextHeight = fEmptyHeight;
    TFLOAT fTextWidth = pData->m_fUnk638;
    m_oTextArea.SetAnchors(3, 3);
    TFLOAT fX = fCursorWidth + pData->m_fUnk63C + fNumberWidth + pData->m_fUnk640;
    m_oTextArea.GetTransform().SetTranslation(fX, 0.0f);
    m_oTextArea.SetDimensions(fTextWidth, fTextHeight);

    // The picture.
    T2GUITextureSection *pPicture = pNoPicture;
    if (iLevel != -1)
        pPicture = GetLevelSection(iLevel);
    else if (a_bUnk == TTRUE)
        pPicture = T2GUITextureSectionManager::GetTextureSection(pData->m_szUnk69C);
    else
        pPicture = T2GUITextureSectionManager::GetTextureSection(pData->m_szUnk6A0);
    SetPictureSection(&m_oPicture, pPicture);
    m_oPicture.SetAnchors(3, 3);
    TFLOAT fPictureWidth, fPictureHeight;
    m_oPicture.GetDimensions(fPictureWidth, fPictureHeight);
    TFLOAT fPictureX = fX + fTextWidth + pData->m_fUnk644 + fPictureWidth;
    m_oPicture.GetTransform().SetTranslation(fPictureX, 0.0f);
    m_oPicture.GetTransform().Scale(pData->m_fUnk65C, pData->m_fUnk65C);
    fPictureWidth *= pData->m_fUnk65C;
    fPictureHeight *= pData->m_fUnk65C;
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
    if (a_pSlot->m_iUnk0 == TTRUE) {
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Level].m_oText);
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Percent].m_oText);
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Count].m_oText);
    } else {
        m_oTextArea.AddChildTail(&m_aTexts[TEXT_Empty].m_oText);
    }
    AddChildTail(&m_oContent);
    SetDimensions(fWidth + pData->m_fUnk64C, fHeight + pData->m_fUnk650);
    m_oInput.Unk7F00976C(1, TFALSE, -1.0f);
}

void TUnk7F06CE24::SetEnabled(TBOOL a_bEnabled)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    if (a_bEnabled == TTRUE)
        SetTextColour(PackColour(pData->m_afUnk614[0], pData->m_afUnk614[1], pData->m_afUnk614[2], 1.0f));
    else
        SetTextColour(PackColour(pData->m_afUnk620[0], pData->m_afUnk620[1], pData->m_afUnk620[2], 1.0f));
    m_bEnabled = a_bEnabled;
}

void TUnk7F06CE24::Select()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    SetTextColour(PackColour(pData->m_afUnk62C[0], pData->m_afUnk62C[1], pData->m_afUnk62C[2], 1.0f));
    m_oCursor.Show();
    m_oScale.SetPlaying(TTRUE, TFALSE);
}

void TUnk7F06CE24::Deselect()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    if (m_bEnabled == TTRUE) {
        SetTextColour(PackColour(pData->m_afUnk614[0], pData->m_afUnk614[1], pData->m_afUnk614[2], 1.0f));
        m_oScale.SetPlaying(TFALSE, TTRUE);
        UpdateScale(0.0f);
        m_oCursor.Hide();
    }
}

void TUnk7F06CE24::SetTextColour(TUINT32 a_uiColour)
{
    for (TINT i = 0; i < NUM_TEXTS; i++)
        m_aTexts[i].m_oText.TUnk7F18BD34::SetColour(a_uiColour);
}

void TUnk7F06CE24::InitAnimation()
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

void TUnk7F06CE24::UpdateScale(TFLOAT a_fDeltaTime)
{
    m_oScale.Update(a_fDeltaTime);
    SetElementScale(&m_oNumberArea, 1.0f, m_oScale.GetValue());
}

T2GUITextureSection *TUnk7F06CE24::GetLevelSection(TINT a_iLevel)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    const TCHAR *szName = TNULL;
    switch (a_iLevel) {
    case 0:
        szName = pData->m_aszUnk674[0];
        break;
    case 1:
        szName = pData->m_aszUnk674[1];
        break;
    case 2:
        szName = pData->m_aszUnk674[2];
        break;
    case 3:
        szName = pData->m_aszUnk674[3];
        break;
    case 4:
        szName = pData->m_aszUnk674[4];
        break;
    case 5:
        szName = pData->m_aszUnk674[5];
        break;
    case 6:
        szName = pData->m_aszUnk674[6];
        break;
    case 7:
        szName = pData->m_aszUnk674[7];
        break;
    case 8:
        szName = pData->m_aszUnk674[8];
        break;
    case 9:
        szName = pData->m_aszUnk674[9];
        break;
    case 10:
        szName = pData->m_aszUnk6A4[0];
        break;
    case 11:
        szName = pData->m_aszUnk6A4[1];
        break;
    case 12:
        szName = pData->m_aszUnk6A4[2];
        break;
    }
    TCHAR szBuffer[0x100];
    TStringManager::String8Copy(szBuffer, szName, 0x100);
    return T2GUITextureSectionManager::GetTextureSection(szBuffer);
}

TBOOL TUnk7F06CE24::IsPressed()
{
    return m_oScale.IsFinished() ? TFALSE : m_oInput.Unk7F0097D0(1);
}
