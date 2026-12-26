// Unit 0x7F03CF5C-0x7F03D404: AConfirmationState, a question with two answers.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AConfirmationState.h"
#include "game/AMenuBackground.h"
#include "game/AGUIManager.h"
#include "game/AMessageBox.h"
#include "game/AMenuIDs.h"


TClass *AConfirmationState::GetClass() const { return &ms_oClass; }
TObject *AConfirmationState::CreateTObject() { return (TObject *)new AConfirmationState(); }
TObject *AConfirmationState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmationState(); }
void AConfirmationState::InitialiseClass() {}
void AConfirmationState::DeinitialiseClass() {}
TClass AConfirmationState::ms_oClass("AConfirmationState", &ABaseMenuState::ms_oClass, AConfirmationState::CreateTObject, AConfirmationState::CreateTObjectInPlace,
                       AConfirmationState::InitialiseClass, AConfirmationState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmationState), 4);

AConfirmationState::AConfirmationState(const TWCHAR *a_pQuestion, const TWCHAR *a_pYes, const TWCHAR *a_pNo, TINT *a_pAnswer, TBOOL a_bInGame)
    : m_pAnswer(a_pAnswer), m_pQuestion(a_pQuestion), m_pYes(a_pYes), m_pNo(a_pNo), m_bInGame(a_bInGame)
{
    if (!a_bInGame)
        m_iNoBack = 1;
    *m_pAnswer = 0;
}

AConfirmationState::~AConfirmationState() {}

void AConfirmationState::OnInsertion()
{
    AMessageBox::ms_pSingleton->HideText();
    m_oMenu.LockUntilOpen(1);
    m_oMenu.AddText(m_pQuestion, &AGUIManager::ms_pSingleton->m_pData->m_oTitleText);
    m_oMenu.AddButton(m_pYes, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.AddButton(m_pNo, &AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pData->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oMenuStyle);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmationState::OnRemoval()
{
    AMessageBox::ms_pSingleton->UnhideText();
    if (m_iChosen == CHOICE_Yes) {
        *m_pAnswer = 1;
        AMessageBox::ms_pSingleton->HideText();
    } else {
        *m_pAnswer = 2;
    }
    ABaseMenuState::OnRemoval();
    AInputManager2::ms_pSingleton->m_oActiveDevice = AInputDeviceHandle();
}

void AConfirmationState::OnActivate()
{
    ABaseMenuState::OnActivate();
    TSingleton<AMenuBackground>::ms_pSingleton->ShowForState(MENU_Confirm);
    TSingleton<AMenuBackground>::ms_pSingleton->Show();
    if (!m_bInGame)
        PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
    AInputManager2::ms_pSingleton->m_oActiveDevice = m_oController;
}

void AConfirmationState::OnDeactivate()
{
    TSingleton<AMenuBackground>::ms_pSingleton->Hide();
    ABaseMenuState::OnDeactivate();
    AInputManager2::ms_pSingleton->m_oActiveDevice = AInputDeviceHandle();
}

void AConfirmationState::SetController(const AInputDeviceHandle &a_rcController)
{
    m_oController = a_rcController;
}
