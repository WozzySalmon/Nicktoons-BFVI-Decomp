// Registers class A2GUIMaterial.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TViewport.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F18BD34.h"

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

// GUI element whose vtable is lbl_800525C8 and constructor is fn_7F0720E8.
class TUnk7F0720E8 {
public:
    TBOOL Unk7F07235C();

    TUINT8 m_aUnk00[0x80];
    TFLOAT m_fUnk80;
};

TBOOL TUnk7F0720E8::Unk7F07235C()
{
    return m_fUnk80 <= 0.0f;
}

// The GUI's renderer. Only the calls used here have a known meaning.
class TUnk7F18BAC4Base {
public:
    TUINT8 m_aUnk00[8];
};

class TUnk7F18BAC4 : public TUnk7F18BAC4Base {
public:
    virtual ~TUnk7F18BAC4();
    virtual void UnkSlot2();
    virtual void UnkSlot3();
    virtual void UnkSlot4();
    virtual void UnkSlot5();
    virtual void UnkSlot6();
    virtual void UnkSlot7();
    virtual void UnkSlot8();
    virtual void UnkSlot9();
    virtual void UnkSlot10();
    virtual void UnkSlot11();
    virtual void UnkSlot12();
    virtual void UnkSlot13();
    virtual void SetColour(TUINT32 a_uiColour);
    virtual void UnkSlot15();
    virtual void UnkSlot16();
    virtual void DrawLine(TFLOAT a_fX1, TFLOAT a_fY1, TFLOAT a_fX2, TFLOAT a_fY2);
    virtual void UnkSlot18();
    virtual void UnkSlot19();
    virtual void UnkSlot20();
    virtual void ScaleCoords(TFLOAT &a_rfX, TFLOAT &a_rfY);
};

class TUnk80135760 {
public:
    TUnk7F18BAC4 *Unk7F18BAC4() const __asm__("fn_7F18BAC4");
};

extern TUnk80135760 *lbl_80135760 __asm__("lbl_80135760");

// The game's four viewports.
class TUnkViewports {
public:
    TViewport *GetViewport(TINT a_iIndex) { return m_apViewports[a_iIndex]; }

    TViewport *m_apViewports[4];
};

// GUI element that draws a line around each of the four viewports.
class TUnk7F0748AC : public TUnk7F18BD34 {
public:
    TUnk7F0748AC(TUnkViewports *a_pViewports);
    virtual void Unk7F18BED0(TFLOAT a_fDeltaTime);
    virtual void Unk7F18C320();

    TUnkViewports *m_pViewports; // 0x54
    TINT m_iUnk58;               // 0x58
};

TUnk7F0748AC::TUnk7F0748AC(TUnkViewports *a_pViewports)
    : m_pViewports(a_pViewports), m_iUnk58(1)
{
    m_iUnk34 = 0;
    m_iUnk38 = 0;
}

void TUnk7F0748AC::Unk7F18BED0(TFLOAT a_fDeltaTime)
{
    Unk7F18C4BC(640.0f, 480.0f);
}

void TUnk7F0748AC::Unk7F18C320()
{
    TUnk7F18BAC4 *pRenderer = lbl_80135760->Unk7F18BAC4();

    for (TINT i = 0; i < 4; i++) {
        TViewport *pViewport = m_pViewports->GetViewport(i);
        TFLOAT fX1 = pViewport->GetX();
        TFLOAT fY1 = pViewport->GetY();
        TFLOAT fX2 = fX1 + pViewport->GetWidth();
        TFLOAT fY2 = fY1 + pViewport->GetHeight();
        pRenderer->ScaleCoords(fX1, fY1);
        pRenderer->ScaleCoords(fX2, fY2);
        fX1 -= 320.0f;
        fX2 -= 320.0f;
        fY1 -= 240.0f;
        fY2 -= 240.0f;
        pRenderer->SetColour(0xFFFFFFFF);
        pRenderer->DrawLine(fX1, fY1, fX2, fY1);
        pRenderer->DrawLine(fX1, fY2, fX2, fY2);
        pRenderer->DrawLine(fX1, fY1, fX1, fY2);
        pRenderer->DrawLine(fX2, fY1, fX2, fY2);
    }
}

