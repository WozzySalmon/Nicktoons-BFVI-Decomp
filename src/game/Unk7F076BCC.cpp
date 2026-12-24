// A player's part of the display.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/APlayerEntity.h"
#include "game/GUICommon.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F0665A4.h"
#include "game/TUnk7F076BCC.h"
#include "game/TUnk7F077878.h"
#include "game/TUnk7F10E30CEntry.h"
#include "game/AGUIManager.h"

extern const TFLOAT g_fHalfPi __asm__("lbl_80136CB0");

// The angle of the text for a dead player.
static TFLOAT s_fTextAngle __asm__("lbl_80136228") = g_fHalfPi * -0.3f;

TUnk7F076BCC::TUnk7F076BCC()
    : m_iCharacter(-1), m_pPlayer(TNULL), m_iHealth(-1), m_iNumber(-1), m_bHurt(TFALSE), m_bHealthLow(TFALSE)
{
    m_oFace.CreateBuffers(4);
    m_oBack.CreateBuffers(4);
}

TUnk7F076BCC::~TUnk7F076BCC()
{
    m_oText.RemoveSelf();
    m_oDead.RemoveSelf();
    m_oFace.RemoveSelf();
    m_oBack.RemoveSelf();
    m_oNumber.RemoveSelf();
}

void TUnk7F076BCC::Init()
{
    TUnk7F077878 *pDisplay = lbl_8013524C;
    const TUnk7F077878Data *pData = pDisplay->m_pData;
    const TUnk7F0676F4 &rScaling = pDisplay->GetFaceScaling();
    m_oFace.m_oTransform.Scale(pData->m_oFaceScaling.m_fScale, pData->m_oFaceScaling.m_fScale);
    m_oFace.StartScaling(rScaling, &m_oFace);
    m_oFace.SetAnimated(TTRUE);
    m_oFace.SetFlag158(1, TTRUE);
    m_oFace.SetFlag158(4, TTRUE);
    m_oFace.SetAnchors(4, 4);
    m_oBack.SetAnimated(TTRUE);
    m_oBack.SetFlag158(1, TTRUE);
    m_oNumber.Init();
    AddChildTail(&m_oNumber);
    m_oDead.AddSection(T2GUITextureSectionManager::GetTextureSection(pDisplay->GetDeadPicture(1)));
    m_oDead.AddSection(T2GUITextureSectionManager::GetTextureSection(pDisplay->GetDeadPicture(2)));
    m_oDead.AddSection(T2GUITextureSectionManager::GetTextureSection(pDisplay->GetDeadPicture(3)));
    m_oDead.SetDelay(pDisplay->GetDeadDelay());
    InitText();
    SetBackPicture(pDisplay->GetBackPicture());
    AddChildTail(&m_oBack);
    m_oBack.AddChildTail(&m_oFace);
}

void TUnk7F076BCC::UpdateLayout()
{
    TUnk7F077878 *pDisplay = lbl_8013524C;
    TINT iPanel = pDisplay->GetPanel(m_pPlayer);
    TINT iAnchor = pDisplay->GetPanelAnchor(iPanel);
    m_oBack.SetAnchors(iAnchor, iAnchor);
    TINT iNumberAnchor = pDisplay->GetContentAnchor(iPanel);
    m_oNumber.SetAnchors(iNumberAnchor, iNumberAnchor);
    if (iAnchor == 2) {
        if (!IsPictureMirrored(&m_oFace))
            MirrorPicture(&m_oFace);
        if (!IsPictureMirrored(&m_oBack))
            MirrorPicture(&m_oBack);
        m_oNumber.Mirror();
    }
    TFLOAT fFaceWidth, fFaceHeight;
    m_oFace.GetDimensions(fFaceWidth, fFaceHeight);
    TFLOAT fBackWidth, fBackHeight;
    m_oBack.GetDimensions(fBackWidth, fBackHeight);
    TFLOAT fNumberWidth, fNumberHeight;
    m_oNumber.GetDimensions(fNumberWidth, fNumberHeight);
    TFLOAT fWidth = TMath::Max(fBackWidth, fNumberWidth);
    TFLOAT fHeight = TMath::Max(fBackHeight, fNumberHeight);
    SetDimensions(fWidth, fHeight);
}

