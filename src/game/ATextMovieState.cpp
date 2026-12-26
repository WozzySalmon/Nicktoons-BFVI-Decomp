// Unit 0x7F043D8C-0x7F043F4C: ATextMovieState, a movie with a text over it.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ATextMovieState.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"


ATextMovieState::ATextMovieState(TINT a_iText, const TCHAR *a_szName, TINT a_iSound, TINT a_iOfLanguage, AGameState *a_pNext)
    : AMovieState(a_szName, a_iSound, a_iOfLanguage, a_pNext)
{
    SetText(a_iText);
}

ATextMovieState::~ATextMovieState()
{
    m_oText.RemoveSelf();
}

void ATextMovieState::PlayMovie(TINT a_iFlags)
{
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
    AMovieState::PlayMovie(a_iFlags | 8);
}

void ATextMovieState::SetText(TINT a_iText)
{
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oText.SetText(T2Locale::ms_pSingleton->GetString(a_iText));
    m_oText.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame);
    m_oText.SetTextStyle(&AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oText.SetEnabled(TTRUE);
    m_oText.Select();
    m_oText.SetGroups(16);
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oText.m_oTransform.SetTranslation(pData->m_fSplashTextX, -pData->m_fSplashTextY);
}
