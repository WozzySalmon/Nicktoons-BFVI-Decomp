// Unit 0x7F03CF5C-0x7F03D404: AConfirmationState, a question with two answers.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AConfirmationState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135248.h"

extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");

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
    lbl_80135248->Unk7F076694();
    m_oUnk2C.LockUntilOpen(1);
    m_oUnk2C.AddText(m_pQuestion, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(m_pYes, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(m_pNo, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AConfirmationState::OnRemoval()
{
    lbl_80135248->Unk7F0766A8();
    if (m_iUnk159C == 0) {
        *m_pAnswer = 1;
        lbl_80135248->Unk7F076694();
    } else {
        *m_pAnswer = 2;
    }
    ABaseMenuState::OnRemoval();
    lbl_80135098->m_oUnk138 = TUnk80135098Controller();
}

void AConfirmationState::OnActivate()
{
    ABaseMenuState::OnActivate();
    lbl_801351E8->Unk7F051010(0x3F);
    lbl_801351E8->Unk7F050EAC();
    if (!m_bInGame)
        Unk7F044FA8(0, 7, 0.0f, 0.0f);
    lbl_80135098->m_oUnk138 = m_oController;
}

void AConfirmationState::OnDeactivate()
{
    lbl_801351E8->Unk7F050E54();
    ABaseMenuState::OnDeactivate();
    lbl_80135098->m_oUnk138 = TUnk80135098Controller();
}

void AConfirmationState::Unk7F03D2F0(const TUnk80135098Controller &a_rcController)
{
    m_oController = a_rcController;
}
