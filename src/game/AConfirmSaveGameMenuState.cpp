// Unit 0x7F056474-0x7F0567F4: AConfirmSaveGameMenuState, which asks before saving to a slot.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/SaveGameMenuStates.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"


TClass *AConfirmSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmSaveGameMenuState(); }
TObject *AConfirmSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmSaveGameMenuState(); }
void AConfirmSaveGameMenuState::InitialiseClass() {}
void AConfirmSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmSaveGameMenuState::ms_oClass("AConfirmSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmSaveGameMenuState::CreateTObject, AConfirmSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmSaveGameMenuState::InitialiseClass, AConfirmSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmSaveGameMenuState), 4);

AConfirmSaveGameMenuState::AConfirmSaveGameMenuState()
    : m_pFile(TNULL), m_iSlot(-1), m_bUsed(TFALSE)
{
}

AConfirmSaveGameMenuState::~AConfirmSaveGameMenuState() {}

void AConfirmSaveGameMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(m_bUsed ? ALocaleString::MEMCARD_OVERWRITE_CONFIRM : ALocaleString::MEMCARD_SAVE_CONFIRM);
    const TWCHAR *pYes = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *pNo = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_oMenu.AddButton(pYes, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pNo, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmSaveGameMenuState::OnRemoval()
{
    if (m_iChosen == CHOICE_Yes) {
        ANewGameSaveMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameSaveMenuState();
        pMenu->SetSlot(m_pFile, m_iSlot);
        pMenu->Enter(MENU_NewGameSave);
    } else {
        ANewGameMenuState *pMenu = new (g_apPoolBlocks[0]) ANewGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(MENU_NewGame);
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmSaveGameMenuState::SetSlot(ASaveFile *a_pFile, TINT a_iSlot, TBOOL a_bUsed)
{
    m_pFile = a_pFile;
    m_iSlot = a_iSlot;
    m_bUsed = a_bUsed;
}
