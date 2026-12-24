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

class ATestLevelSelectState : public ABaseMenuState {
public:
    ATestLevelSelectState() __asm__("__21ATestLevelSelectState");
};

class AArtistMenuState : public ABaseMenuState {
public:
    AArtistMenuState() __asm__("__16AArtistMenuState");
};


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
    m_oMenu.AddButton(TS16_LITERAL("\000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000T\000e\000s\000t\000 \000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000M\000a\000i\000n\000 \000M\000e\000n\000u\000"), &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame,
                          &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame,
                          &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
    PlayMenuMusic();
}

void ADebugMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case 1:
        HideBackgroundPicture();
        (new (g_apPoolBlocks[0]) ATestLevelSelectState())->Enter(0x1d);
        break;
    case 0:
        HideBackgroundPicture();
        (new (g_apPoolBlocks[0]) AArtistMenuState())->Enter(0x1c);
        break;
    case 2:
        HideBackgroundPicture();
        (new (g_apPoolBlocks[0]) AMainMenuState())->Enter(0);
        break;
    default:
        HideBackgroundPicture();
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