// Base state block used by TUnk7F0677D4.
class TUnk7F0676F4 {
public:
    TFLOAT m_fUnk00;
    TFLOAT m_fUnk04;
    TFLOAT m_fUnk08;
    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;
    TINT m_iUnk1C;
};

void fn_7F067734(TUnk7F0676F4 *a_pOut, TUnk7F0676F4 *a_pDest, const TUnk7F0676F4 *a_pSrc) __asm__("fn_7F067734");

// Style/animation state object with a float progress value.
class TUnk7F0677D4 : public TUnk7F0676F4 {
public:
    TFLOAT Unk7F067C9C();
    void Unk7F067B28() __asm__("fn_7F067B28");
    void Unk7F067AE4(TINT a_iArg1, TINT a_iArg2) __asm__("fn_7F067AE4");
    void Unk7F067CB0(TUnk7F0676F4 *a_pSrc) __asm__("fn_7F067CB0");
    void Unk7F067878(TUnk7F0676F4 *a_pSrc) __asm__("fn_7F067878");

    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TINT m_iUnk38;
    TINT m_iUnk3C;
    TUINT8 m_aUnk40[4];
};

void TUnk7F0677D4::Unk7F067AE4(TINT a_iArg1, TINT a_iArg2)
{
    if (a_iArg2 == 1)
        Unk7F067B28();
    m_iUnk38 = a_iArg1;
    m_iUnk3C = 0;
}

void TUnk7F0677D4::Unk7F067CB0(TUnk7F0676F4 *a_pSrc)
{
    TUnk7F0676F4 local;
    fn_7F067734(&local, this, a_pSrc);
    Unk7F067878(this);
}

// GUI element class whose vtable is lbl_80051588; only its two empty virtual
// methods are implemented here.
class TUnk7F06A028 {
public:
    void Unk7F06A3EC();
    void Unk7F06A3F0();
    void Unk7F06A3E4(void *a_pUnk);
    void Unk7F069F70();
    void Unk7F06A074(void *a_pUnk) __asm__("fn_7F06A074");

    TUINT8 m_aUnk00[0x2c];
    void *m_pUnk2C;
    TUINT8 m_aUnk30[4];
    TINT m_iUnk34;
    TINT m_iUnk38;
    TUnk7F0677D4 m_oUnk3C;
};

void TUnk7F06A028::Unk7F069F70()
{
    m_oUnk3C.Unk7F067B28();
}

void TUnk7F06A028::Unk7F06A3EC() {}
void TUnk7F06A028::Unk7F06A3F0() {}

// Virtual base providing the vtable pointer at +8 for the GUI element classes.
class TUnk7F06A4D8Base {
public:
    virtual void fn_7F06A4D8() __asm__("fn_7F06A4D8");

    TUINT8 m_aUnk00[8];
};

// GUI element class whose vtable is lbl_800515E8.
class TUnk7F06A4D8 : public TUnk7F06A4D8Base {
public:
    TUnk7F06A4D8(void *a_pArg1, void *a_pArg2) __asm__("fn_7F06A3F4");
    void Unk7F06B3EC();
    void Unk7F06B3F0();

    TUINT8 m_aUnk0C[0x3C0 - 0x0C];
};

// Converts a packed colour word to four float channels.
void fn_7F0665C8(TUINT32 a_uiColor, TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA) __asm__("fn_7F0665C8");

// GUI element whose methods are fn_7F066688 and fn_7F06676C.
class TUnk7F066688 {
public:
    void Unk7F0665A4(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA);

    TUINT8 m_aUnk00[0x44];
    TUINT32 m_uiUnk44;
};

void TUnk7F066688::Unk7F0665A4(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA)
{
    fn_7F0665C8(m_uiUnk44, a_pfR, a_pfG, a_pfB, a_pfA);
}

void TUnk7F06A4D8::Unk7F06B3EC() {}
void TUnk7F06A4D8::Unk7F06B3F0() {}

// GUI element class whose vtable is lbl_80052120.
class TUnk7F06F378 {
public:
    void Unk7F06F528();
    void Unk7F06F54C(void *a_pUnk) __asm__("fn_7F06F54C");
    void Unk7F06F410(void *a_pUnk, TINT a_iValue) __asm__("fn_7F06F410");

