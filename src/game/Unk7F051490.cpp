// Unit 0x7F051490-0x7F05185C: AReturnToBaseCampState, asks before going back to the base camp.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TObject.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk7F004000.h"
#include "game/TUnk7F05023C.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk7F0A7C60.h"
#include "game/TUnk7F18EC00.h"
#include "game/TUnk80135098.h"
#include "game/TUnk80135224.h"
#include "game/TUnkStateMgr.h"

// Asks before going back to the base camp.
class AReturnToBaseCampState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    AReturnToBaseCampState();
    virtual ~AReturnToBaseCampState();

    virtual void OnInsertion();
    virtual void OnRemoval();
};

extern TUnk7F18EC00 *lbl_80135774 __asm__("lbl_80135774");
extern TUnk80135224 *lbl_80135224 __asm__("lbl_80135224");
extern TUnkStateMgr *lbl_801351C8 __asm__("lbl_801351C8");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F05023C *lbl_801351E8 __asm__("lbl_801351E8");
extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");

TClass *AReturnToBaseCampState::GetClass() const { return &ms_oClass; }
TObject *AReturnToBaseCampState::CreateTObject() { return (TObject *)new AReturnToBaseCampState(); }
TObject *AReturnToBaseCampState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AReturnToBaseCampState(); }
void AReturnToBaseCampState::InitialiseClass() {}
void AReturnToBaseCampState::DeinitialiseClass() {}
TClass AReturnToBaseCampState::ms_oClass("AReturnToBaseCampState", &ABaseMenuState::ms_oClass, AReturnToBaseCampState::CreateTObject, AReturnToBaseCampState::CreateTObjectInPlace,
                       AReturnToBaseCampState::InitialiseClass, AReturnToBaseCampState::DeinitialiseClass, 0x10000,
                       sizeof(AReturnToBaseCampState), 4);

AReturnToBaseCampState::AReturnToBaseCampState() {}

AReturnToBaseCampState::~AReturnToBaseCampState() {}

void AReturnToBaseCampState::OnInsertion()
{
    const void *pTitle = lbl_80135774->Unk7F18ECE0(0x28);
    const void *pText1 = lbl_80135774->Unk7F18ECE0(0x31);
    const void *pText2 = lbl_80135774->Unk7F18ECE0(0x32);
    m_oUnk2C.Unk7F06BA6C(pTitle, &lbl_80135224->m_pUnk58->m_aUnk34);
    m_oUnk2C.Unk7F06B9DC(pText1, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06B9DC(pText2, &lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk10C);
    m_oUnk2C.Unk7F06C580(&lbl_80135224->m_pUnk58->m_aUnk374, &lbl_80135224->m_pUnk58->m_aUnk3EC, &lbl_80135224->m_pUnk58->m_aUnk580);
    m_oUnk2C.Unk7F06BD38(1);
    ABaseMenuState::OnInsertion();
}

void AReturnToBaseCampState::OnRemoval()
{
    TINT iChoice = m_iUnk159C;
    switch (iChoice) {
    case 0: {
        ABaseMenuState::OnRemoval();

        TUnk80135098::TUnk138 oZero;
        oZero.m_uiUnk0 = 0;
        oZero.m_uiUnk4 = 0;
        lbl_80135098->m_oUnk138 = oZero;

        TUnk7F086C1C *pUnk = lbl_801352C8;
        if (!pUnk->Unk7F089E9C() && !pUnk->Unk7F08A040()) {
            lbl_801351E8->Unk7F050D14(1, 1);
        } else {
            lbl_801352C8->Unk7F088B4C();
            lbl_801351E8->Unk7F050D14(0, 0);
            lbl_800AD55C.Unk7F004CA0(0);
            return;
        }
        pUnk->Unk7F08A550(pUnk->Unk7F08BEAC(), TNULL, 1, 0);
        pUnk->Unk7F08826C();
        lbl_801351C8->Unk7F046234();
        lbl_801352C8->m_iUnk494 = 0;
        return;
    }
    case 1:
        Unk7F044DEC();
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
