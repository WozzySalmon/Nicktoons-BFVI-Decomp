// Unit 0x7F03CF5C-0x7F03D404: AConfirmationState, a question with two answers.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/AConfirmationState.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk80135224.h"

class TUnk7F1353C8Global {
public:
    void Unk7F076694() __asm__("fn_7F076694");
    void Unk7F0766A8() __asm__("fn_7F0766A8");
};

extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F1353C8Global *lbl_80135248 __asm__("lbl_80135248");

TClass *AConfirmationState::GetClass() const { return &ms_oClass; }
TObject *AConfirmationState::CreateTObject() { return (TObject *)new AConfirmationState(); }
TObject *AConfirmationState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AConfirmationState(); }
void AConfirmationState::InitialiseClass() {}
void AConfirmationState::DeinitialiseClass() {}
TClass AConfirmationState::ms_oClass("AConfirmationState", &ABaseMenuState::ms_oClass, AConfirmationState::CreateTObject, AConfirmationState::CreateTObjectInPlace,
                       AConfirmationState::InitialiseClass, AConfirmationState::DeinitialiseClass, 0x10000,
                       sizeof(AConfirmationState), 4);

AConfirmationState::AConfirmationState(void *a_pQuestion, void *a_pYes, void *a_pNo, TINT *a_pAnswer, TBOOL a_bInGame)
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
    m_oUnk2C.Unk7F06C0E4(1);
    m_oUnk2C.Unk7F06BA6C(m_pQuestion, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(m_pYes, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(m_pNo, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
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

void AConfirmationState::Unk7F03D2F0(const TUnk80135098::TUnk138 &a_rcController)
{
    m_oController = a_rcController;
}