    TUINT8 m_aUnk00[0x2c];
    void *m_pUnk2C;
    TUINT8 m_aUnk30[4];
    TUnk7F0677D4 m_oUnk34;
};

class TUnk7F070970 {
public:
    void Unk7F070A08(void *a_pUnk, TINT a_iValue) __asm__("fn_7F070A08");
    void Unk7F070B2C(void *a_pUnk) __asm__("fn_7F070B2C");

    TUINT8 m_aUnk00[0x78];
};

void TUnk7F06F378::Unk7F06F528()
{
    m_oUnk34.Unk7F067B28();
}

// GUI element class whose vtable is lbl_80052120.
class TUnk7F0701C0 {
public:
    void Unk7F070358();
    void Unk7F07021C(void *a_pUnk);
    void Unk7F070240(void *a_pUnk);
    void Unk7F070334(void *a_pUnk, TINT a_iValue);
    void Unk7F070384();
    void Unk7F070264(TUINT32 a_uiFlag, TBOOL a_bSet);
    void Unk7F07035C(TBOOL a_bSet);

    TUINT8 m_aUnk00[0x68];
    TUnk7F06F378 m_oUnk68;
    TUnk7F070970 m_oUnkE0;
    TUINT8 m_uiUnk158;
};

void TUnk7F0701C0::Unk7F070358() {}

void TUnk7F0701C0::Unk7F07021C(void *a_pUnk)
{
    m_oUnk68.Unk7F06F54C(a_pUnk);
}

void TUnk7F0701C0::Unk7F070240(void *a_pUnk)
{
    m_oUnkE0.Unk7F070B2C(a_pUnk);
}

void TUnk7F0701C0::Unk7F070334(void *a_pUnk, TINT a_iValue)
{
    m_oUnkE0.Unk7F070A08(a_pUnk, a_iValue);
}

void TUnk7F0701C0::Unk7F070384()
{
    m_oUnk68.Unk7F06F528();
}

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
    void Unk7F0745FC(TFLOAT a_fUnk3C, TFLOAT a_fUnk40);
    void Unk7F18C4BC(TFLOAT a_fUnk3C, TFLOAT a_fUnk40) __asm__("fn_7F18C4BC");

    TUINT8 m_aUnk00[0xc8];
    void *m_pUnkC8;
};

void TUnk7F0741EC::Unk7F0745FC(TFLOAT a_fUnk3C, TFLOAT a_fUnk40)
{
    Unk7F18C4BC(a_fUnk3C, a_fUnk40);
}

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

template <>
void T2Vector<TUnk7F067F80Entry *, 10>::PushBack(TUnk7F067F80Entry * const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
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
void T2DynamicVector<TUnk7F06A4D8Entry>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F06A4D8Entry *)m_poElements + i)->~TUnk7F06A4D8Entry();
    m_iNumElements = 0;
}

template <>
TINT T2DynamicVector<TINT>::Size() const
{
    return m_iNumElements;
}

template <>
void T2DynamicVector<TINT>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TINT *)m_poElements + i)->~TINT();
    m_iNumElements = 0;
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

// GUI class whose vtable is lbl_80051710 (constructors fn_7F06B4D4 and fn_7F06B590).
class TUnk7F06B4D4 {
public:
    void Unk7F06BF38(TINT a_iValue);
    void Unk7F06C534();
    void Unk7F06C558(void *a_pUnk);
    void Unk7F06CBB8();
    void Unk7F06B7C4() __asm__("fn_7F06B7C4");
    TBOOL Unk7F06CC2C() __asm__("fn_7F06CC2C");
    void Unk7F06C818() __asm__("fn_7F06C818");
    void Unk7F06CA24() __asm__("fn_7F06CA24");
    void Unk7F06C248() __asm__("fn_7F06C248");
    void Unk7F06C664(TINT a_iValue) __asm__("fn_7F06C664");
    void Unk7F06BD38(TINT a_iValue) __asm__("fn_7F06BD38");

