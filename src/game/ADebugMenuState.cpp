// Unit 0x7F043934-0x7F043B3C: a menu state (level select, test level select, main menu).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TMemory.h"
#include "game/AGUIMenu.h"
#include "game/ABaseMenuState.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"
#include "game/MainMenuStates.h"
#include "game/ADebugMenuState.h"
#include "game/AArtistMenuState.h"
#include "game/ATestLevelSelectState.h"


void HideBackgroundPicture() __asm__("HideBackgroundPicture__Fv");

void PlayMenuMusic() __asm__("PlayMenuMusic__Fv");

ADebugMenuState::ADebugMenuState()
{
}

ADebugMenuState::~ADebugMenuState()
{
}

void ADebugMenuState::OnInsertion()
{
    m_oMenu.AddButton(TS16_LITERAL("\000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000T\000e\000s\000t\000 \000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000M\000a\000i\000n\000 \000M\000e\000n\000u\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame,
                          &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
    PlayMenuMusic();
}

void ADebugMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_TestLevelSelect:
        HideBackgroundPicture();
        (new (g_apPoolBlocks[0]) ATestLevelSelectState())->Enter(MENU_TestLevelSelect);
        break;
    case CHOICE_LevelSelect:
        HideBackgroundPicture();
        (new (g_apPoolBlocks[0]) AArtistMenuState())->Enter(MENU_Artist);
        break;
    case CHOICE_MainMenu:
        HideBackgroundPicture();
        (new (g_apPoolBlocks[0]) AMainMenuState())->Enter(MENU_Main);
        break;
    default:
        HideBackgroundPicture();
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
