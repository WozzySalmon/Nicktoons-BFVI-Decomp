// The box with messages.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "game/ALocaleManager.h"
#include "game/GUICommon.h"
#include "game/TUnk7F0676F4.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135248.h"

TUnk80135248::TUnk80135248()
    : m_fTime(-1.0f), m_eState(STATE_Hidden), m_iNumCosts(0)
{
    LoadTRB();
    Init();
}

TUnk80135248::~TUnk80135248()
{
    UnloadTRB();
    m_oText.RemoveSelf();
}

void TUnk80135248::LoadTRB()
{
    TString8 strPath("data/gui/popuptextboxdata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = (Data *)m_pTRB->GetSymbolAddress("Main");
}

void TUnk80135248::UnloadTRB()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

void TUnk80135248::Init()
{
    m_oText.SetTextStyle(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk04);
    m_oText.SetAnchors(7, 7);
    m_oText.SetTransform(0.0f, -m_pData->m_fUnk04, 0.0f);
    m_oText.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk464, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oText.SetUnk50(9);
    m_oText.EnableSounds(TFALSE);
    m_oCost.SetUnk50(9);
    TStringManager::String16Copy(m_awText, TS16_LITERAL("\000"));
}

void TUnk80135248::ShowText(TINT a_iText, TFLOAT a_fUnk)
{
    ShowText(T2Locale::ms_pSingleton->GetString(a_iText), a_fUnk);
}

void TUnk80135248::ShowCost(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy)
{
    if (m_eState == STATE_FadeOut || m_eState == STATE_Hidden) {
        m_oCost.Show(a_iCount, a_iPickup, a_iTrophy);
        SetState(STATE_FadeIn);
        m_fTime = TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk890;
    } else if (m_iNumCosts <= MAX_COSTS - 1) {
        Cost &rCost = m_aCosts[m_iNumCosts++];
        rCost.m_iCount = a_iCount;
        rCost.m_iPickup = a_iPickup;
        rCost.m_iTrophy = a_iTrophy;
    }
}

void TUnk80135248::HideText()
{
    m_oText.Hide();
}

void TUnk80135248::UnhideText()
{
    m_oText.Show();
}

void TUnk80135248::ShowText(const TWCHAR *a_wszText, TFLOAT a_fUnk)
{
    TFLOAT fTime = GetReadTime(a_wszText);
    if (TStringManager::String16Compare(a_wszText, m_awText, 0x100) != 0 || m_eState == STATE_FadeOut || m_eState == STATE_Hidden) {
        TStringManager::String16Length(a_wszText);
        TStringManager::String16Copy(m_awText, a_wszText, 0x100);
        SetState(STATE_FadeIn);
    } else if (m_eState == STATE_Shown) {
        m_fTime = fTime;
    } else {
        return;
    }
    m_oCost.RemoveSelf();
    m_oText.SetText(m_awText);
    m_oText.RemoveSelf();
    TUnk80135224::ms_pSingleton->GetRootElement()->AddChildTail(&m_oText);
    m_fTime = fTime;
}

void TUnk80135248::Update(TFLOAT a_fDeltaTime)
{
    if (m_eState == STATE_Hidden) {
        if (m_iNumCosts == 0)
            return;
        Cost &rCost = m_aCosts[--m_iNumCosts];
        m_oCost.Show(rCost.m_iCount, rCost.m_iPickup, rCost.m_iTrophy);
        SetState(STATE_FadeIn);
        m_fTime = TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk890;
    }
    m_oFade.Update(a_fDeltaTime);
    switch (m_eState) {
    case STATE_FadeIn:
        if (!m_oFade.IsPlaying())
            m_eState = STATE_Shown;
        break;
    case STATE_Shown:
        m_fTime -= a_fDeltaTime;
        if (m_fTime < 0.0f)
            SetState(STATE_FadeOut);
        break;
    case STATE_FadeOut:
        if (!m_oFade.IsPlaying()) {
            m_oCost.RemoveSelf();
            m_oText.RemoveSelf();
            m_oFade.SetPlaying(TFALSE);
            m_eState = STATE_Hidden;
        }
        break;
    }
}

void TUnk80135248::GetFade(TINT a_eState, TUnk7F0676F4 &a_rSettings)
{
    switch (a_eState) {
    case STATE_FadeIn:
        a_rSettings.m_iUnk0C = 1;
        a_rSettings.m_iUnk18 = 0;
        a_rSettings.m_fUnk00 = 1.0f;
        a_rSettings.m_fUnk14 = m_pData->m_fFadeInTime;
        a_rSettings.m_fUnk04 = 0.0f;
        if (m_eState == STATE_FadeOut)
            a_rSettings.m_fUnk10 = (m_oText.m_uiColour & 0xFF) * (1.0f / 255.0f);
        else
            a_rSettings.m_fUnk10 = 0.0f;
        a_rSettings.m_fUnk08 = 1.0f;
        break;
    case STATE_FadeOut:
        a_rSettings.m_iUnk0C = 1;
        a_rSettings.m_iUnk18 = 1;
        a_rSettings.m_fUnk00 = 1.0f;
        a_rSettings.m_fUnk14 = m_pData->m_fFadeOutTime;
        a_rSettings.m_fUnk04 = 0.0f;
        a_rSettings.m_fUnk10 = 1.0f;
        a_rSettings.m_fUnk08 = 0.0f;
        break;
    }
}

void TUnk80135248::SetState(TINT a_eState)
{
    TUnk7F0676F4 oSettings;
    GetFade(a_eState, oSettings);
    m_oFade.RemoveElement(&m_oText);
    m_oFade.Start(oSettings, &m_oText);
    m_oFade.RemoveElement(&m_oCost);
    m_oFade.AddElement(&m_oCost);
    m_oFade.Reset();
    m_oFade.SetPlaying(TTRUE);
    m_eState = a_eState;
}

TFLOAT TUnk80135248::GetTop()
{
    TFLOAT fWidth, fHeight;
    m_oText.GetDimensions(fWidth, fHeight);
    return m_pData->m_fUnk04 + fHeight;
}

TFLOAT TUnk80135248::GetReadTime(const TWCHAR *a_wszText)
{
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TFLOAT fUnit = 1.0f;
    TFLOAT fTime = 0.2f;
    switch (((ALocaleManager *)T2Locale::ms_pSingleton)->GetConsoleLanguage()) {
    case 0:
        fUnit = pData->m_aReadTimes[0].m_fUnit;
        fTime = pData->m_aReadTimes[0].m_fTime;
        break;
    case 1:
        fUnit = pData->m_aReadTimes[1].m_fUnit;
        fTime = pData->m_aReadTimes[1].m_fTime;
        break;
    case 2:
        fUnit = pData->m_aReadTimes[2].m_fUnit;
        fTime = pData->m_aReadTimes[2].m_fTime;
        break;
    case 3:
        fUnit = pData->m_aReadTimes[3].m_fUnit;
        fTime = pData->m_aReadTimes[3].m_fTime;
        break;
    case 4:
        fUnit = pData->m_aReadTimes[4].m_fUnit;
        fTime = pData->m_aReadTimes[4].m_fTime;
        break;
    case 5:
        fUnit = pData->m_aReadTimes[5].m_fUnit;
        fTime = pData->m_aReadTimes[5].m_fTime;
        break;
    case 6:
        fUnit = pData->m_aReadTimes[6].m_fUnit;
        fTime = pData->m_aReadTimes[6].m_fTime;
        break;
    }
    return TStringManager::String16Length(a_wszText) / fUnit * fTime;
}
