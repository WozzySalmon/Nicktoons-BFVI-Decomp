// Unit 0x7F03CF5C-0x7F03D404: AConfirmationState, a question with two answers.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AConfirmationState.h"
#include "game/AMenuBackground.h"
#include "game/AGUIManager.h"
#include "game/AMessageBox.h"

extern AInputManager2 *lbl_80135098 __asm__("lbl_80135098");
extern AMenuBackground *lbl_801351E8 __asm__("lbl_801351E8");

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
        m_iUnk15C0 = 1;
    *m_pAnswer = 0;
}

AConfirmationState::~AConfirmationState() {}

void AConfirmationState::OnInsertion()
{
    lbl_80135248->HideText();
    m_oMenu.LockUntilOpen(1);
    m_oMenu.AddText(m_pQuestion, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oMenu.AddButton(m_pYes, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.AddButton(m_pNo, &AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonText);
    m_oMenu.SetStyles(&AGUIManager::ms_pSingleton->m_pUnk58->m_oMenuFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oMenu.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmationState::OnRemoval()
{
    lbl_80135248->UnhideText();
    if (m_iChosen == 0) {
        *m_pAnswer = 1;
        lbl_80135248->HideText();
    } else {
        *m_pAnswer = 2;
    }
    ABaseMenuState::OnRemoval();
    lbl_80135098->m_oActiveDevice = AInputDeviceHandle();
}

void AConfirmationState::OnActivate()
{
    ABaseMenuState::OnActivate();
    lbl_801351E8->ShowForState(0x3F);
    lbl_801351E8->Show();
    if (!m_bInGame)
        PlaceButtonPrompts(0, 7, 0.0f, 0.0f);
    lbl_80135098->m_oActiveDevice = m_oController;
}

void AConfirmationState::OnDeactivate()
{
    lbl_801351E8->Hide();
    ABaseMenuState::OnDeactivate();
    lbl_80135098->m_oActiveDevice = AInputDeviceHandle();
}

void AConfirmationState::SetController(const AInputDeviceHandle &a_rcController)
{
    m_oController = a_rcController;
}
