// Original code for class AInGameLeaveState: the TClass object, GetClass,
// the functions the TClass is built from and the destructor.
#include <new>
#include "toshi/T2Locale.h"
#include "toshi/TObject.h"
#include "game/TUnk80135098.h"
#include "game/TUnk7F06B4D4.h"
#include "game/ABaseMenuState.h"
#include "game/TUnk80135224.h"

class TUnk7F04E620Entry {
public:
    TUINT8 m_aUnk[0x10];
    void *m_pUnk10;
};

class TUnk7F04E620State {
public:
    TUINT8 m_aUnk[0x494];
    TINT m_iUnk494;
};

extern void *lbl_8013558C __asm__("lbl_8013558C");
extern TUnk80135098 *lbl_80135098 __asm__("lbl_80135098");
extern TUnk7F04E620State *lbl_801352C8 __asm__("lbl_801352C8");

TUnk7F04E620Entry *fn_7F10E30C(void *a_pManager, void *a_pKey) __asm__("Unk7F10E30C__12TUnk8013558CP22TUnk80135098Controller");
void fn_7F10DF60(void *a_pManager, void *a_pObject) __asm__("RemovePlayer__12TUnk8013558CP13APlayerEntity");

class AInGameLeaveState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AInGameLeaveState();
    virtual void OnInsertion();
    virtual void OnRemoval();

    AInGameLeaveState();
};

TClass *AInGameLeaveState::GetClass() const { return &ms_oClass; }
TObject *AInGameLeaveState::CreateTObject() { return (TObject *)new AInGameLeaveState(); }
TObject *AInGameLeaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInGameLeaveState(); }
void AInGameLeaveState::InitialiseClass() {}
void AInGameLeaveState::DeinitialiseClass() {}
TClass AInGameLeaveState::ms_oClass("AInGameLeaveState", &ABaseMenuState::ms_oClass, AInGameLeaveState::CreateTObject, AInGameLeaveState::CreateTObjectInPlace,
                       AInGameLeaveState::InitialiseClass, AInGameLeaveState::DeinitialiseClass, 0x10000,
                       sizeof(AInGameLeaveState), 4);

AInGameLeaveState::AInGameLeaveState() {}

AInGameLeaveState::~AInGameLeaveState() {}

void AInGameLeaveState::OnInsertion()
{
    const TWCHAR *pText1 = T2Locale::ms_pSingleton->GetString(0x2e);
    const TWCHAR *pText2 = T2Locale::ms_pSingleton->GetString(0x31);
    const TWCHAR *pText3 = T2Locale::ms_pSingleton->GetString(0x32);
    m_oUnk2C.AddText(pText1, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk34);
    m_oUnk2C.AddButton(pText2, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.AddButton(pText3, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk10C);
    m_oUnk2C.SetStyles(&TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk374, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk3EC, &TUnk80135224::ms_pSingleton->m_pUnk58->m_oUnk580);
    m_oUnk2C.Layout(1);
    ABaseMenuState::OnInsertion();
}

void AInGameLeaveState::OnRemoval()
{
    switch (m_iUnk159C) {
    case 0: {
        TUnk80135098 *pGlobal = lbl_80135098;
        void *pManager = lbl_8013558C;
        TUnk80135098Controller oKey = pGlobal->m_oUnk138;
        TUnk7F04E620Entry *pEntry = fn_7F10E30C(pManager, &oKey);
        fn_7F10DF60(pManager, pEntry->m_pUnk10);
        TUnk80135098Controller oZero;
        pGlobal->m_oUnk138 = oZero;
        lbl_801352C8->m_iUnk494 = 0;
        break;
    }
    case 1:
        ABaseMenuState::Unk7F044DEC();
        break;
    default:
        ABaseMenuState::Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
