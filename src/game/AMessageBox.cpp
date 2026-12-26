// The box with messages.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "game/ALocaleManager.h"
#include "game/GUICommon.h"
#include "game/AAnimatedValueSettings.h"
#include "game/AGUIManager.h"
#include "game/AMessageBox.h"

AMessageBox *AMessageBox::ms_pSingleton = TNULL;

AMessageBox::AMessageBox()
    : m_fTime(-1.0f), m_eState(STATE_Hidden), m_iNumCosts(0)
{
    LoadTRB();
    Init();
}

AMessageBox::~AMessageBox()
{
    UnloadTRB();
    m_oText.RemoveSelf();
}

void AMessageBox::LoadTRB()
{
    TString8 strPath("data/gui/popuptextboxdata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strPath.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = (Data *)m_pTRB->GetSymbolAddress("Main");
}

void AMessageBox::UnloadTRB()
{
    delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

void AMessageBox::Init()
{
    m_oText.SetTextStyle(&AGUIManager::ms_pSingleton->m_pData->m_oDefaultText);
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oText.SetTransform(0.0f, -m_pData->m_fBottomMargin, 0.0f);
    m_oText.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMessageFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oText.SetGroups(9);
    m_oText.EnableSounds(TFALSE);
    m_oCost.SetGroups(9);
    TStringManager::String16Copy(m_awText, TS16_LITERAL("\000"));
}

void AMessageBox::ShowText(TINT a_iText, TFLOAT a_fTime)
{
    ShowText(T2Locale::ms_pSingleton->GetString(a_iText), a_fTime);
}

void AMessageBox::ShowCost(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy)
{
    if (m_eState == STATE_FadeOut || m_eState == STATE_Hidden) {
        m_oCost.Show(a_iCount, a_iPickup, a_iTrophy);
        SetState(STATE_FadeIn);
        m_fTime = AGUIManager::ms_pSingleton->m_pData->m_fCostMessageTime;
    } else if (m_iNumCosts <= MAX_COSTS - 1) {
        Cost &rCost = m_aCosts[m_iNumCosts++];
        rCost.m_iCount = a_iCount;
        rCost.m_iPickup = a_iPickup;
        rCost.m_iTrophy = a_iTrophy;
    }
}

void AMessageBox::HideText()
{
    m_oText.Hide();
}

void AMessageBox::UnhideText()
{
    m_oText.Show();
}

void AMessageBox::ShowText(const TWCHAR *a_wszText, TFLOAT a_fTime)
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
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
    m_fTime = fTime;
}

void AMessageBox::Update(TFLOAT a_fDeltaTime)
{
    if (m_eState == STATE_Hidden) {
        if (m_iNumCosts == 0)
            return;
        Cost &rCost = m_aCosts[--m_iNumCosts];
        m_oCost.Show(rCost.m_iCount, rCost.m_iPickup, rCost.m_iTrophy);
        SetState(STATE_FadeIn);
        m_fTime = AGUIManager::ms_pSingleton->m_pData->m_fCostMessageTime;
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

void AMessageBox::GetFade(TINT a_eState, AAnimatedValueSettings &a_rSettings)
{
    switch (a_eState) {
    case STATE_FadeIn:
        a_rSettings.m_iHasStopValue = 1;
        a_rSettings.m_iMode = 0;
        a_rSettings.m_fMax = 1.0f;
        a_rSettings.m_fPeriod = m_pData->m_fFadeInTime;
        a_rSettings.m_fMin = 0.0f;
        if (m_eState == STATE_FadeOut)
            a_rSettings.m_fStartValue = (m_oText.m_uiColour & 0xFF) * (1.0f / 255.0f);
        else
            a_rSettings.m_fStartValue = 0.0f;
        a_rSettings.m_fStopValue = 1.0f;
        break;
    case STATE_FadeOut:
        a_rSettings.m_iHasStopValue = 1;
        a_rSettings.m_iMode = 1;
        a_rSettings.m_fMax = 1.0f;
        a_rSettings.m_fPeriod = m_pData->m_fFadeOutTime;
        a_rSettings.m_fMin = 0.0f;
        a_rSettings.m_fStartValue = 1.0f;
        a_rSettings.m_fStopValue = 0.0f;
        break;
    }
}

void AMessageBox::SetState(TINT a_eState)
{
    AAnimatedValueSettings oSettings;
    GetFade(a_eState, oSettings);
    m_oFade.RemoveElement(&m_oText);
    m_oFade.Start(oSettings, &m_oText);
    m_oFade.RemoveElement(&m_oCost);
    m_oFade.AddElement(&m_oCost);
    m_oFade.Reset();
    m_oFade.SetPlaying(TTRUE);
    m_eState = a_eState;
}

TFLOAT AMessageBox::GetTop()
{
    TFLOAT fWidth, fHeight;
    m_oText.GetDimensions(fWidth, fHeight);
    return m_pData->m_fBottomMargin + fHeight;
}

TFLOAT AMessageBox::GetReadTime(const TWCHAR *a_wszText)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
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
