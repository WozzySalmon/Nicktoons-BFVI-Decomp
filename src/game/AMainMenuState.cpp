// Unit 0x7F04FCFC-0x7F050228: AMainMenuState, the main menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/ACreditsMenuState.h"
#include "game/MainMenuStates.h"
#include "game/PoolBlocks.h"
#include "game/SaveGameMenuStates.h"
#include "game/AGameEventManager.h"
#include "game/AAutosaveManager.h"
#include "game/APickupManager.h"
#include "toshi/T2Locale.h"
#include "game/AInputManager2.h"
#include "game/AGUIManager.h"
#include "game/APlayerManager.h"


void PlayMenuMusic() __asm__("PlayMenuMusic__Fv");

TClass *AMainMenuState::GetClass() const { return &ms_oClass; }
TObject *AMainMenuState::CreateTObject() { return (TObject *)new AMainMenuState(); }
TObject *AMainMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AMainMenuState(); }
void AMainMenuState::InitialiseClass() {}
void AMainMenuState::DeinitialiseClass() {}
TClass AMainMenuState::ms_oClass("AMainMenuState", &ABaseMenuState::ms_oClass, AMainMenuState::CreateTObject, AMainMenuState::CreateTObjectInPlace,
                       AMainMenuState::InitialiseClass, AMainMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AMainMenuState), 4);

AMainMenuState::AMainMenuState()
{
    m_iNoBack = 1;
}

AMainMenuState::~AMainMenuState() {}

void AMainMenuState::OnActivate()
{
    ABaseMenuState::OnActivate();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
}

void AMainMenuState::OnDeactivate()
{
    ABaseMenuState::OnDeactivate();
}

void AMainMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Main_Menu);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_New_Game);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Load_Game);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Options);
    const TWCHAR *pText4 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Extras);
    const TWCHAR *pText5 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Credits);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText3, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText4, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pText5, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
    PlayMenuMusic();
    AInputManager2::ms_pSingleton->ResetPerDeviceButtonConfig();
    AGameEventManager::ms_pSingleton->Reset();
    APickupManager::ms_pSingleton->ClearCounts();
    APickupManager::ms_pSingleton->ClearDemolitionCounts();
    APlayerManager::ms_pSingleton->RemoveAllPlayers();
    AInputManager2::ms_pSingleton->RemoveAllInGameControllers();
}

void AMainMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_NewGame: {
        AAutosaveManager::GetSingleton()->m_iCardChanged = 0;
        APreNewGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        pMenu->Enter(MENU_PreNewGame);
        break;
    }
    case CHOICE_LoadGame: {
        APreLoadGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreLoadGameMenuState();
        pMenu->Enter(MENU_PreLoadGame);
        break;
    }
    case CHOICE_Options: {
        AOptionsMenuState *pMenu = new (g_apPoolBlocks[0]) AOptionsMenuState();
        pMenu->Enter(MENU_Options);
        break;
    }
    case CHOICE_Extras: {
        AExtrasMenuState *pMenu = new (g_apPoolBlocks[0]) AExtrasMenuState();
        pMenu->Enter(MENU_Extras);
        break;
    }
    case CHOICE_Credits: {
        ACreditsMenuState *pMenu = new (g_apPoolBlocks[0]) ACreditsMenuState();
        pMenu->Enter(MENU_Credits);
        break;
    }
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AMainMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
