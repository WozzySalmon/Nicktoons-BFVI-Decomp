// Stub written by tools/gen_class_stubs.py: only the registration of
// class AOptionsMenuState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TUnk7F072E50;

class TUnk7F05023C {
public:
    TINT m_iUnk0;             // 0x00
    TINT m_iUnk4;             // 0x04
    TINT m_iUnk8;             // 0x08
    TUINT8 m_aUnkC[0x84];     // 0x0c
    TINT m_iUnk90;            // 0x90
    TUnk7F072E50 *m_pUnk94;   // 0x94
    TINT m_iUnk98;            // 0x98

    void Unk7F050228();
    void Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8);
    void Unk7F050D20(TINT a_iUnk4);
    void Unk7F050D28();
    void Unk7F050D40();
    void Unk7F050D58();
    void Unk7F050D6C();
    void Unk7F05100C();
    void Unk7F051124();
};

class TUnk7F072E50 {
public:
    TUINT8 m_aUnk[0x20];      // 0x00
    TINT m_iUnk20;            // 0x20
};

class ABaseMenuState : public TObject {
public:
    virtual ~ABaseMenuState();
    static TClass ms_oClass;

    void Unk7F050CE4(TINT a_iUnk);

    TUINT8 m_aUnk[0x15c4];    // 0x04
    TINT m_iUnk15C8;          // 0x15c8
};

class AOptionsMenuState : public ABaseMenuState {
    TDECLARE_CLASS();

public:
    virtual ~AOptionsMenuState();

    AOptionsMenuState() __asm__("fn_7F0511C0");
};

extern void *lbl_801351C8 __asm__("lbl_801351C8");
void fn_7F0460C0(void *a_pUnk, void *a_pState) __asm__("fn_7F0460C0");
void fn_7F073294(TUnk7F072E50 *a_pUnk) __asm__("fn_7F073294");

TClass *AOptionsMenuState::GetClass() const { return &ms_oClass; }
TObject *AOptionsMenuState::CreateTObject() { return (TObject *)new AOptionsMenuState(); }
TObject *AOptionsMenuState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AOptionsMenuState(); }
void AOptionsMenuState::InitialiseClass() {}
void AOptionsMenuState::DeinitialiseClass() {}
TClass AOptionsMenuState::ms_oClass("AOptionsMenuState", &ABaseMenuState::ms_oClass, AOptionsMenuState::CreateTObject, AOptionsMenuState::CreateTObjectInPlace,
                       AOptionsMenuState::InitialiseClass, AOptionsMenuState::DeinitialiseClass, 0x10000,
                       sizeof(AOptionsMenuState), 4);

AOptionsMenuState::~AOptionsMenuState() {}

void ABaseMenuState::Unk7F050CE4(TINT a_iUnk)
{
    m_iUnk15C8 = a_iUnk;
    fn_7F0460C0(lbl_801351C8, this);
}

void TUnk7F05023C::Unk7F050228()
{
    m_iUnk0 = 0;
    m_iUnk4 = 2;
}

void TUnk7F05023C::Unk7F050D14(TINT a_iUnk4, TINT a_iUnk8)
{
    m_iUnk4 = a_iUnk4;
    m_iUnk8 = a_iUnk8;
}

void TUnk7F05023C::Unk7F050D20(TINT a_iUnk4)
{
    m_iUnk4 = a_iUnk4;
}

void TUnk7F05023C::Unk7F050D28()
{
    m_iUnk90 = 1;
    m_iUnk98 = 1;
    m_pUnk94->m_iUnk20 = 1;
}

void TUnk7F05023C::Unk7F050D40()
{
    m_iUnk90 = 0;
    m_iUnk98 = 0;
    m_pUnk94->m_iUnk20 = 0;
}

void TUnk7F05023C::Unk7F050D58()
{
    m_iUnk90 = 1;
    m_pUnk94->m_iUnk20 = 1;
}

void TUnk7F05023C::Unk7F050D6C()
{
    m_iUnk90 = 0;
    m_pUnk94->m_iUnk20 = 0;
}

void TUnk7F05023C::Unk7F05100C()
{
}

void TUnk7F05023C::Unk7F051124()
{
    if (m_pUnk94 != TNULL)
        fn_7F073294(m_pUnk94);
}
