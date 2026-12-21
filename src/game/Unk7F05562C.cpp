// Original code for class ABonus1MenuState: the TClass object, GetClass,
// the functions the TClass is built from, the destructor and the
// OnRemoval handler.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TString8.h"

class TUnk7F06B4D4 {
public:
    TUINT8 m_aUnk[0x1570];
};

class TUnk7F004000Elem {
public:
    TINT m_iUnk00;
    TUINT8 m_aUnk04[0x15c - 4];
};

class TUnk7F004000Data {
public:
    TUINT8 m_aUnk00[0xc];
    TUnk7F004000Elem m_aElems[0x100];
    TUnk7F004000Elem &At(TINT a_iIndex) { return m_aElems[a_iIndex]; }
};

class TUnk7F004000Array {
public:
    TUINT8 m_aUnk00[0xc];
    TUnk7F004000Data *m_pData;
};

class TUnk7F004000 {
public:
    TUINT8 m_aUnk00[0x28];
    TUnk7F004000Array *m_pArray;
    TUINT8 m_aUnk2C[4];
    TINT m_iIndex;
};

class TUnk7F086C1C {
public:
    void Unk7F08B1D4(const TString8 &a_rString) __asm__("fn_7F08B1D4");
    TINT Unk7F0894AC(const TString8 &a_rString, TINT a_iValue) __asm__("fn_7F0894AC");
};

extern TUnk7F004000 lbl_800AD55C __asm__("lbl_800AD55C");
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

class ABaseMenuState : public TObject {
public:
    ABaseMenuState() __asm__("fn_7F044A50");
    virtual ~ABaseMenuState();

    virtual void Unk3() __asm__("fn_7F045094");
    virtual void Unk4() __asm__("fn_7F04516C");
    virtual void Unk5() __asm__("fn_7F044B78");
    virtual void OnInsertion() __asm__("fn_7F044C28");
    virtual void OnRemoval() __asm__("fn_7F044C90");
    virtual void Unk8() __asm__("fn_7F045748");
    virtual void Unk9() __asm__("fn_7F04568C");
    virtual void Unk10() __asm__("fn_7F044D04");
    virtual void Unk11() __asm__("fn_7F044D98");
    virtual TUINT32 Unk12() __asm__("Unk7F045B04__10AGameState");
    virtual void Unk13() __asm__("fn_7F045064");
    virtual TUINT32 Unk14() __asm__("Unk7F045B14__10AGameState");
    virtual TUINT32 Unk15() __asm__("fn_7F045174");
    void Unk7F044DEC() __asm__("fn_7F044DEC");

    TUINT8 m_aUnk04[0x28];
    TUnk7F06B4D4 m_oUnk2C;
    TINT m_iUnk159C;
    TUINT8 m_aUnk15A0[0x28];
    TINT m_iUnk15C8;

    static TClass ms_oClass;
};

class ABonus1MenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~ABonus1MenuState();
    virtual void OnInsertion() __asm__("fn_7F055708");
    virtual void OnRemoval();

    ABonus1MenuState() __asm__("fn_7F05569C");
};

TClass *ABonus1MenuState::GetClass() const { return &ms_oClass; }
TObject *ABonus1MenuState::CreateTObject() { return (TObject *)new ABonus1MenuState(); }
TObject *ABonus1MenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ABonus1MenuState(); }
void ABonus1MenuState::InitialiseClass() {}
void ABonus1MenuState::DeinitialiseClass() {}
TClass ABonus1MenuState::ms_oClass("ABonus1MenuState", &ABaseMenuState::ms_oClass, ABonus1MenuState::CreateTObject, ABonus1MenuState::CreateTObjectInPlace,
                       ABonus1MenuState::InitialiseClass, ABonus1MenuState::DeinitialiseClass, 0x10000,
                       sizeof(ABonus1MenuState), 4);

ABonus1MenuState::~ABonus1MenuState() {}

void ABonus1MenuState::OnRemoval()
{
    if (m_iUnk159C != -1)
    {
        lbl_800AD55C.m_pArray->m_pData->At(lbl_800AD55C.m_iIndex).m_iUnk00 = 1;
    }
    switch (m_iUnk159C)
    {
    case 0:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON1"));
        lbl_801352C8->Unk7F0894AC(TString8("BON1-001"), 0);
        break;
    case 1:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON2"));
        lbl_801352C8->Unk7F0894AC(TString8("BON2-001"), 0);
        break;
    case 2:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON3"));
        lbl_801352C8->Unk7F0894AC(TString8("BON3-001"), 0);
        break;
    case 3:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON4"));
        lbl_801352C8->Unk7F0894AC(TString8("BON4-001"), 0);
        break;
    case 4:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON5"));
        lbl_801352C8->Unk7F0894AC(TString8("BON5-001"), 0);
        break;
    case 5:
        lbl_801352C8->Unk7F08B1D4(TString8("HUB3"));
        lbl_801352C8->Unk7F08B1D4(TString8("BON6"));
        lbl_801352C8->Unk7F0894AC(TString8("BON6-001"), 0);
        break;
    default:
        Unk7F044DEC();
        break;
    }
    ABaseMenuState::OnRemoval();
}
