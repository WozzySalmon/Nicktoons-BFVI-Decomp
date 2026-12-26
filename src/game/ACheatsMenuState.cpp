// ACheatsMenuState, the menu that turns the cheats on and off, and
// CheatTrySavingState, which saves after that.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ALocaleString.h"
#include "game/AApplication.h"
#include "game/ACheatsEntryMenuState.h"
#include "game/ACheatsMenuState.h"
#include "game/PoolBlocks.h"
#include "game/SaveLoadSKU.h"
#include "game/ACheatManager.h"
#include "game/ARenderer.h"
#include "game/AGUIButton.h"
#include "game/AGUIMenuEntry.h"
#include "toshi/T2Locale.h"
#include "game/AGUIManager.h"
#include "game/AGameStateController.h"
#include "toshi/TUtil.h"


class CheatTrySavingState : public SaveLoadSKU {
    TDECLARE_CLASS();

public:
    CheatTrySavingState(ACheatsMenuState *a_pMenu);
    virtual ~CheatTrySavingState() {}

    virtual void OnRemoval();

    ACheatsMenuState *m_pMenu; // 0x2D4
};

TDEFINE_CLASS(ACheatsMenuState, ABaseMenuState, 0x10000, 4);
TDEFINE_CLASS_NORUNTIME(CheatTrySavingState, SaveLoadSKU, 0x10000, 1);

CheatTrySavingState::CheatTrySavingState(ACheatsMenuState *a_pMenu) : SaveLoadSKU(g_oTheApp.m_pSaveFile, TTRUE)
{
    m_pMenu = a_pMenu;
}

void CheatTrySavingState::OnRemoval()
{
    TBOOL bDone = TFALSE;
    switch (GetResult()) {
    case RESULT_Cancelled:
    case RESULT_CardError:
    case RESULT_NoSpace:
    case RESULT_CardUnusable:
    case RESULT_None:
    case RESULT_Done:
        bDone = TTRUE;
        break;
    }
    m_pMenu->OnSaved(bDone);
    SaveLoadSKU::OnRemoval();
}

ACheatsMenuState::ACheatsMenuState()
{
    m_iSaveState = 0;
    ClearItems();
}

ACheatsMenuState::~ACheatsMenuState() {}

void ACheatsMenuState::OnInsertion()
{
    const TWCHAR *pText0 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Cheats);
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_CheatDisabled);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_CheatEntry);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_On);
    const TWCHAR *pText4 = T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_Off);

    m_oMenu.AddText(pText0, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);

    for (TINT i = 0; i < NUM_CHEATS; i++) {
        if (ACheatManager::ms_pSingleton->IsFound(i) == 1) {
            TINT iTextId = ACheatManager::ms_pSingleton->GetText(i);
            const TWCHAR *pText = T2Locale::ms_pSingleton->GetString(iTextId);
            m_apItems[i] = m_oMenu.AddChoice(pText, TTRUE, &AGUIManager::ms_pSingleton->m_pData->m_oCheatValues, &AGUIManager::ms_pSingleton->m_pData->m_oChoiceEntry);
            m_apItems[i]->AddValue(pText3, TTRUE);
            m_apItems[i]->AddValue(pText4, TTRUE);
            TINT iValue = GetChoice(ACheatManager::ms_pSingleton->GetValue(i));
            m_apItems[i]->m_oValues.Choose(iValue);
        } else {
            AGUIButton *pItem = m_oMenu.AddButton(pText1, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
            pItem->SetEnabled(TFALSE);
        }
    }

    m_oMenu.AddButton(pText2, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(0);
    ABaseMenuState::OnInsertion();
}

void ACheatsMenuState::OnRemoval()
{
    switch (m_iChosen) {
    case CHOICE_Cheat1:
    case CHOICE_Cheat2:
    case CHOICE_Cheat3:
    case CHOICE_Cheat4:
    case CHOICE_Cheat5:
        for (TINT i = 0; i < NUM_CHEATS; i++) {
            AGUIMenuChoice *pItem = m_apItems[i];
            if (pItem) {
                TINT iOn = GetOn(pItem->m_oValues.GetChosen());
                ACheatManager::ms_pSingleton->SetValue(i, iOn);
            }
        }
        GoBack();
        break;
    case CHOICE_EnterCode: {
        ACheatsEntryMenuState *pMenu = new (g_apPoolBlocks[0]) ACheatsEntryMenuState();
        pMenu->Enter(MENU_CheatsEntry);
        break;
    }
    default:
        GoBack();
        break;
    }
    ABaseMenuState::OnRemoval();
}

void ACheatsMenuState::ClearItems()
{
    TUtil::MemClear(m_apItems, sizeof(m_apItems));
}

TINT ACheatsMenuState::GetChoice(TINT a_iOn)
{
    if (a_iOn == 1)
        return 0;
    return 1;
}

TINT ACheatsMenuState::GetOn(TINT a_iChoice)
{
    switch (a_iChoice) {
    case VALUE_On:
        return 1;
    case VALUE_Off:
        return 0;
    default:
        return 0;
    }
}

TBOOL ACheatsMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iSaveState == 1)
        return TTRUE;
    if (m_oMenu.IsPressed() == 1)
        m_iChosen = m_oMenu.GetPressed();
    if (m_iChosen > -1) {
        if (m_iChosen == CHOICE_EnterCode)
            return TTRUE;
        CheatTrySavingState *pState = new CheatTrySavingState(this);
        pState->StartSettingsSave();
        AGameStateController::ms_pSingleton->PushState(pState);
        m_iSaveState = 2;
        return TFALSE;
    }
    m_oMenuInput.Update(a_fDeltaTime);
    if (m_iNoBack == 0 && m_oMenuInput.IsJustDown(0) != 0) {
        m_oMenu.PlayBackSound();
        return TTRUE;
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void ACheatsMenuState::OnSaved(TBOOL a_bDone)
{
    if (a_bDone == TTRUE) {
        ARenderer::ms_pSingleton->m_bSkipFrame = a_bDone;
        m_iSaveState = a_bDone;
    } else {
        m_iSaveState = 0;
    }
}
