// Unit 0x7F055FDC-0x7F056474: AConfirmCreateSaveGameMenuState, which asks before a new save file is made.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "game/ALocaleString.h"
#include "game/AInGameDisableAutosaveState.h"
#include "game/SaveGameMenuStates.h"
#include "game/AApplication.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "game/AAutosaveManager.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/PoolBlocks.h"


TClass *AConfirmCreateSaveGameMenuState::GetClass() const { return &ms_oClass; }
TObject *AConfirmCreateSaveGameMenuState::CreateTObject() { return (TObject *)new AConfirmCreateSaveGameMenuState(); }
TObject *AConfirmCreateSaveGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmCreateSaveGameMenuState(); }
void AConfirmCreateSaveGameMenuState::InitialiseClass() {}
void AConfirmCreateSaveGameMenuState::DeinitialiseClass() {}
TClass AConfirmCreateSaveGameMenuState::ms_oClass("AConfirmCreateSaveGameMenuState", &ABaseMenuState::ms_oClass, AConfirmCreateSaveGameMenuState::CreateTObject, AConfirmCreateSaveGameMenuState::CreateTObjectInPlace,
                       AConfirmCreateSaveGameMenuState::InitialiseClass, AConfirmCreateSaveGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmCreateSaveGameMenuState), 4);

AConfirmCreateSaveGameMenuState::AConfirmCreateSaveGameMenuState()
    : m_pFile(TNULL)
{
}

AConfirmCreateSaveGameMenuState::~AConfirmCreateSaveGameMenuState() {}

void AConfirmCreateSaveGameMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MEMCARD_LOAD_CONFIRMCREATE);
    const TWCHAR *pYes = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Yes);
    const TWCHAR *pNo = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_No);
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_oMenu.AddButton(pYes, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(pNo, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmCreateSaveGameMenuState::OnRemoval()
{
    TINT iChoice = m_iChosen;
    switch (iChoice) {
    case CHOICE_Yes: {
        ACreateSaveGameMenuState *pMenu = new (g_apPoolBlocks[0]) ACreateSaveGameMenuState();
        pMenu->SetFile(m_pFile);
        pMenu->Enter(MENU_CreateSaveGame);
        break;
    }
    case CHOICE_No: {
        FreeSaveFile();
        TBOOL bFlag = AAutosaveManager::GetSingleton()->WasCardChanged();
        if (bFlag) {
            AInGameDisableAutosaveState *pMenu = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
            if (AAutosaveManager::GetSingleton()->m_iCardChanged == 2)
                pMenu->m_iGoBackOnLeave = 0;
            pMenu->Enter(MENU_DisableAutosave);
        } else {
            g_oTheApp.SetSlot(0);
            g_oTheApp.m_pCurrentGame->Reset();
            ASaveFileData *pData = g_oTheApp.m_pSaveFile->m_pData;
            pData->GetSlot(0).m_oGame.Reset();
            pData->GetSlot(0).m_iUsed = iChoice;
            AGameEventManager::ms_pSingleton->DoEvent(TString8("A1L1-001"), 0);
            AInGameDisableAutosaveState *pMenu = new (g_apPoolBlocks[0]) AInGameDisableAutosaveState();
            pMenu->m_iGoBackOnLeave = bFlag;
            pMenu->Enter(MENU_DisableAutosave);
        }
        break;
    }
    default:
        FreeSaveFile();
        if (!AAutosaveManager::GetSingleton()->WasCardChanged())
            GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void AConfirmCreateSaveGameMenuState::FreeSaveFile()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void AConfirmCreateSaveGameMenuState::SetFile(ASaveFile *a_pFile)
{
    m_pFile = a_pFile;
}
