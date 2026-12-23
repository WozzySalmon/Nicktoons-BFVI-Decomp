// Registers class AInGameQuitState.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/TUnkStateMgr.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk80135098.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk80135224.h"

extern void *lbl_801351E8 __asm__("lbl_801351E8");

TINT fn_7F089E9C(void *a_pUnk) __asm__("fn_7F089E9C");
TINT fn_7F08A040(void *a_pUnk) __asm__("fn_7F08A040");
void fn_7F08A7E8(void *a_pUnk, TINT a_iArg) __asm__("fn_7F08A7E8");
void fn_7F08826C(void *a_pUnk) __asm__("fn_7F08826C");
void fn_7F050D14(void *a_pUnk, TINT a_iArg1, TINT a_iArg2) __asm__("Unk7F050D14__12TUnk7F05023Cii");

extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");

class AInGameQuitState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameQuitState();

    AInGameQuitState() __asm__("fn_7F04F9BC");

    virtual void OnInsertion();
    virtual void OnRemoval();
};

TClass *AInGameQuitState::GetClass() const { return &ms_oClass; }
TObject *AInGameQuitState::CreateTObject() { return (TObject *)new AInGameQuitState(); }
TObject *AInGameQuitState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameQuitState(); }
void AInGameQuitState::InitialiseClass() {}
void AInGameQuitState::DeinitialiseClass() {}
TClass AInGameQuitState::ms_oClass("AInGameQuitState", &ABaseMenuState::ms_oClass, AInGameQuitState::CreateTObject, AInGameQuitState::CreateTObjectInPlace,
                       AInGameQuitState::InitialiseClass, AInGameQuitState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameQuitState), 4);

AInGameQuitState::AInGameQuitState() {}

AInGameQuitState::~AInGameQuitState() {}

void AInGameQuitState::OnInsertion()
{
    const TWCHAR *p1 = T2Locale::ms_pSingleton->GetString(0x2f);
    const TWCHAR *p2 = T2Locale::ms_pSingleton->GetString(0x30);
    const TWCHAR *p3 = T2Locale::ms_pSingleton->GetString(0x31);
    const TWCHAR *p4 = T2Locale::ms_pSingleton->GetString(0x32);

    m_oUnk2C.AddText(p1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddText(p2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk04);
    m_oUnk2C.AddButton(p3, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(p4, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AInGameQuitState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        lbl_80135098->m_oUnk138 = TUnk80135098Controller();
        TUnk7F086C1C *pUnk = lbl_801352C8;
        if (fn_7F089E9C(pUnk) == 0 && fn_7F08A040(pUnk) == 0)
            fn_7F050D14(lbl_801351E8, 1, 0);
        fn_7F08A7E8(pUnk, 0);
        fn_7F08826C(pUnk);
        ABaseMenuState::OnRemoval();
        TUnkStateMgr::ms_pSingleton->PopCurrentState();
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
