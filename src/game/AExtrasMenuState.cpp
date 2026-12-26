// Unit 0x7F04CD1C-0x7F04D05C: AExtrasMenuState, the extras menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/ACheatsMenuState.h"
#include "game/AVideoMenuState.h"
#include "game/MainMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"

// The extras menu.

TClass *AExtrasMenuState::GetClass() const { return &ms_oClass; }
TObject *AExtrasMenuState::CreateTObject() { return (TObject *)new AExtrasMenuState(); }
TObject *AExtrasMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AExtrasMenuState(); }
void AExtrasMenuState::InitialiseClass() {}
void AExtrasMenuState::DeinitialiseClass() {}
TClass AExtrasMenuState::ms_oClass("AExtrasMenuState", &ABaseMenuState::ms_oClass, AExtrasMenuState::CreateTObject, AExtrasMenuState::CreateTObjectInPlace,
                       AExtrasMenuState::InitialiseClass, AExtrasMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AExtrasMenuState), 4);

AExtrasMenuState::AExtrasMenuState() {}

AExtrasMenuState::~AExtrasMenuState() {}

void AExtrasMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Extras);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Videos);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Cheats);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AExtrasMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Videos: {
        AVideoMenuState *pMenu = new (g_apPoolBlocks[0]) AVideoMenuState();
        pMenu->Enter(MENU_Video);
        break;
    }
    case CHOICE_Cheats: {
        ACheatsMenuState *pMenu = new (g_apPoolBlocks[0]) ACheatsMenuState();
        pMenu->Enter(MENU_Cheats);
        break;
    }
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
