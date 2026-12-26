// The code on the cheat screen.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/ACheatManager.h"
#include "game/ACheatCode.h"
#include "game/GUIHelpers.h"
#include "game/AGUIManager.h"

TFLOAT powf(TFLOAT a_fX, TFLOAT a_fY) __asm__("__ieee754_powf");

ACheatCode::ACheatCode()
    : m_oDigits(1, NUM_DIGITS, 0.0f, AGUIManager::ms_pSingleton->m_pData->m_fCheatDigitGap),
      m_oLines(1, NUM_DIGITS, 0.0f, AGUIManager::ms_pSingleton->m_pData->m_fCheatDigitGap),
      m_oBox(TFALSE, TFALSE, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame), m_iNumDigits(0), m_bFound(TFALSE), m_iCheat(-1)
{
    Init();
}

ACheatCode::~ACheatCode()
{
    RemoveAll();
}

void ACheatCode::RemoveAll()
{
    for (TINT i = 0; i < NUM_DIGITS; i++) {
        m_oDigits.RemoveElement(&m_aDigits[i].m_oText);
        m_oLines.RemoveElement(&m_aLines[i].m_oText);
    }
    m_oDigits.RemoveSelf();
    m_oLines.RemoveSelf();
    m_oName.RemoveSelf();
    m_oBox.RemoveSelf();
}

void ACheatCode::Init()
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    for (TINT i = 0; i < NUM_DIGITS; i++) {
        SetDigitText(i, TS16_LITERAL("\000?\000"));
        TStringManager::String16Copy(m_aLines[i].m_awText, TS16_LITERAL("\000_\000"), -1);
        m_aLines[i].m_oText.ShowText(m_aLines[i].m_awText, TTRUE);
        m_aDigits[i].m_oText.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
        m_aLines[i].m_oText.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
        m_oDigits.AddElement(&m_aDigits[i].m_oText, 0, i);
        m_oLines.AddElement(&m_aLines[i].m_oText, 0, i);
    }
    SetDigitsPosition(pData->m_vCheatDigits.x, pData->m_vCheatDigits.y);
    SetLinesPosition(pData->m_vCheatLines.x, pData->m_vCheatLines.y);
    m_oDigits.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    m_oLines.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    AddChildTail(&m_oDigits);
    AddChildTail(&m_oLines);
    m_oBox.SetDimensions(pData->m_vCheatNameSize.x, pData->m_vCheatNameSize.y);
    m_oBox.m_oTransform.SetTranslation(pData->m_vCheatName.x, pData->m_vCheatName.y);
    m_oBox.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oCheatNameFrame);
    m_oBox.SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    AddChildTail(&m_oBox);
    SetElementScale(&m_oDigits, pData->m_fCheatDigitScale);
    SetElementScale(&m_oLines, pData->m_fCheatDigitScale);
}

void ACheatCode::SetDigitText(TINT a_iDigit, const TWCHAR *a_wszText)
{
    Digit &rDigit = m_aDigits[a_iDigit];
    TStringManager::String16Copy(rDigit.m_awText, a_wszText, -1);
    rDigit.m_oText.ShowText(rDigit.m_awText, TTRUE);
}

void ACheatCode::SetDigitsPosition(TFLOAT a_fX, TFLOAT a_fY)
{
    m_oDigits.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oDigits.GetDimensions(fWidth, fHeight);
    TFLOAT fDigitWidth, fDigitHeight;
    m_aDigits.m_aItems[0].m_oText.GetDimensions(fDigitWidth, fDigitHeight);
    a_fX = a_fX - fWidth * 0.5f + fDigitWidth * 0.5f + AGUIManager::ms_pSingleton->m_pData->m_fCheatDigitGap * 0.5f;
    a_fY = a_fY - fHeight * 0.5f + fDigitHeight * 0.5f;
    m_oDigits.m_oTransform.SetTranslation(a_fX, a_fY);
}

void ACheatCode::SetLinesPosition(TFLOAT a_fX, TFLOAT a_fY)
{
    m_oLines.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oLines.GetDimensions(fWidth, fHeight);
    TFLOAT fLineWidth, fLineHeight;
    m_aLines.m_aItems[0].m_oText.GetDimensions(fLineWidth, fLineHeight);
    a_fX = a_fX - fWidth * 0.5f + fLineWidth * 0.5f + AGUIManager::ms_pSingleton->m_pData->m_fCheatDigitGap * 0.5f;
    a_fY = a_fY - fHeight * 0.5f + fLineHeight * 0.5f;
    m_oLines.m_oTransform.SetTranslation(a_fX, a_fY);
}

void ACheatCode::AddDigit(TINT a_iValue)
{
    if (m_iNumDigits < NUM_DIGITS) {
        TString16 strDigit;
        strDigit.Format(TS16_LITERAL("\000%\000d\000"), a_iValue);
        m_aDigits[m_iNumDigits].m_iValue = a_iValue;
        SetDigitText(m_iNumDigits, strDigit.GetString());
        m_iNumDigits++;
        CheckCode();
    }
}

void ACheatCode::RemoveDigit()
{
    if (m_iNumDigits != 0) {
        SetDigitText(m_iNumDigits - 1, TS16_LITERAL("\000?\000"));
        m_iNumDigits--;
        CheckCode();
    }
}

void ACheatCode::CheckCode()
{
    if (m_iNumDigits < NUM_DIGITS) {
        m_bFound = TFALSE;
        UpdateName();
    } else {
        TINT iCode = 0;
        for (TINT i = NUM_DIGITS - 1; i >= 0; i--)
            iCode += m_aDigits[i].m_iValue * TMath::Round(powf(10.0f, NUM_DIGITS - 1 - i));
        ACheatManager *pCheats = ACheatManager::ms_pSingleton;
        TBOOL bFound = TFALSE;
        for (TINT i = 0; i < NUM_CHEATS; i++) {
            if (pCheats->GetCode(i) == iCode) {
                ShowName(i);
                bFound = TTRUE;
                m_iCheat = i;
            }
        }
        m_bFound = bFound;
        UpdateName();
    }
}

void ACheatCode::UpdateName()
{
    if (!m_bFound) {
        m_oName.RemoveSelf();
        m_iCheat = -1;
    }
}

void ACheatCode::ShowName(TINT a_iCheat)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TINT iText = ACheatManager::ms_pSingleton->GetText(a_iCheat);
    m_oName.ShowText(T2Locale::ms_pSingleton->GetString(iText), TTRUE);
    m_oBox.AddChildTail(&m_oName);
    m_oName.SetWidth(pData->m_fCheatNameWidth);
}
