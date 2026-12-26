// Unit 0x7F05877C-0x7F058C0C: ALoadGameMenuState, which picks the game to load.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "toshi/TUtil.h"
#include "game/ALocaleString.h"
#include "game/SaveGameMenuStates.h"
#include "game/AApplication.h"
#include "game/AGUISaveSlot.h"
#include "game/AGameEventManager.h"
#include "game/ASaveFile.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"


TClass *ALoadGameMenuState::GetClass() const { return &ms_oClass; }
TObject *ALoadGameMenuState::CreateTObject() { return (TObject *)new ALoadGameMenuState(); }
TObject *ALoadGameMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ALoadGameMenuState(); }
void ALoadGameMenuState::InitialiseClass() {}
void ALoadGameMenuState::DeinitialiseClass() {}
TClass ALoadGameMenuState::ms_oClass("ALoadGameMenuState", &ABaseMenuState::ms_oClass, ALoadGameMenuState::CreateTObject, ALoadGameMenuState::CreateTObjectInPlace,
                       ALoadGameMenuState::InitialiseClass, ALoadGameMenuState::DeinitialiseClass, 0x10000,
                       sizeof(ALoadGameMenuState), 4);

ALoadGameMenuState::ALoadGameMenuState()
    : m_pFile(TNULL)
{
}

ALoadGameMenuState::~ALoadGameMenuState() {}

void ALoadGameMenuState::OnInsertion()
{
    const TWCHAR *pTitle = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Choose_A_Saved_Game);
    T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Save); // not used
    m_oMenu.AddText(pTitle, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    TINT iNumSlots = 3;
    for (TINT i = 0; i < iNumSlots; i++) {
        ASaveSlot &rSlot = m_pFile->m_pData->GetSlot(i);
        AGUISaveSlot *pItem = m_oMenu.AddSaveSlot(i + 1, &rSlot, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_GameSlot_Empty), TFALSE);
        pItem->SetEnabled(rSlot.m_iUsed);
    }
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ALoadGameMenuState::SetFile(ASaveFile *a_pFile)
{
    m_pFile = a_pFile;
}

void ALoadGameMenuState::LoadSlot(TINT a_iSlot)
{
    // The file in memory becomes this one, but keeps its settings.
    AGameSettings oSettings = g_oTheApp.m_pSaveFile->m_pData->m_oSettings;
    g_oTheApp.m_pSaveFile->CopyFrom(m_pFile);
    g_oTheApp.m_pSaveFile->m_pData->m_oSettings = oSettings;
    TUtil::MemCopy(g_oTheApp.m_pCurrentGame, &m_pFile->m_pData->GetSlot(a_iSlot).m_oGame, sizeof(ASavedGame));
    g_oTheApp.SetSlot(a_iSlot);
    FreeSaveFile();
    AGameEventManager::ms_pSingleton->ContinueGame();
}

void ALoadGameMenuState::FreeSaveFile()
{
    delete m_pFile;
    m_pFile = TNULL;
}

void ALoadGameMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case 0:
        LoadSlot(0);
        break;
    case 1:
        LoadSlot(1);
        break;
    case 2:
        LoadSlot(2);
        break;
    default:
        FreeSaveFile();
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}
