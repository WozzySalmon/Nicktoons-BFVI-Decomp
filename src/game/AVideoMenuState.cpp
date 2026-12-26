// Unit 0x7F053D5C-0x7F0541A0: AVideoMenuState, the video menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ALocaleString.h"
#include "game/AMovieState.h"
#include "game/AVideoMenuState.h"
#include "toshi/T2Locale.h"
#include "game/AMusicManager.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "game/PoolBlocks.h"


TClass *AVideoMenuState::GetClass() const { return &ms_oClass; }
TObject *AVideoMenuState::CreateTObject() { return (TObject *)new AVideoMenuState(); }
TObject *AVideoMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVideoMenuState(); }
void AVideoMenuState::InitialiseClass() {}
void AVideoMenuState::DeinitialiseClass() {}
TClass AVideoMenuState::ms_oClass("AVideoMenuState", &ABaseMenuState::ms_oClass, AVideoMenuState::CreateTObject, AVideoMenuState::CreateTObjectInPlace,
                       AVideoMenuState::InitialiseClass, AVideoMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AVideoMenuState), 4);

// The movies in the menu's order.
static const TCHAR *s_aszMovies[] = { "Sponge", "Barnyard", "Avatar", "nickp1" };

AVideoMenuState::AVideoMenuState() {}

AVideoMenuState::~AVideoMenuState() {}

void AVideoMenuState::OnInsertion()
{
    T2Locale *pTexts = T2Locale::ms_pSingleton;
    const TWCHAR *pTitle = pTexts->GetString(ALocaleString::MENU_Videos);
    const TWCHAR *pText1 = pTexts->GetString(ALocaleString::MENU_Movie1);
    const TWCHAR *pText2 = pTexts->GetString(ALocaleString::MENU_Movie2);
    const TWCHAR *pText3 = pTexts->GetString(ALocaleString::MENU_Movie3);
    const TWCHAR *pText4 = pTexts->GetString(ALocaleString::MENU_Movie4);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText3, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText4, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AVideoMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Sponge:
    case CHOICE_Barnyard:
    case CHOICE_Avatar:
    case CHOICE_NickPicks: {
        TCHAR *szName = m_szMovie;
        AMusicManager::ms_pSingleton->QueuePause(1, 0.0f, 0);
        AVideoMenuState *pMenu = new (g_apPoolBlocks[0]) AVideoMenuState();
        pMenu->m_iMenuID = MENU_Video;
        TString8 strName(s_aszMovies[m_iChosen]);
        TStringManager::String8Copy(szName, strName.GetBuffer(), sizeof(m_szMovie));
        AGameStateController::ms_pSingleton->PushState(new (g_apPoolBlocks[0]) AMovieState(szName, 1, 0, pMenu));
        break;
    }
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AVideoMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    AMusicManager::ms_pSingleton->QueuePause(0, 0.0f, 0);
}
