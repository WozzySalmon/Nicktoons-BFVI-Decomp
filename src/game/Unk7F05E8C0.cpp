// The code on the cheat screen.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TString16.h"
#include "toshi/TStringManager.h"
#include "game/GUICommon.h"
#include "game/TUnk7F021D00.h"
#include "game/TUnk7F05E8C0.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk80135224.h"

TFLOAT powf(TFLOAT a_fX, TFLOAT a_fY) __asm__("fn_7F1E8288");

TUnk7F05E8C0::TUnk7F05E8C0()
    : m_oDigits(1, NUM_DIGITS, 0.0f, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk6FC),
      m_oLines(1, NUM_DIGITS, 0.0f, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk6FC),
      m_oBox(TFALSE, TFALSE, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374), m_iNumDigits(0), m_bFound(TFALSE), m_iCheat(-1)
{
    Init();
}

TUnk7F05E8C0::~TUnk7F05E8C0()
{
    RemoveAll();
}

void TUnk7F05E8C0::RemoveAll()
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

void TUnk7F05E8C0::Init()
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    for (TINT i = 0; i < NUM_DIGITS; i++) {
        SetDigitText(i, TS16_LITERAL("\000?\000"));
        TStringManager::String16Copy(m_aLines[i].m_awText, TS16_LITERAL("\000_\000"), -1);
        m_aLines[i].m_oText.ShowText(m_aLines[i].m_awText, TTRUE);
        m_aDigits[i].m_oText.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
        m_aLines[i].m_oText.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
        m_oDigits.AddElement(&m_aDigits[i].m_oText, 0, i);
        m_oLines.AddElement(&m_aLines[i].m_oText, 0, i);
    }
    SetDigitsPosition(pData->m_vUnk700.x, pData->m_vUnk700.y);
    SetLinesPosition(pData->m_vUnk708.x, pData->m_vUnk708.y);
    m_oDigits.SetAnchors(0, 0);
    m_oLines.SetAnchors(0, 0);
    AddChildTail(&m_oDigits);
    AddChildTail(&m_oLines);
    m_oBox.SetDimensions(pData->m_vUnk710.x, pData->m_vUnk710.y);
    m_oBox.m_oTransform.SetTranslation(pData->m_vUnk718.x, pData->m_vUnk718.y);
    m_oBox.SetStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk4DC);
    m_oBox.SetAnchors(0, 0);
    AddChildTail(&m_oBox);
    SetElementScale(&m_oDigits, pData->m_fUnk74C);
    SetElementScale(&m_oLines, pData->m_fUnk74C);
}

void TUnk7F05E8C0::SetDigitText(TINT a_iDigit, const TWCHAR *a_wszText)
{
    Digit &rDigit = m_aDigits[a_iDigit];
    TStringManager::String16Copy(rDigit.m_awText, a_wszText, -1);
    rDigit.m_oText.ShowText(rDigit.m_awText, TTRUE);
}

void TUnk7F05E8C0::SetDigitsPosition(TFLOAT a_fX, TFLOAT a_fY)
{
    m_oDigits.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oDigits.GetDimensions(fWidth, fHeight);
    TFLOAT fDigitWidth, fDigitHeight;
    m_aDigits.m_aItems[0].m_oText.GetDimensions(fDigitWidth, fDigitHeight);
    a_fX = a_fX - fWidth * 0.5f + fDigitWidth * 0.5f + TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk6FC * 0.5f;
    a_fY = a_fY - fHeight * 0.5f + fDigitHeight * 0.5f;
    m_oDigits.m_oTransform.SetTranslation(a_fX, a_fY);
}

void TUnk7F05E8C0::SetLinesPosition(TFLOAT a_fX, TFLOAT a_fY)
{
    m_oLines.Tick(0.0f);
    TFLOAT fWidth, fHeight;
    m_oLines.GetDimensions(fWidth, fHeight);
    TFLOAT fLineWidth, fLineHeight;
    m_aLines.m_aItems[0].m_oText.GetDimensions(fLineWidth, fLineHeight);
    a_fX = a_fX - fWidth * 0.5f + fLineWidth * 0.5f + TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk6FC * 0.5f;
    a_fY = a_fY - fHeight * 0.5f + fLineHeight * 0.5f;
    m_oLines.m_oTransform.SetTranslation(a_fX, a_fY);
}

void TUnk7F05E8C0::AddDigit(TINT a_iValue)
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

void TUnk7F05E8C0::RemoveDigit()
{
    if (m_iNumDigits != 0) {
        SetDigitText(m_iNumDigits - 1, TS16_LITERAL("\000?\000"));
        m_iNumDigits--;
        CheckCode();
    }
}

void TUnk7F05E8C0::CheckCode()
{
    if (m_iNumDigits < NUM_DIGITS) {
        m_bFound = TFALSE;
        UpdateName();
    } else {
        TINT iCode = 0;
        for (TINT i = NUM_DIGITS - 1; i >= 0; i--)
            iCode += m_aDigits[i].m_iValue * TMath::Round(powf(10.0f, NUM_DIGITS - 1 - i));
        TUnk7F021D00 *pCheats = lbl_801350EC;
        TBOOL bFound = TFALSE;
        for (TINT i = 0; i < NUM_CHEATS; i++) {
            if (pCheats->Unk7F021D80(i) == iCode) {
                ShowName(i);
                bFound = TTRUE;
                m_iCheat = i;
            }
        }
        m_bFound = bFound;
        UpdateName();
    }
}

void TUnk7F05E8C0::UpdateName()
{
    if (!m_bFound) {
        m_oName.RemoveSelf();
        m_iCheat = -1;
    }
}

void TUnk7F05E8C0::ShowName(TINT a_iCheat)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TINT iText = lbl_801350EC->Unk7F021D90(a_iCheat);
    m_oName.ShowText(T2Locale::ms_pSingleton->GetString(iText), TTRUE);
    m_oBox.AddChildTail(&m_oName);
    m_oName.SetWidth(pData->m_fUnk720);
}