void TUnk7F076BCC::ShowState(TINT a_iState)
{
    TUnk7F077878 *pDisplay = lbl_8013524C;
    if (m_pPlayer->m_fInvulnerableTime <= 0.0f && !IsHealthLow())
        m_oBack.SetColour(pDisplay->GetColour(a_iState));
    if (a_iState != STATE_Dead) {
        m_oDead.RemoveSelf();
        m_oBack.AddChildTail(&m_oFace);
        T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(pDisplay->GetFacePicture(m_iCharacter, a_iState));
        TFLOAT fHalfWidth = pSection->GetWidth() * 0.5f;
        TFLOAT fHalfHeight = pSection->GetHeight() * 0.5f;
        TUnk7F0701C0 &rFace = m_oFace;
        rFace.SetMaterial(pSection->m_pMaterial);
        TVector2 *pPoints = rFace.GetPoints();
        pPoints[0].Set(-fHalfWidth, -fHalfHeight);
        pPoints[1].Set(fHalfWidth, -fHalfHeight);
        pPoints[2].Set(-fHalfWidth, fHalfHeight);
        pPoints[3].Set(fHalfWidth, fHalfHeight);
        TVector2 *pUVs = rFace.m_pUVs;
        pUVs[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
        pUVs[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
        pUVs[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
        pUVs[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
        rFace.m_bHasDimensions = TFALSE;
        m_oText.RemoveSelf();
        AddChildTail(&m_oNumber);
        AddChildTail(&m_oBack);
        m_oBack.AddChildTail(&m_oFace);
        SetElementScale(&m_oFace, 0.0f);
        m_oFace.ResetScaling();
        m_oFace.PlayScaling(TTRUE);
    } else {
        m_oFace.RemoveSelf();
        m_oBack.AddChildTail(&m_oDead);
        m_oBack.AddChildTail(&m_oText);
        m_oNumber.RemoveSelf();
    }
}

void TUnk7F076BCC::Tick(TFLOAT a_fDeltaTime)
{
    if (!m_pPlayer) {
        m_iCharacter = -1;
        return;
    }
    TINT iCharacter = GetCharacter();
    if (iCharacter == -1) {
        m_iCharacter = iCharacter;
        return;
    }
    if (iCharacter != m_iCharacter) {
        ResetFades();
        m_iCharacter = iCharacter;
        ShowState(GetState());
    }
    UpdateHealth();
    UpdateNumber();
    UpdateLayout();
    T2GUIElement::Tick(a_fDeltaTime);
}

TINT TUnk7F076BCC::GetState()
{
    const TUnk7F077878Data *pData = lbl_8013524C->m_pData;
    TINT iHealth = m_pPlayer->m_iUnk18;
    if (iHealth >= pData->m_aiHealths[0])
        return STATE_Happy;
    if (iHealth >= pData->m_aiHealths[1])
        return STATE_Hurt1;
    if (iHealth >= pData->m_aiHealths[2])
        return STATE_Hurt2;
    if (iHealth > 0)
        return STATE_Hurt3;
    return STATE_Dead;
}

TINT TUnk7F076BCC::GetCharacter()
{
    if (m_pPlayer && m_pPlayer->m_pPlayer)
        return m_pPlayer->m_pPlayer->GetCharacter();
    return -1;
}

void TUnk7F076BCC::UpdateHealth()
{
    if (m_pPlayer->m_iUnk18 != m_iHealth) {
        m_iHealth = m_pPlayer->m_iUnk18;
        ShowState(GetState());
        ResetFades();
    }

    TUnk7F077878 *pDisplay = lbl_8013524C;
    TBOOL bHurt = m_pPlayer->m_fInvulnerableTime > 0.0f;
    if (m_bHurt != bHurt) {
        m_bHurt = bHurt;
        if (bHurt == TTRUE) {
            pDisplay->AddFlash(&m_oBack, TUnk7F077878::FLASH_Hurt);
            ResetFades();
        } else {
            pDisplay->RemoveFlash(&m_oBack, TUnk7F077878::FLASH_Hurt);
            ShowState(GetState());
        }
    }

    TBOOL bHealthLow = IsHealthLow();
    if (m_bHealthLow != bHealthLow) {
        m_bHealthLow = bHealthLow;
        if (bHealthLow == TTRUE) {
            pDisplay->AddFlash(&m_oBack, TUnk7F077878::FLASH_HealthLow);
            ResetFades();
        } else {
            pDisplay->RemoveFlash(&m_oBack, TUnk7F077878::FLASH_HealthLow);
            ResetFades();
        }
    }
}

void TUnk7F076BCC::UpdateNumber()
{
    TINT iNumber = m_pPlayer->m_pPlayer->GetNumSpecials();
    if (iNumber != m_iNumber) {
        m_iNumber = iNumber;
        m_oNumber.SetNumber(iNumber);
    }
}

void TUnk7F076BCC::ResetFades()
{
    m_oFace.SetAlpha(1.0f);
    m_oFace.ResetFade();
    m_oFace.PlayFade(TFALSE);
    m_oBack.SetAlpha(1.0f);
    m_oBack.ResetFade();
    m_oBack.PlayFade(TFALSE);
    m_oNumber.ResetFades();
}

void TUnk7F076BCC::InitText()
{
    m_oText.ShowText(T2Locale::ms_pSingleton->GetString(0x5D), TTRUE);
    m_oText.m_oTransform.Rotate(s_fTextAngle);
    const TUnk7F071B74Style *pStyle = &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk64;
    m_oText.SetStyle(pStyle);
    SetElementRGB(&m_oText, pStyle->m_afColour[0], pStyle->m_afColour[1], pStyle->m_afColour[2]);
}

void TUnk7F076BCC::SetBackPicture(const TCHAR *a_szPicture)
{
    T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(a_szPicture);
    TFLOAT fHalfWidth = pSection->GetWidth() * 0.5f;
    TFLOAT fHalfHeight = pSection->GetHeight() * 0.5f;
    TUnk7F0701C0 &rBack = m_oBack;
    rBack.SetMaterial(pSection->m_pMaterial);
    TVector2 *pPoints = rBack.GetPoints();
    pPoints[0].Set(-fHalfWidth, -fHalfHeight);
    pPoints[1].Set(fHalfWidth, -fHalfHeight);
    pPoints[2].Set(-fHalfWidth, fHalfHeight);
    pPoints[3].Set(fHalfWidth, fHalfHeight);
    TVector2 *pUVs = rBack.m_pUVs;
    pUVs[0].Set(pSection->m_afUV[0], pSection->m_afUV[1]);
    pUVs[1].Set(pSection->m_afUV[2], pSection->m_afUV[3]);
    pUVs[2].Set(pSection->m_afUV[6], pSection->m_afUV[7]);
    pUVs[3].Set(pSection->m_afUV[4], pSection->m_afUV[5]);
    rBack.m_bHasDimensions = TFALSE;
}

void TUnk7F076BCC::SetHighlighted(TBOOL a_bHighlighted)
{
    TUnk7F077878 *pDisplay = lbl_8013524C;
    if (a_bHighlighted == TTRUE)
        SetBackPicture(pDisplay->GetHighlightedPicture());
    else
        SetBackPicture(pDisplay->GetBackPicture());
    m_oNumber.m_oExtra2.SetVisible(a_bHighlighted);
}

TBOOL TUnk7F076BCC::IsHealthLow()
{
    const TUnk7F077878Data *pData = lbl_8013524C->m_pData;
    TINT iHealth = m_pPlayer->m_iUnk18;
    return iHealth > 0 && iHealth < pData->m_aiHealths[2];
}

// A removed function; only its number is left.
static TSTRIPPED TFLOAT TUnk7F076BCC_Stripped() { return -1.0f; }
