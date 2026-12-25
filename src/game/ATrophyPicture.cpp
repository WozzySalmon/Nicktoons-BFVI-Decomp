// A trophy of the trophy viewer.
#include <new>
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/GUICommon.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ATrophyPicture.h"
#include "game/APlayerHud.h"
#include "game/AGUIManager.h"

TFLOAT Unk7F1E8E0C(TFLOAT a_fValue) __asm__("fn_7F1E8E0C"); // the sine

ATrophyPicture::ATrophyPicture()
    : m_uiState(STATE_Locked), m_pLocked(TNULL), m_pBack(TNULL), m_pLockedBack(TNULL), m_iTrophy(-1), m_fAngle(0.0f), m_fTime(0.0f)
{
}

ATrophyPicture::~ATrophyPicture()
{
    m_oBack.RemoveSelf();
    m_oPicture.RemoveSelf();
}

void ATrophyPicture::Init(const TCHAR *a_szLocked, const TCHAR *a_szBack, const TCHAR *a_szLockedBack, TINT a_iTrophy, TFLOAT a_fAngle)
{
    m_pLocked = T2GUITextureSectionManager::GetTextureSection(a_szLocked);
    m_pBack = T2GUITextureSectionManager::GetTextureSection(a_szBack);
    m_pLockedBack = T2GUITextureSectionManager::GetTextureSection(a_szLockedBack);
    m_iTrophy = a_iTrophy;
    m_fAngle = a_fAngle;
    AddChildTail(&m_oBack);
    AddChildTail(&m_oPicture);
}

void ATrophyPicture::SetState(TINT a_iState)
{
    m_uiState = a_iState;
    TBOOL bPicture = TFALSE;
    TBOOL bBack = TFALSE;
    TBOOL bSelected = TFALSE;
    switch (a_iState) {
    case STATE_Unlocked:
        bPicture = TTRUE;
        break;
    case STATE_Shown:
        bPicture = TTRUE;
        bBack = TTRUE;
        break;
    case STATE_SelectedLocked:
        bSelected = TTRUE;
        break;
    case STATE_SelectedUnlocked:
        bPicture = TTRUE;
        bSelected = TTRUE;
        break;
    case STATE_SelectedShown:
        bPicture = TTRUE;
        bBack = TTRUE;
        bSelected = TTRUE;
        break;
    }
    ShowPicture(bPicture);
    ShowBack(bBack);
    ShowSelected(bSelected);
    m_fTime = 0.0f;
}

void ATrophyPicture::ShowPicture(TBOOL a_bShow)
{
    if (a_bShow == TTRUE) {
        T2GUITextureSection *pSection = T2GUITextureSectionManager::GetTextureSection(APlayerHud::ms_pSingleton->GetFacePicture(m_iTrophy, 0));
        m_oPicture.SetMaterial(pSection, TFALSE);
        m_oPicture.SetDimensions(pSection->GetWidth(), pSection->GetHeight());
    } else {
        m_oPicture.SetMaterial(m_pLocked, TFALSE);
        m_oPicture.SetDimensions(m_pLocked->GetWidth(), m_pLocked->GetHeight());
    }
}

void ATrophyPicture::ShowBack(TBOOL a_bShow)
{
    if (a_bShow == TTRUE) {
        m_oBack.SetMaterial(m_pBack, TFALSE);
        m_oBack.SetDimensions(m_pBack->GetWidth(), m_pBack->GetHeight());
    } else {
        m_oBack.SetMaterial(m_pLockedBack, TFALSE);
        m_oBack.SetDimensions(m_pLockedBack->GetWidth(), m_pLockedBack->GetHeight());
    }
}

void ATrophyPicture::ShowSelected(TBOOL a_bSelected)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    if (a_bSelected == TTRUE)
        SetLook(1.0f, pData->m_fTrophySelectedScale);
    else
        SetLook(pData->m_fTrophyAlpha, pData->m_fTrophyScale);
    TFLOAT fWidth, fHeight;
    m_oPicture.GetDimensions(fWidth, fHeight);
    TFLOAT fBackWidth, fBackHeight;
    m_oBack.GetDimensions(fBackWidth, fBackHeight);
    SetDimensions(TMath::Max(fWidth, fBackWidth), TMath::Max(fHeight, fBackHeight));
}

void ATrophyPicture::SetLook(TFLOAT a_fAlpha, TFLOAT a_fScale)
{
    m_oPicture.m_oTransform.SetIdentity();
    m_oPicture.SetAlpha(a_fAlpha);
    m_oPicture.m_oTransform.Scale(a_fScale, a_fScale);
    m_oBack.m_oTransform.SetIdentity();
    m_oBack.SetAlpha(a_fAlpha);
    m_oBack.m_oTransform.Rotate(m_fAngle);
    m_oBack.m_oTransform.Scale(a_fScale, a_fScale);
}

// 1 to 1 + 2 * a_fAmount, for a sine. Its amount is a parameter: the original's
// constants have the 0.05f before the 1.0f. The name is a guess.
static inline TFLOAT Pulse(TFLOAT a_fAmount, TFLOAT a_fSine) { return a_fAmount * (a_fSine + 1.0f) + 1.0f; }

void ATrophyPicture::Tick(TFLOAT a_fDeltaTime)
{
    TFLOAT fScale;
    if (m_uiState > STATE_Shown) {
        m_fTime += a_fDeltaTime * 4.0f;
        TMath::NormaliseAngle(m_fTime);
        fScale = Pulse(0.05f, Unk7F1E8E0C(m_fTime));
        TFLOAT fX, fY;
        m_oPicture.m_oTransform.GetTranslation(fX, fY);
        m_oPicture.m_oTransform.SetIdentity();
        m_oPicture.m_oTransform.SetTranslation(fX, fY);
        m_oPicture.m_oTransform.Scale(fScale, fScale);
        m_oBack.m_oTransform.GetTranslation(fX, fY);
        m_oBack.m_oTransform.SetIdentity();
        m_oBack.m_oTransform.SetTranslation(fX, fY);
        m_oBack.m_oTransform.Rotate(m_fAngle);
        m_oBack.m_oTransform.Scale(fScale, fScale);
    }
    // DEADCODE: nothing reads the scale after this. The original still wants a
    // 1.0f here: it loads the 0.05f above later because of it.
    fScale = 1.0f;
}
