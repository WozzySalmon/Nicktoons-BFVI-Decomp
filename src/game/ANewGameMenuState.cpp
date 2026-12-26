// Unit 0x7F057188-0x7F057594: ANewGameMenuState, which picks the slot for a new game.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ALocaleString.h"
#include "game/SaveGameMenuStates.h"
#include "game/ASaveFile.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"


TClass *ANewGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ANewGameMenuState::CreateTObject() { return (TObject *)new ANewGameMenuState(); }
TObject *ANewGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANewGameMenuState(); }
void ANewGameMenuState::InitialiseClass() {}
void ANewGameMenuState::DeinitialiseClass() {}
TClass ANewGameMenuState::ms_oClass("ANewGameMenuState", &ABaseMenuState::ms_oClass, ANewGameMenuState::CreateTObject, ANewGameMenuState::CreateTObjectInPlace,
                       ANewGameMenuState::InitialiseClass, ANewGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ANewGameMenuState), 4);

ANewGameMenuState::ANewGameMenuState()
    : m_pFile(TNULL)
{
}

ANewGameMenuState::~ANewGameMenuState() {}

void ANewGameMenuState::OnInsertion()
{
    TINT iFirstFree = -1;
    m_oMenu.AddText(T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Choose_A_Save_Slot), &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    for (TINT i = 0; i < 3; i++) {
        ASaveSlot &rSlot = m_pFile->m_pData->GetSlot(i);
        m_oMenu.AddSaveSlot(i + 1, &rSlot, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GameSlot_New_Game), TTRUE);
        if (rSlot.m_iUsed == 0 && iFirstFree == -1)
            iFirstFree = i;
    }
    if (iFirstFree == -1)
        iFirstFree = 0;
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(iFirstFree);
    ABaseMenuState::OnInsertion();
}

void ANewGameMenuState::PickSlot(TINT a_iSlot)
{
    if (m_pFile->m_pData->GetSlot(a_iSlot).m_iUsed) {
        AConfirmSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        pMenu->SetSlot(m_pFile, a_iSlot, TTRUE);
        pMenu->Enter(MENU_ConfirmSaveGame);
    } else {
        AConfirmSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) AConfirmSaveGameMenuState();
        pMenu->SetSlot(m_pFile, a_iSlot, TFALSE);
        pMenu->Enter(MENU_ConfirmSaveGame);
    }
}

void ANewGameMenuState::OnRemoval()
{
    if (m_iChosen >= 0 && m_iChosen < 3) {
        PickSlot(m_iChosen);
    } else {
        delete m_pFile;
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            GoBack();
    }
    ABaseMenuState::OnRemoval();
}

void ANewGameMenuState::SetFile(ASaveFile *a_pFile)
{
    m_pFile = a_pFile;
}
