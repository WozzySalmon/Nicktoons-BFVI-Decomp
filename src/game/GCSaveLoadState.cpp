// Unit 0x7F0ACCE0-0x7F0ADAC0: GCSaveLoadState
// (include/game/GCSaveLoadState.h), the base of the memory-card jobs.
#include <new>
#include "toshi/TRenderName.h"
#include "game/ALocaleString.h"
#include "game/GCSaveLoadState.h"
#include "game/SaveLoadSKU.h"
#include "game/AGUIMenu.h"
#include "game/AButtonPromptManager.h"
#include "game/AGUIManager.h"
#include "toshi/TResetMonitor.h"
#include "toshi/T2Locale.h"
#include "toshi/TMemory.h"


TDEFINE_CLASS(GCSaveLoadState, AGameState, 0x10000, 4);

GCSaveLoadState::GCSaveLoadState() : m_iChoice(0), m_pMenu(TNULL)
{
    m_pSKU = SaveLoadSKU::ms_pSingleton;
}

GCSaveLoadState::~GCSaveLoadState()
{
    m_oPrompts.Dismiss();
    if (m_pMenu) {
        m_pMenu->RemoveSelf();
        delete m_pMenu;
    }
}

void GCSaveLoadState::ShowMessage(TINT a_iText, TINT a_iAnswer1)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_pMenu = new AGUIMenu();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetGroups(0x40);
    m_pMenu->AddText(T2Locale::ms_pSingleton->GetString(a_iText), &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_pMenu->SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_pMenu->Layout(0);
    m_pMenu->SetState(2);
    m_pMenu->LockUntilOpen(1);
}

void GCSaveLoadState::Ask2(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_iAnswer2 = a_iAnswer2;
    m_pMenu = new AGUIMenu();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetGroups(0x40);
    if (a_iTitle != -1)
        m_pMenu->AddText(T2Locale::ms_pSingleton->GetString(a_iTitle), &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_pMenu->AddText(a_wszText, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    if (a_iLabel1 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (a_iLabel2 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer2), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel2), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_pMenu->SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_pMenu->Layout(a_iSelected == m_iAnswer1 ? 0 : 1);
    m_pMenu->SetState(2);
    m_pMenu->LockUntilOpen(1);
}

void GCSaveLoadState::Ask2(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2)
{
    Ask2(T2Locale::ms_pSingleton->GetString(a_iText), a_iAnswer1, a_iAnswer2, a_iSelected, a_iTitle, a_iLabel1, a_iLabel2);
}

void GCSaveLoadState::Ask3(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_iAnswer2 = a_iAnswer2;
    m_pMenu = new AGUIMenu();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetGroups(0x40);
    if (a_iTitle != -1)
        m_pMenu->AddText(T2Locale::ms_pSingleton->GetString(a_iTitle), &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_pMenu->AddText(a_wszText, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    if (a_iLabel1 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (a_iLabel2 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer2), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel2), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (a_iLabel3 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer3), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel3), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_pMenu->SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_pMenu->Layout(a_iSelected == m_iAnswer1 ? 0 : (a_iSelected == m_iAnswer2 ? 1 : 2));
    m_pMenu->SetState(2);
    m_pMenu->LockUntilOpen(1);
}

void GCSaveLoadState::Ask3(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3)
{
    Ask3(T2Locale::ms_pSingleton->GetString(a_iText), a_iAnswer1, a_iAnswer2, a_iAnswer3, a_iSelected, a_iTitle, a_iLabel1, a_iLabel2, a_iLabel3);
}

void GCSaveLoadState::Ask4(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iAnswer4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3, TINT a_iLabel4)
{
    m_iChoice = 0;
    m_iAnswer1 = a_iAnswer1;
    m_iAnswer2 = a_iAnswer2;
    m_iAnswer3 = a_iAnswer3;
    m_iAnswer4 = a_iAnswer4;
    // The screen's size, not used.
    TFLOAT fWidth, fHeight;
    AGUIManager::ms_pSingleton->GetSafeArea()->GetDimensions(fWidth, fHeight);
    m_pMenu = new AGUIMenu();
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_pMenu);
    ShowPrompts(0);
    m_pMenu->SetGroups(0x40);
    if (a_iTitle != -1)
        m_pMenu->AddText(T2Locale::ms_pSingleton->GetString(a_iTitle), &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    m_pMenu->AddText(a_wszText, &AGUIManager::ms_pSingleton->m_pData->m_oMessageText);
    if (a_iLabel1 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel1), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (a_iLabel2 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer2), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel2), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (a_iLabel3 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer3), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel3), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    if (a_iLabel4 == -1)
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(m_iAnswer4), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    else
        m_pMenu->AddButton(T2Locale::ms_pSingleton->GetString(a_iLabel4), &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_pMenu->SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_pMenu->Layout(a_iSelected == m_iAnswer1 ? 0 : (a_iSelected == m_iAnswer2 ? 1 : (a_iSelected == m_iAnswer3 ? 2 : 3)));
    m_pMenu->SetState(2);
    m_pMenu->LockUntilOpen(1);
}

void GCSaveLoadState::Ask4(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iAnswer4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3, TINT a_iLabel4)
{
    Ask4(T2Locale::ms_pSingleton->GetString(a_iText), a_iAnswer1, a_iAnswer2, a_iAnswer3, a_iAnswer4, a_iSelected, a_iTitle, a_iLabel1, a_iLabel2, a_iLabel3, a_iLabel4);
}

GCSaveLoadState *GCSaveLoadState::Run(TFLOAT a_fDeltaTime)
{
    if (m_pMenu && m_pMenu->IsPressed() == TTRUE)
        m_iChoice = m_pMenu->GetPressed() + 1;
    return TNULL;
}

TBOOL GCSaveLoadState::IsResetPressed()
{
    return TSingleton<TResetMonitor>::ms_pSingleton->IsReset(1);
}

void GCSaveLoadState::DeleteMenu()
{
    m_oPrompts.Dismiss();
    if (m_pMenu) {
        m_pMenu->RemoveSelf();
        delete m_pMenu;
        m_pMenu = TNULL;
    }
}

void GCSaveLoadState::ShowPrompts(TINT a_iPrompts)
{
    m_oPrompts.Dismiss();
    m_oPrompts.ShowPrompts(a_iPrompts);
    m_oPrompts.SetAnchors(T2GUIATTACHMENT_BOTTOMCENTER, T2GUIATTACHMENT_BOTTOMCENTER);
    m_oPrompts.SetTransform(0.0f, -AButtonPromptManager::ms_pSingleton->m_pData->m_fBottomMargin, 0.0f);
    m_oPrompts.SetGroups(0x40);
    AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(&m_oPrompts);
}
