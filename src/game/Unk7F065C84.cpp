// Stub written by tools/gen_class_stubs.py: only the registration of
// class A2GUIMaterial: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DynamicVector.h"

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
    virtual void Unk7F074CD4(TINT a_iValue);

    TUINT8 m_aUnk[0x48];
    TINT m_iUnk4C;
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

void A2GUIMaterial::Unk7F074CD4(TINT a_iValue)
{
    m_iUnk4C = a_iValue;
}

// GUI element class whose vtable is lbl_80051588; only its two empty virtual
// methods are implemented here.
class TUnk7F06A028 {
public:
    void Unk7F06A3EC();
    void Unk7F06A3F0();
    void Unk7F06A3E4(void *a_pUnk);

    TUINT8 m_aUnk00[0x2c];
    void *m_pUnk2C;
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
    void Unk7F074894(void *a_pUnk);
    TINT Unk7F07489C();
    void Unk7F0748A4();
    void Unk7F0748A8();

    TUINT8 m_aUnk00[0xc8];
    void *m_pUnkC8;
};

void TUnk7F0741EC::Unk7F07488C() {}
void TUnk7F0741EC::Unk7F074890() {}
void TUnk7F0741EC::Unk7F074894(void *a_pUnk) { m_pUnkC8 = a_pUnk; }
TINT TUnk7F0741EC::Unk7F07489C() { return 0; }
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

// GUI element base class whose vtable is lbl_80050EF8.
class TUnk7F067F80 {
public:
    void Unk7F0682D4(TFLOAT a_fUnk);
    void Unk7F0682DC(TFLOAT a_fUnkF4, TFLOAT a_fUnkF8);

    TUINT8 m_aUnk00[0xec];
    TFLOAT m_fUnkEC;
    TUINT8 m_aUnkF0[0x4];
    TFLOAT m_fUnkF4;
    TFLOAT m_fUnkF8;
    TINT m_iUnkFC;
};

// GUI element class whose vtable is lbl_80050E30.
class TUnk7F067E14 : public TUnk7F067F80 {
public:
    void Unk7F067EF4(void *a_pUnk);

    void *m_pUnk100;
};

void TUnk7F067F80::Unk7F0682D4(TFLOAT a_fUnk)
{
    m_fUnkEC = a_fUnk;
}

void TUnk7F067F80::Unk7F0682DC(TFLOAT a_fUnkF4, TFLOAT a_fUnkF8)
{
    m_fUnkF4 = a_fUnkF4;
    m_fUnkF8 = a_fUnkF8;
}

void TUnk7F067E14::Unk7F067EF4(void *a_pUnk)
{
    m_pUnk100 = a_pUnk;
}

// Entry type of the base class's T2Vector at +0x54.
class TUnk7F067F80Entry {
public:
    TUINT8 m_aUnk[0x3c];
};

template <>
TINT T2Vector<TUnk7F067F80Entry *, 10>::Size() const
{
    return m_iNumElements;
}

// Entry type of TUnk7F06A4D8's T2DynamicVector at +0x6c.
struct TUnk7F06A4D8Entry {
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
};

template <>
TINT T2DynamicVector<TUnk7F06A4D8Entry>::Size() const
{
    return m_iNumElements;
}

template <>
TINT T2DynamicVector<TINT>::Size() const
{
    return m_iNumElements;
}

template <>
TINT T2DynamicVector<TINT>::Capacity() const
{
    return m_iAllocSize;
}

template <>
TBOOL T2DynamicVector<TINT>::IsEmpty() const
{
    return m_iNumElements == 0;
}

void TUnk7F06A028::Unk7F06A3E4(void *a_pUnk)
{
    m_pUnk2C = a_pUnk;
}

// Element class of the pointer T2Vector at +0xdc of TUnk7F06B4D4.
class TUnk7F0683D0;

template <>
TINT T2Vector<TUnk7F0683D0 *, 10>::Size() const
{
    return m_iNumElements;
}

// Subobject constructed at +0x4bc of TUnk7F06CD00.
class TUnk7F069934 {
public:
    TUINT8 m_aUnk[0x40];
};

// Large GUI class whose vtable is lbl_800517F8.
class TUnk7F06CD00 {
public:
    TUnk7F069934 *Unk7F06CE1C();

    TUINT8 m_aUnk00[0x4bc];
    TUnk7F069934 m_oUnk4BC;
};

TUnk7F069934 *TUnk7F06CD00::Unk7F06CE1C()
{
    return &m_oUnk4BC;
}

// Large GUI class whose vtable is lbl_80051B50.
class TUnk7F06E174 {
public:
    void **Unk7F06E16C();
    void *Unk7F06EA6C();

    TUINT8 m_aUnk00[0x4bc];
    void *m_pUnk4BC;
};

void **TUnk7F06E174::Unk7F06E16C()
{
    return &m_pUnk4BC;
}

void *TUnk7F06E174::Unk7F06EA6C()
{
    return TNULL;
}

// Derived GUI class whose vtable is lbl_80051C68.
class TUnk7F06EA74 : public TUnk7F06E174 {
public:
    void *Unk7F06F080();