    TUINT8 m_aUnk00[0xCC];
    TINT m_iUnkCC;
    TUINT8 m_aUnkD0[0xD8 - 0xD0];
    void *m_pUnkD8;
    TUINT8 m_aUnkDC[0x134 - 0xDC];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[0x148 - 0x138];
    TINT m_iUnk148;
    TUINT8 m_aUnk14C[0x1D4 - 0x14C];
    TUnk7F06A028 m_oUnk1D4;
    TUINT8 m_aUnk254[0x25C - 0x254];
    TINT m_iUnk25C;
    TFLOAT m_fUnk260;
};

void TUnk7F06B4D4::Unk7F06B7C4()
{
    m_iUnkCC = 1;
    Unk7F06C818();
    Unk7F06CBB8();
    Unk7F06CA24();
}

TBOOL TUnk7F06B4D4::Unk7F06CC2C()
{
    if (m_iUnk148 == 1)
        return m_iUnk25C == 3;
    return m_iUnk25C == 3 || m_iUnk25C == 0;
}

void TUnk7F06B4D4::Unk7F06BF38(TINT a_iValue)
{
    m_iUnk134 = a_iValue;
    Unk7F06C248();
}

void TUnk7F06B4D4::Unk7F06C534()
{
    Unk7F06C664(1);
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
    void Unk7F0699CC(TINT a_iValue);
    void Unk7F069B30(TINT a_iValue) __asm__("fn_7F069B30");

    TUINT8 m_aUnk00[0x340];
    TINT m_iUnk340;
    TINT m_iUnk344;
    TUINT8 m_aUnk348[0x374 - 0x348];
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

// Subobject constructed at +0x4bc of TUnk7F06F088 (constructor fn_7F0728C4).
class TUnk7F0728C4 : public TUnk7F06A4D8 {
public:
    TUnk7F0728C4(void *a_pArg1 = TNULL, void *a_pArg2 = TNULL) __asm__("fn_7F0728C4");
    virtual void fn_7F06A4D8() __asm__("fn_7F072908");
    void Unk7F072938() __asm__("fn_7F072938");
    void Unk7F06B0BC(void *a_pUnk, TINT a_iValue) __asm__("fn_7F06B0BC");
};

TUnk7F0728C4::TUnk7F0728C4(void *a_pArg1, void *a_pArg2)
    : TUnk7F06A4D8(a_pArg1, a_pArg2)
{
    Unk7F072938();
}

// GUI subobject constructed at +0x4bc of TUnk7F06DE8C (constructor fn_7F06FAE0).
class TUnk7F06FAE0 : public TUnk7F06A4D8 {
public:
    TUnk7F06FAE0(void *a_pArg1, void *a_pArg2) __asm__("fn_7F06FAE0");
    virtual void fn_7F06A4D8() __asm__("fn_7F06FB24");
    void Unk7F06FB54() __asm__("fn_7F06FB54");
};

TUnk7F06FAE0::TUnk7F06FAE0(void *a_pArg1, void *a_pArg2)
    : TUnk7F06A4D8(a_pArg1, a_pArg2)
{
    Unk7F06FB54();
}

// Virtual interface base of the unit's GUI element classes.
class TUnk7F06E174Base {
public:
    virtual void fn_7F06E228() __asm__("fn_7F06E228");
    virtual void fn_7F06E314() __asm__("fn_7F06E314");
    virtual void fn_7F18BF44() __asm__("fn_7F18BF44");
    virtual void fn_7F0741EC() __asm__("fn_7F0741EC");
    virtual void fn_7F18C3F0() __asm__("fn_7F18C3F0");
    virtual void fn_7F18C4A8() __asm__("fn_7F18C4A8");
    virtual void fn_7F18C750() __asm__("fn_7F18C750");
    virtual void fn_7F18C758() __asm__("fn_7F18C758");
    virtual void fn_7F18C740() __asm__("fn_7F18C740");
    virtual void fn_7F18C748() __asm__("fn_7F18C748");
    virtual void Unk7F0745FC() __asm__("Unk7F0745FC__12TUnk7F0741ECff");
    virtual void fn_7F18C4C8() __asm__("fn_7F18C4C8");
    virtual void fn_7F18C534() __asm__("fn_7F18C534");
    virtual void fn_7F18C710() __asm__("fn_7F18C710");
    virtual void fn_7F0747E0() __asm__("fn_7F0747E0");
    virtual void fn_7F18C718() __asm__("fn_7F18C718");
    virtual void fn_7F18C654() __asm__("fn_7F18C654");
    virtual void fn_7F18C5A0() __asm__("fn_7F18C5A0");
    virtual void Unk7F06E920(void *a_pArg) __asm__("fn_7F06E920");
    virtual void fn_7F06E7A0() __asm__("fn_7F06E7A0");
    virtual void fn_7F06E83C() __asm__("fn_7F06E83C");
    virtual void fn_7F06E6F8() __asm__("fn_7F06E6F8");
    virtual void fn_7F06EA30() __asm__("fn_7F06EA30");
    virtual void Unk7F0748A4() __asm__("Unk7F0748A4__12TUnk7F0741EC");
    virtual void Unk7F0748A8() __asm__("Unk7F0748A8__12TUnk7F0741EC");
    virtual void Unk7F06E5F4() __asm__("fn_7F06E5F4");

    void Unk7F07461C(void *a_pArg) __asm__("fn_7F07461C");

    TUINT8 m_aUnk00[8];
};

void TUnk7F06E174Base::Unk7F06E920(void *a_pArg)
{
    Unk7F07461C(a_pArg);
    Unk7F06E5F4();
}

// Large GUI class whose vtable is lbl_80051B50.
class TUnk7F06E174 : public TUnk7F06E174Base {
public:
    TUnk7F0728C4 *Unk7F06E16C();
    void *Unk7F06EA6C();
    void Unk7F06E14C();
    void Unk7F06E9DC() __asm__("fn_7F06E9DC");

    TUINT8 m_aUnk0C[0x4BC - 0x0C];
    TUnk7F0728C4 m_oUnk4BC;
};

TUnk7F0728C4 *TUnk7F06E174::Unk7F06E16C()
{
    return &m_oUnk4BC;
}

void *TUnk7F06E174::Unk7F06EA6C()
{
    return TNULL;
}

void TUnk7F06E174::Unk7F06E14C()
{
    Unk7F06E9DC();
}

// Derived GUI class whose vtable is lbl_80051C68.
class TUnk7F06EA74 {
public:
    void *Unk7F06F080();
    void Unk7F06EF28(TFLOAT a_fValue) __asm__("fn_7F06EF28");
    void Unk7F06EF6C() __asm__("fn_7F06EF6C");
    void Unk7F06E314(TFLOAT a_fValue) __asm__("fn_7F06E314");

    TUINT8 m_aUnk00[0x4C0];
    TUINT8 m_aUnk4C0[0x618];
};

void *TUnk7F06EA74::Unk7F06F080()
{
    return &m_aUnk4C0;
}

void TUnk7F06EA74::Unk7F06EF28(TFLOAT a_fValue)
{
    Unk7F06EF6C();
    Unk7F06E314(a_fValue);
}

// Derived GUI class whose vtable is lbl_80051D70.
class TUnk7F06F088 : public TUnk7F06E174 {
public:
    TUnk7F0728C4 *Unk7F06F370();
    void Unk7F06F2A0(void *a_pUnk, TINT a_iValue);
};

TUnk7F0728C4 *TUnk7F06F088::Unk7F06F370()
{
    return &m_oUnk4BC;
}

void TUnk7F06F088::Unk7F06F2A0(void *a_pUnk, TINT a_iValue)
{
    m_oUnk4BC.Unk7F06B0BC(a_pUnk, a_iValue);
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

// Grid object whose destructor is fn_7F06F694 (vtable lbl_80051EC8).
class TUnk7F06F694 {
public:
    void *Unk7F06F7C4(TINT a_iRow, TINT a_iCol);

    TUINT8 m_aUnk00[0x5c];
    TINT m_iUnk5C;
    TUINT8 m_aUnk60[0x10];
    void **m_ppUnk70;
};

void *TUnk7F06F694::Unk7F06F7C4(TINT a_iRow, TINT a_iCol)
{
    return m_ppUnk70[a_iRow * m_iUnk5C + a_iCol];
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


TFLOAT TUnk7F0677D4::Unk7F067C9C()
{
    return m_fUnk04 + m_fUnk20 * m_fUnk24;
}

// GUI control base class whose vtable is lbl_80050FE0.
class TUnk7F0683D0 {
public:
    TBOOL Unk7F068F70();
    void Unk7F068E54();
    void Unk7F068F48(TBOOL a_bSet);
    void Unk7F068D50() __asm__("fn_7F068D50");

    TUINT8 m_aUnk00[0x210];
    TUINT32 m_uiUnk210;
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
void T2Vector<TUnk7F0683D0 *, 10>::PushBack(TUnk7F0683D0 * const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <>
void T2Vector<TUnk7F06E174 *, 10>::PushBack(TUnk7F06E174 * const &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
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

void TUnk7F0703CC::Unk7F0704C4(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiUnk168 |= a_uiFlag;
    else
        m_uiUnk168 &= ~a_uiFlag;
}

// GUI class whose vtable is lbl_80052508 (constructors fn_7F071B74 and fn_7F071C4C).
class TUnk7F071B74 {
public:
    void Unk7F072054(void *a_pUnk, TINT a_iValue);
    void Unk7F072078(void *a_pUnk, TINT a_iValue);

    TUINT8 m_aUnk00[0x80];
    TUnk7F06F378 m_oUnk80;
    TUnk7F070970 m_oUnkF8;
    TUINT8 m_uiUnk170;
};

void TUnk7F071B74::Unk7F072054(void *a_pUnk, TINT a_iValue)
{
    m_oUnk80.Unk7F06F410(a_pUnk, a_iValue);
}

void TUnk7F071B74::Unk7F072078(void *a_pUnk, TINT a_iValue)
{
    m_oUnkF8.Unk7F070A08(a_pUnk, a_iValue);
}

void TUnk7F0701C0::Unk7F070264(TUINT32 a_uiFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_uiUnk158 |= a_uiFlag;
    else
        m_uiUnk158 &= ~a_uiFlag;
}

void TUnk7F0701C0::Unk7F07035C(TBOOL a_bSet)
{
    if (a_bSet)
        m_uiUnk158 |= 0x20;
    else
        m_uiUnk158 &= ~0x20;
}

void TUnk7F0683D0::Unk7F068E54()
{
    m_iUnk214 = 0;
    Unk7F068D50();
}

void TUnk7F0683D0::Unk7F068F48(TBOOL a_bSet)
{
    if (a_bSet)
        m_uiUnk210 |= 0x8;
    else
        m_uiUnk210 &= ~0x8;
}

void TUnk7F069934::Unk7F0699CC(TINT a_iValue)
{
    m_iUnk344 = a_iValue;
    Unk7F069B30(m_iUnk340);
}

void TUnk7F06B4D4::Unk7F06C558(void *a_pUnk)
{
    m_pUnkD8 = a_pUnk;
    Unk7F06BD38(-1);
}

void TUnk7F06B4D4::Unk7F06CBB8()
{
    m_oUnk1D4.Unk7F06A074(this);
}

// Returns one of the three global colour tables for the given index.
void *lbl_80135214 __asm__("lbl_80135214");
void *lbl_80135218 __asm__("lbl_80135218");
void *lbl_8013521C __asm__("lbl_8013521C");

void *fn_7F066560(TINT a_iIndex)
{
    switch (a_iIndex) {
    case 0:
        return lbl_80135214;
    case 1:
        return lbl_80135218;
    case 2:
        return lbl_8013521C;
    default:
        return TNULL;
    }
}

// GUI element whose vtable is lbl_80052440 and constructor is fn_7F071360.
class TUnk7F071360 {
public:
    void Unk7F0714B0(TFLOAT a_fValue) __asm__("fn_7F0714B0");
    void Unk7F0718DC() __asm__("fn_7F0718DC");
    void Unk7F18BED0(TFLOAT a_fValue) __asm__("fn_7F18BED0");

    TUINT8 m_aUnk00[0x618];
};

void TUnk7F071360::Unk7F0714B0(TFLOAT a_fValue)
{
    Unk7F0718DC();
    Unk7F18BED0(a_fValue);
}
