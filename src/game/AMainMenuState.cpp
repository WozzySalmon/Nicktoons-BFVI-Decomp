// Unit 0x7F04FCFC-0x7F050228: AMainMenuState, the main menu.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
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

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");
extern APickupManager *lbl_801355B0 __asm__("lbl_801355B0");
extern APlayerManager *lbl_8013558C __asm__("lbl_8013558C");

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
    m_iUnk15C0 = 1;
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
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(55);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(26);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(27);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(28);
    const TWCHAR *pText4 = T2Locale::ms_pSingleton->GetString(29);
    const TWCHAR *pText5 = T2Locale::ms_pSingleton->GetString(30);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(pText3, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(pText4, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(pText5, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
    PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
    PlayMenuMusic();
    lbl_80135098->ResetPerDeviceButtonConfig();
    lbl_801352C8->Reset();
    lbl_801355B0->ClearCounts();
    lbl_801355B0->ClearDemolitionCounts();
    lbl_8013558C->RemoveAllPlayers();
    lbl_80135098->RemoveAllInGameControllers();
}

void AMainMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case 0: {
        AAutosaveManager::GetSingleton()->m_iCardChanged = 0;
        APreNewGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreNewGameMenuState();
        pMenu->Enter(0x20);
        break;
    }
    case 1: {
        APreLoadGameMenuState *pMenu = new (g_apPoolBlocks[0]) APreLoadGameMenuState();
        pMenu->Enter(0x28);
        break;
    }
    case 2: {
        AOptionsMenuState *pMenu = new (g_apPoolBlocks[0]) AOptionsMenuState();
        pMenu->Enter(2);
        break;
    }
    case 3: {
        AExtrasMenuState *pMenu = new (g_apPoolBlocks[0]) AExtrasMenuState();
        pMenu->Enter(3);
        break;
    }
    case 4: {
        ACreditsMenuState *pMenu = new (g_apPoolBlocks[0]) ACreditsMenuState();
        pMenu->Enter(4);
        break;
    }
    }
    ABaseMenuState::OnRemoval();
}

TBOOL AMainMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    return ABaseMenuState::OnUpdate(a_fDeltaTime);
}
