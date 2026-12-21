// Stub written by tools/gen_class_stubs.py: only the registration of
// class A2GUIMaterial: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TMaterial : public TObject {
public:
    virtual ~TMaterial();
    static TClass ms_oClass;
};

class A2GUIMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~A2GUIMaterial();

    A2GUIMaterial() __asm__("fn_7F074BC4");

    TUINT8 m_aUnk[0x4c];
};

TClass *A2GUIMaterial::GetClass() const { return &ms_oClass; }
TObject *A2GUIMaterial::CreateTObject() { return (TObject *)new A2GUIMaterial(); }
TObject *A2GUIMaterial::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) A2GUIMaterial(); }
void A2GUIMaterial::InitialiseClass() {}
void A2GUIMaterial::DeinitialiseClass() {}
TClass A2GUIMaterial::ms_oClass("A2GUIMaterial", &TMaterial::ms_oClass, A2GUIMaterial::CreateTObject, A2GUIMaterial::CreateTObjectInPlace,
                       A2GUIMaterial::InitialiseClass, A2GUIMaterial::DeinitialiseClass, 0x10000,
                       sizeof(A2GUIMaterial), 4);

A2GUIMaterial::~A2GUIMaterial() {}

// GUI element class whose vtable is lbl_80051588; only its two empty virtual
// methods are implemented here.
class TUnk7F06A028 {
public:
    void Unk7F06A3EC();
    void Unk7F06A3F0();
};

void TUnk7F06A028::Unk7F06A3EC() {}
void TUnk7F06A028::Unk7F06A3F0() {}

// GUI element class whose vtable is lbl_800515E8.
class TUnk7F06A4D8 {
public:
    void Unk7F06B3EC();
    void Unk7F06B3F0();
};

void TUnk7F06A4D8::Unk7F06B3EC() {}
void TUnk7F06A4D8::Unk7F06B3F0() {}

// GUI element class whose vtable is lbl_80052120.
class TUnk7F0701C0 {
public:
    void Unk7F070358();
};

void TUnk7F0701C0::Unk7F070358() {}

// Shared GUI element base class (vtable slots inherited by the unit's GUI
// element classes).
class TUnk7F0741EC {
public:
    void Unk7F07488C();
    void Unk7F074890();
    void Unk7F0748A4();
    void Unk7F0748A8();
};

void TUnk7F0741EC::Unk7F07488C() {}
void TUnk7F0741EC::Unk7F074890() {}
void TUnk7F0741EC::Unk7F0748A4() {}
void TUnk7F0741EC::Unk7F0748A8() {}

// GUI manager singleton (constructed at fn_7F067140): the object at +0x50 is
// created by fn_7F067548 and exposed by this getter.
class TUnk7F067140 {
public:
    void *Unk7F0676B4();

    TUINT8 m_aUnk00[0x50];
    void *m_pUnk50;
};

void *TUnk7F067140::Unk7F0676B4() { return m_pUnk50; }
