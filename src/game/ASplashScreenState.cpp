// Unit 0x7F051D5C-0x7F0522A0: ASplashScreenState, "press start" and then the
// main menu or, if nobody does, a movie.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/AInputMap.h"
#include "game/ALocaleString.h"
#include "game/ASplashScreenState.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/ATextMovieState.h"
#include "game/AMenuBackground.h"
#include "game/AGUIButton.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/AMenuIDs.h"


void ShowBackgroundPicture(const TCHAR *a_szName, TINT a_iInBackground) __asm__("ShowBackgroundPicture__FPCci");
void HideBackgroundPicture() __asm__("HideBackgroundPicture__Fv");
void PlayMenuMusic() __asm__("PlayMenuMusic__Fv");

TClass *ASplashScreenState::GetClass() const { return &ms_oClass; }
TObject *ASplashScreenState::CreateTObject() { return (TObject *)new ASplashScreenState(); }
TObject *ASplashScreenState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASplashScreenState(); }
void ASplashScreenState::InitialiseClass() {}
void ASplashScreenState::DeinitialiseClass() {}
TClass ASplashScreenState::ms_oClass("ASplashScreenState", &ABaseMenuState::ms_oClass, ASplashScreenState::CreateTObject, ASplashScreenState::CreateTObjectInPlace,
                       ASplashScreenState::InitialiseClass, ASplashScreenState::DeinitialiseClass, 0x10000,
                       sizeof(ASplashScreenState), 4);

ASplashScreenState::ASplashScreenState()
    : m_iNext(Next_None), m_fTime(0.0f)
{
    m_oMenu.Hide();
}

void ASplashScreenState::OnInsertion()
{
    TString8 strBackground("bkg_NBFVI_HASALPHA_ENG");
    ShowBackgroundPicture(strBackground.GetBuffer(), 0);
    AGUIManagerData *pData = AGUIManager::ms_pSingleton->m_pData;
    m_oText.SetText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Press_Start));
    m_oText.SetStyle(&AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame);
    m_oText.SetTextStyle(&AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oText.SetEnabled(TTRUE);
    m_oText.Select();
    m_oText.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oText.m_oTransform.SetTranslation(pData->m_fSplashTextX, -pData->m_fSplashTextY);
    ABaseMenuState::OnInsertion();
    PlaceButtonPrompts(13, 7, 0.0f, 0.0f);
    PlayMenuMusic();
}

void ASplashScreenState::OnRemoval()
{
    HideBackgroundPicture();
    if (m_iNext == Next_MainMenu) {
        AMainMenuState *pMenu = new (g_apPoolBlocks[0]) AMainMenuState();
        pMenu->Enter(MENU_Main);
    } else {
        AMusicManager::ms_pSingleton->StopAll();
        ATextMovieState *pMovie = new (g_apPoolBlocks[0]) ATextMovieState(ALocaleString::MENU_DEMO, "NT06_attractloop", 1, 0, new (g_apPoolBlocks[0]) ASplashScreenState());
        pMovie->m_bAnyButton = 1;
        AGameStateController::ms_pSingleton->PushState(pMovie);
    }
    ABaseMenuState::OnRemoval();
}

TBOOL ASplashScreenState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (m_fTime >= 20.0f) {
        m_iNext = Next_Movie;
        return TTRUE;
    }
    if ((m_oText.m_iState == AGUIButton::STATE_Pressed) == TTRUE) {
        m_iNext = Next_MainMenu;
        return TTRUE;
    }
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}

void ASplashScreenState::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    m_oText.RemoveSelf();
    ABaseMenuState::OnDeactivate();
}

void ASplashScreenState::OnActivate()
{
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oText);
    ABaseMenuState::OnActivate();
    AInputManager2::ms_pSingleton->SetContext(AInputMap::CONTEXT_SplashScreen);
    PlaceButtonPrompts(13, 7, 0.0f, 0.0f);
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_SplashScreen);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
}
