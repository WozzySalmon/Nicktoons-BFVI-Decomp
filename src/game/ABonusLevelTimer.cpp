#include <new>
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GUIFont.h"
#include "game/ABonusLevelTimer.h"
#include "toshi/T2GUITextureSectionManager.h"
#include "game/GUIHelpers.h"
#include "game/AGUIManager.h"
#include "game/AFontManager.h"


ABonusLevelTimer::ABonusLevelTimer()
    : m_bFlash(TFALSE), m_fFlashTime(0.0f), m_fAngle(0.0f), m_bCreated(TFALSE), m_pFont(g_pCartoonFont)
{
}

ABonusLevelTimer::~ABonusLevelTimer()
{
}

void ABonusLevelTimer::Init()
{
    if (m_bCreated)
        return;
    m_bCreated = TTRUE;
    m_oPicture.SetMaterial(T2GUITextureSectionManager::GetTextureSection("BonusTimer"), TTRUE);
    AddChildTail(&m_oPicture);
    TFLOAT fWidth, fHeight;
    m_oPicture.GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    m_oSpiral.SetMaterial(T2GUITextureSectionManager::GetTextureSection("BonusSpiral"), TTRUE);
    m_oSpiral.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    AddChildTail(&m_oSpiral);
    SetTime(0.0f);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TFLOAT fScale = pData->m_fBonusTimerScale;
    m_oText.SetFont(m_pFont, 0.0f);
    m_oText.SetText(m_wszTime);
    m_oText.SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    m_oText.SetScale(fScale);
    m_oText.SetAlign(T2GUIFont::ALIGN_Left);
    m_oText.SetHeight(m_pFont->GetLineHeight() * fScale);
    m_oText.GetTransform().SetTranslation(pData->m_vBonusTimerText.x, pData->m_vBonusTimerText.y);
    AddChildTail(&m_oText);
}

void ABonusLevelTimer::Deinit()
{
    if (m_bCreated) {
        m_bCreated = TFALSE;
        m_oText.RemoveSelf();
        m_oPicture.RemoveSelf();
        m_oSpiral.RemoveSelf();
    }
}

void ABonusLevelTimer::Update(TFLOAT a_fTime, TBOOL a_bCountsDown, TFLOAT a_fDeltaTime, TFLOAT a_fLowTime)
{
    SetTime(a_fTime);
    TBOOL bLow = TFALSE;
    if (!a_bCountsDown)
        bLow = a_fTime >= a_fLowTime;
    else if (a_fTime <= a_fLowTime)
        bLow = TTRUE;
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    TUINT32 uiColour = PackColour(pData->m_afBonusTimerColour[0], pData->m_afBonusTimerColour[1], pData->m_afBonusTimerColour[2], 1.0f);
    if (bLow) {
        if (m_bFlash)
            uiColour = PackColour(pData->m_afBonusTimerLowColour[0], pData->m_afBonusTimerLowColour[1], pData->m_afBonusTimerLowColour[2], 1.0f);
        m_fFlashTime -= a_fDeltaTime;
        if (m_fFlashTime <= 0.0f) {
            m_bFlash ^= TTRUE;
            m_fFlashTime = 0.25f;
        }
    }
    m_fAngle += a_fDeltaTime;
    TMath::NormaliseAngle(m_fAngle);
    m_oSpiral.GetTransform().SetIdentity();
    m_oSpiral.GetTransform().Rotate(m_fAngle);
    m_oText.SetColour(uiColour);
}

void ABonusLevelTimer::SetTime(TFLOAT a_fTime)
{
    // The format is "%d" in 16-bit characters (this compiler's L"" has 32-bit ones).
    TINT iTime = TMath::CeilToInt(a_fTime);
    iTime = TMath::Max(iTime, 0);
    TStringManager::String16Format(m_wszTime, 4, (const TWCHAR *)"\0%\0d\0", iTime);
    m_oText.SetWidth(m_pFont->GetTextWidth(m_wszTime, AGUIManager::ms_pSingleton->m_pData->m_fBonusTimerScale));
}
