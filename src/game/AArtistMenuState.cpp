// Original code for class AArtistMenuState: the TClass object, GetClass,
// the functions the TClass is built from, the destructor and the menu
// insertion/removal handlers.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AMenuIDs.h"
#include "game/ABaseMenuState.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"
#include "game/AAct1MenuState.h"
#include "game/AAct2MenuState.h"
#include "game/AAct3MenuState.h"
#include "game/AArtistMenuState.h"
#include "game/ABonus1MenuState.h"
#include "game/ABonus2MenuState.h"


TClass *AArtistMenuState::GetClass() const { return &ms_oClass; }
TObject *AArtistMenuState::CreateTObject() { return (TObject *)new AArtistMenuState(); }
TObject *AArtistMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AArtistMenuState(); }
void AArtistMenuState::InitialiseClass() {}
void AArtistMenuState::DeinitialiseClass() {}
TClass AArtistMenuState::ms_oClass("AArtistMenuState", &ABaseMenuState::ms_oClass, AArtistMenuState::CreateTObject, AArtistMenuState::CreateTObjectInPlace,
                       AArtistMenuState::InitialiseClass, AArtistMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AArtistMenuState), 4);

AArtistMenuState::AArtistMenuState() {}

AArtistMenuState::~AArtistMenuState() {}

void AArtistMenuState::OnInsertion()
{
    m_oMenu.AddText(TS16_LITERAL("\000L\000e\000v\000e\000l\000 \000S\000e\000l\000e\000c\000t\000"), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\000c\000t\000 \0001\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\000c\000t\000 \0002\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000A\000c\000t\000 \0003\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \0001\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(TS16_LITERAL("\000B\000o\000n\000u\000s\000 \0002\000"), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void AArtistMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Act1: {
        TINT iId = MENU_Act1;
        if (GetMenuID() == MENU_PauseCheats)
            iId = MENU_PauseAct1;
        AAct1MenuState *pState = new (g_apPoolBlocks[0]) AAct1MenuState();
        pState->Enter(iId);
        break;
    }
    case CHOICE_Act2: {
        TINT iId = MENU_Act2;
        if (GetMenuID() == MENU_PauseCheats)
            iId = MENU_PauseAct2;
        AAct2MenuState *pState = new (g_apPoolBlocks[0]) AAct2MenuState();
        pState->Enter(iId);
        break;
    }
    case CHOICE_Act3: {
        TINT iId = MENU_Act3;
        if (GetMenuID() == MENU_PauseCheats)
            iId = MENU_PauseAct3;
        AAct3MenuState *pState = new (g_apPoolBlocks[0]) AAct3MenuState();
        pState->Enter(iId);
        break;
    }
    case CHOICE_Bonus1: {
        TINT iId = MENU_Bonus1;
        if (GetMenuID() == MENU_PauseCheats)
            iId = MENU_PauseBonus1;
        ABonus1MenuState *pState = new (g_apPoolBlocks[0]) ABonus1MenuState();
        pState->Enter(iId);
        break;
    }
    case CHOICE_Bonus2: {
        TINT iId = MENU_Bonus2;
        if (GetMenuID() == MENU_PauseCheats)
            iId = MENU_PauseBonus2;
        ABonus2MenuState *pState = new (g_apPoolBlocks[0]) ABonus2MenuState();
        pState->Enter(iId);
        break;
    }
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
