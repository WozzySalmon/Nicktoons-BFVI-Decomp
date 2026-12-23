#include <new>
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "game/T2GUIFont.h"
#include "game/TUnk7F079B34.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk80135224.h"

extern T2GUIFont *lbl_8013521C;

TUnk7F079B34::TUnk7F079B34()
    : m_bFlash(TFALSE), m_fFlashTime(0.0f), m_fAngle(0.0f), m_bCreated(TFALSE), m_pFont(lbl_8013521C)
{
}

TUnk7F079B34::~TUnk7F079B34()
{
}

void TUnk7F079B34::Init()
{
    if (m_bCreated)
        return;
    m_bCreated = TTRUE;
    m_oPicture.Unk7F18DCA0(T2GUITextureSectionManager::GetTextureSection("BonusTimer"), TTRUE);
    AddChildTail(&m_oPicture);
    TFLOAT fWidth, fHeight;
    m_oPicture.GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    m_oSpiral.Unk7F18DCA0(T2GUITextureSectionManager::GetTextureSection("BonusSpiral"), TTRUE);
    m_oSpiral.SetAnchors(4, 4);
    AddChildTail(&m_oSpiral);
    SetTime(0.0f);
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TFLOAT fScale = pData->m_fUnk970;
    m_oText.SetFont(m_pFont, 0.0f);
    m_oText.SetText(m_wszTime);
    m_oText.SetAnchors(4, 4);
    m_oText.SetScale(fScale);
    m_oText.SetAlign(0);
    m_oText.SetHeight(m_pFont->GetLineHeight() * fScale);
    m_oText.GetTransform().SetTranslation(pData->m_vUnk974.x, pData->m_vUnk974.y);
    AddChildTail(&m_oText);
}

void TUnk7F079B34::Deinit()
{
    if (m_bCreated) {
        m_bCreated = TFALSE;
        m_oText.RemoveSelf();
        m_oPicture.RemoveSelf();
        m_oSpiral.RemoveSelf();
    }
}

void TUnk7F079B34::Update(TFLOAT a_fTime, TBOOL a_bCountsDown, TFLOAT a_fDeltaTime, TFLOAT a_fLowTime)
{
    SetTime(a_fTime);
    TBOOL bLow = TFALSE;
    if (!a_bCountsDown)
        bLow = a_fTime >= a_fLowTime;
    else if (a_fTime <= a_fLowTime)
        bLow = TTRUE;
    TUnk80135224Data *pData = TUnk80135224::ms_pSingleton->m_pUnk58;
    TUINT32 uiColour = PackColour(pData->m_afUnk97C[0], pData->m_afUnk97C[1], pData->m_afUnk97C[2], 1.0f);
    if (bLow) {
        if (m_bFlash)
            uiColour = PackColour(pData->m_afUnk988[0], pData->m_afUnk988[1], pData->m_afUnk988[2], 1.0f);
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

void TUnk7F079B34::SetTime(TFLOAT a_fTime)
{
    // The format is "%d" in 16-bit characters (this compiler's L"" has 32-bit ones).
    TINT iTime = TMath::CeilToInt(a_fTime);
    iTime = TMath::Max(iTime, 0);
    TStringManager::String16Format(m_wszTime, 4, (const TWCHAR *)"\0%\0d\0", iTime);
    m_oText.SetWidth(m_pFont->GetTextWidth(m_wszTime, TUnk80135224::ms_pSingleton->m_pUnk58->m_fUnk970));
}
