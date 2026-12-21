// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASoundDebugState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState {
public:
    static TClass ms_oClass;
};

class ASoundDebugState {
    TDECLARE_CLASS();

public:
    ASoundDebugState() __asm__("fn_7F014870");

    TUINT8 m_aUnk[0x4c38];
};

TClass *ASoundDebugState::GetClass() const { return &ms_oClass; }
TObject *ASoundDebugState::CreateTObject() { return (TObject *)new ASoundDebugState(); }
TObject *ASoundDebugState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASoundDebugState(); }
void ASoundDebugState::InitialiseClass() {}
void ASoundDebugState::DeinitialiseClass() {}
TClass ASoundDebugState::ms_oClass("ASoundDebugState", &AGameState::ms_oClass, ASoundDebugState::CreateTObject, ASoundDebugState::CreateTObjectInPlace,
                       ASoundDebugState::InitialiseClass, ASoundDebugState::DeinitialiseClass, 0x10000,
                       sizeof(ASoundDebugState), 4);

// The sound debug state's small helper objects share a common polymorphic
// base (vptr at 0x8, after two base words) and five concrete subclasses;
// their real names are unknown, so they are named by their key function's
// address (TUnk<address>), and unknown virtuals by vtable slot.
class TUnk7F0129BC {
public:
    TUINT8 m_aUnk[8];

    virtual ~TUnk7F0129BC();                // slot 1
    virtual void Unk2() = 0;                // slot 2
    virtual TBOOL Unk3(TFLOAT) = 0;         // slot 3
    virtual TINT Unk4() = 0;                // slot 4
    virtual TINT Unk5();                    // slot 5
};

class TUnk7F0129F8 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F0129F8();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4
};

class TUnk7F012ADC : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012ADC();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4
    virtual TINT Unk5();                    // slot 5

    TINT m_iUnk0C;
};

class TUnk7F012C34 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012C34();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4
};

class TUnk7F012D38 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012D38();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4
};

class TUnk7F012E98 : public TUnk7F0129BC {
public:
    virtual ~TUnk7F012E98();                // slot 1
    virtual void Unk2();                    // slot 2
    virtual TBOOL Unk3(TFLOAT);             // slot 3
    virtual TINT Unk4();                    // slot 4
    virtual TINT Unk5();                    // slot 5

    TINT m_iUnk0C;
};

TINT TUnk7F0129BC::Unk5()
{
    return -1;
}

void TUnk7F0129F8::Unk2()
{
}

TINT TUnk7F0129F8::Unk4()
{
    return 1;
}

TINT TUnk7F012ADC::Unk4()
{
    return 0;
}

TINT TUnk7F012ADC::Unk5()
{
    return m_iUnk0C;
}

void TUnk7F012C34::Unk2()
{
}

TINT TUnk7F012C34::Unk4()
{
    return 2;
}

TINT TUnk7F012D38::Unk4()
{
    return 3;
}

TINT TUnk7F012E98::Unk4()
{
    return 4;
}

TINT TUnk7F012E98::Unk5()
{
    return m_iUnk0C;
}