    TUINT8 m_aUnk4C0[0x618];
};

void *TUnk7F06EA74::Unk7F06F080()
{
    return &m_aUnk4C0;
}

// Derived GUI class whose vtable is lbl_80051D70.
class TUnk7F06F088 : public TUnk7F06E174 {
public:
    void **Unk7F06F370();
};

void **TUnk7F06F088::Unk7F06F370()
{
    return &m_pUnk4BC;
}

// GUI class whose vtable is lbl_80052350.
class TUnk7F070B68Element {
public:
    TUINT8 m_aUnk[0xa8];
};

class TUnk7F070B68 {
public:
    void Unk7F070EF8(TINT a_iValue);
    TUnk7F070B68Element *Unk7F070F00(TINT a_iIndex);
    TUnk7F070B68Element *GetElements() { return m_aUnk54; }

    TUINT8 m_aUnk00[0x54];
    TUnk7F070B68Element m_aUnk54[4];
    TINT m_iUnk2F4;
};

void TUnk7F070B68::Unk7F070EF8(TINT a_iValue)
{
    m_iUnk2F4 = a_iValue;
}

TUnk7F070B68Element *TUnk7F070B68::Unk7F070F00(TINT a_iIndex)
{
    return &GetElements()[a_iIndex];
}

// Base GUI class whose vtable is lbl_80052930.
class TUnk7F0726C4 {
public:
    void Unk7F0728B8(TINT a_iValue);

    TUINT8 m_aUnk00[0x98];
    TINT m_iUnk98;
    TUINT8 m_aUnk9C[0x20c - 0x9c];
    TINT m_iUnk20C;
};

void TUnk7F0726C4::Unk7F0728B8(TINT a_iValue)
{
    m_iUnk98 = a_iValue;
    m_iUnk20C = a_iValue;
}


// Style/animation state object with a float progress value.
class TUnk7F0677D4 {
public:
    TFLOAT Unk7F067C9C();

    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fUnk04;
    TUINT8 m_aUnk08[0x18];
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
};

TFLOAT TUnk7F0677D4::Unk7F067C9C()
{
    return m_fUnk04 + m_fUnk20 * m_fUnk24;
}

// GUI control base class whose vtable is lbl_80050FE0.
class TUnk7F0683D0 {
public:
    TBOOL Unk7F068F70();

    TUINT8 m_aUnk00[0x214];
    TINT m_iUnk214;
};

TBOOL TUnk7F0683D0::Unk7F068F70()
{
    return m_iUnk214 == 2;
}

// Shared data used by the control's transition state at +0x60.
class TUnk7F066CA4Data {
public:
    TFLOAT m_fUnk0;
    TFLOAT m_fUnk4;
    TFLOAT m_fUnk8;
};

// Control transition helper embedded at +0x54/+0x1b0/+0x9dc of other classes.
class TUnk7F066CA4 {
public:
    TBOOL Unk7F066E08();

    TUINT8 m_aUnk00[0x60];
    TUnk7F066CA4Data *m_pUnk60;
};

TBOOL TUnk7F066CA4::Unk7F066E08()
{
    return m_pUnk60->m_fUnk0 > m_pUnk60->m_fUnk8;
}

// Entry of the static table at lbl_800513C0.
struct TUnk7F069920Entry {
    void *m_pUnk0;
    TINT m_iUnk4;
};

extern TUnk7F069920Entry lbl_800513C0[] __asm__("lbl_800513C0");

TUnk7F069920Entry *Unk7F069920(TINT a_iIndex)
{
    return &lbl_800513C0[a_iIndex];
}

// Element of the five-slot array at +0x1d4 of TUnk7F06CE24.
class TUnk7F06CE24Element {
public:
    TUINT8 m_aUnk00[0x44];
    TUINT32 m_uiUnk44;
    TUINT8 m_aUnk48[0x374 - 0x48];
};

// Large GUI class whose vtable is lbl_80051928.
class TUnk7F06CE24 {
public:
    void Unk7F06DC50(TUINT32 a_uiColor);

    TUINT8 m_aUnk00[0x1d4];
    TUnk7F06CE24Element m_aUnk1D4[5];
};

void TUnk7F06CE24::Unk7F06DC50(TUINT32 a_uiColor)
{
    for (TINT i = 4; i >= 0; i--)
        m_aUnk1D4[i].m_uiUnk44 = a_uiColor;
}

template <>
T2Vector<TUnk7F06E174 *, 10>::Iterator T2Vector<TUnk7F06E174 *, 10>::End()
{
    return Iterator(m_iNumElements, this);
}

template <>
T2Vector<TUnk7F06E174 *, 10>::Iterator T2Vector<TUnk7F06E174 *, 10>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TUnk7F0683D0 *, 10>::Iterator T2Vector<TUnk7F0683D0 *, 10>::Begin()
{
    return Iterator(0, this);
}

template <>
T2Vector<TUnk7F0683D0 *, 10>::Iterator T2Vector<TUnk7F0683D0 *, 10>::End()
{
    return Iterator(m_iNumElements, this);
}
