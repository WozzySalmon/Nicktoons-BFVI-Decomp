// Stub written by tools/gen_class_stubs.py: only the registration of
// class AInsectGuard: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    static TClass ms_oClass;
};

class TUnk7F0E1B94Data {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    void *m_pUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
    TFLOAT m_fUnk3C;
    TINT m_iUnk40;
    TINT m_iUnk44;
    TFLOAT m_fUnk48;
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
    TFLOAT m_fUnk74;
};

class TUnk7F0E1B94 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E1B94Data *m_pUnk14;
};

class AInsectGuard : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AInsectGuard();
    virtual TINT Unk7F0E1B94();
    virtual TINT Unk7F0E1BA4();
    virtual TFLOAT Unk7F0E1C30();
    virtual TFLOAT Unk7F0E1C40();
    virtual TFLOAT Unk7F0E1C50();
    virtual void *Unk7F0E1C60();
    virtual TFLOAT Unk7F0E1C70();
    virtual TFLOAT Unk7F0E1C80();
    virtual TFLOAT Unk7F0E1C90();
    virtual TINT Unk7F0E1D4C();
    virtual void Unk7F0E19C8();
    virtual void Unk7F0E1A4C();
    virtual TBOOL Unk7F0E1A70();
    virtual void Unk7F0E1A90();
    virtual TBOOL Unk7F0E1AB4();
    virtual TFLOAT Unk7F0E1CA0();

    AInsectGuard() __asm__("fn_7F0E1718");

    TUINT8 m_aUnk04[0x74];
    TUnk7F0E1B94 *m_pUnk78;
    TUINT8 m_aUnk7C[0x174];
};

class TUnkRootData {
public:
    AInsectGuard *m_pOwner;
    TINT m_iUnk04;
};

class TUnk7F0DC700 : public TUnkRootData {
public:
    virtual ~TUnk7F0DC700();
};

class TUnk7F0DCA70 : public TUnkRootData {
public:
    virtual ~TUnk7F0DCA70();
    void *Unk7F0DCE10(TINT a_i) __asm__("fn_7F0DCE10");
};

class TUnk7F0E12EC : public TUnk7F0DC700 {
public:
    virtual ~TUnk7F0E12EC();
    virtual void Unk7F0CF3C8() __asm__("fn_7F0CF3C8");
    virtual void Unk7F0CF254() __asm__("fn_7F0CF254");
    virtual void Unk7F0D2AA0() __asm__("fn_7F0D2AA0");
    virtual void Unk7F0CFDD0() __asm__("fn_7F0CFDD0");
    virtual void Unk7F0D0220() __asm__("fn_7F0D0220");
    virtual void Unk7F0D02F0() __asm__("fn_7F0D02F0");
    virtual void Unk7F0DC76C() __asm__("fn_7F0DC76C");
    virtual void Unk7F0CF904() __asm__("fn_7F0CF904");
    virtual void Unk7F0D0038() __asm__("fn_7F0D0038");
    virtual void Unk7F0D2ACC() __asm__("fn_7F0D2ACC");
    virtual void Unk7F0D17C8() __asm__("fn_7F0D17C8");
    virtual void Unk7F15F604() __asm__("fn_7F15F604");
    virtual void Unk7F15FD00() __asm__("fn_7F15FD00");
    virtual void Unk7F15EF58() __asm__("fn_7F15EF58");
    virtual void Unk7F15FE18() __asm__("fn_7F15FE18");
    virtual void Unk7F0CFCE4() __asm__("fn_7F0CFCE4");
    virtual void Unk7F0D00C8() __asm__("fn_7F0D00C8");
    virtual void Unk7F15EFB8() __asm__("fn_7F15EFB8");
    virtual void Unk7F0D2B0C() __asm__("fn_7F0D2B0C");
    virtual TFLOAT Unk7F0E14D4() const;
    virtual TFLOAT Unk7F0E14E8() const;
    virtual TFLOAT Unk7F0E14FC() const;
    virtual void Unk7F0D132C() __asm__("fn_7F0D132C");
    virtual void Unk7F0D0D40() __asm__("fn_7F0D0D40");
    virtual void Unk7F0E13BC() __asm__("fn_7F0E13BC");
    virtual void Unk7F0E1428() __asm__("fn_7F0E1428");
    virtual void Unk7F0E1494() __asm__("fn_7F0E1494");
    virtual void Unk7F15F760() __asm__("fn_7F15F760");
    virtual void Unk7F0D2230() __asm__("fn_7F0D2230");
    virtual void Unk7F0D0E74() __asm__("fn_7F0D0E74");
    virtual TINT Unk7F0E1394() const;
    virtual void Unk7F0D0F08() __asm__("fn_7F0D0F08");
    virtual void Unk7F0DA8C4() __asm__("fn_7F0DA8C4");
    virtual void Unk7F0DA900() __asm__("fn_7F0DA900");
    virtual void Unk7F0D0C30() __asm__("fn_7F0D0C30");
    virtual TINT Unk7F0E1358() const;
    virtual TINT Unk7F0E136C() const;
    virtual TINT Unk7F0E1380() const;
    virtual void Unk7F0E1524() __asm__("fn_7F0E1524");
    virtual TINT Unk7F0E13A8() const;
    virtual void Unk7F0D06F8() __asm__("fn_7F0D06F8");
    virtual TINT Unk7F0E1510() const;

    TUINT8 m_aUnk0C[0xE4];
};

class TUnk7F0E15B0 : public TUnk7F0DCA70 {
public:
    virtual ~TUnk7F0E15B0();
    virtual void Unk7F160544() __asm__("fn_7F160544");
    virtual void Unk7F1604B0() __asm__("fn_7F1604B0");
    virtual void Unk7F0D4328() __asm__("fn_7F0D4328");
    virtual void Unk7F0C4B9C() __asm__("fn_7F0C4B9C");
    virtual void *Unk7F0E1688(TINT a_i);
    virtual void Unk7F0D41F4() __asm__("fn_7F0D41F4");
    virtual void Unk7F161390() __asm__("fn_7F161390");
    virtual void Unk7F0DCB2C() __asm__("fn_7F0DCB2C");
    virtual void Unk7F0DCCD8() __asm__("fn_7F0DCCD8");
    virtual void Unk7F0D3E94() __asm__("fn_7F0D3E94");
    virtual void Unk7F0DADB8() __asm__("fn_7F0DADB8");
    virtual void Unk7F0E161C() __asm__("fn_7F0E161C");
    virtual TFLOAT Unk7F0E1660() const;
    virtual TFLOAT Unk7F0E1674() const;
    virtual void Unk7F0DAD0C() __asm__("fn_7F0DAD0C");

    TUINT8 m_aUnk0C[0x40];
};

TClass *AInsectGuard::GetClass() const { return &ms_oClass; }
TObject *AInsectGuard::CreateTObject() { return (TObject *)new AInsectGuard(); }
TObject *AInsectGuard::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AInsectGuard(); }
void AInsectGuard::InitialiseClass() {}
void AInsectGuard::DeinitialiseClass() {}
TClass AInsectGuard::ms_oClass("AInsectGuard", &AEnemy::ms_oClass, AInsectGuard::CreateTObject, AInsectGuard::CreateTObjectInPlace,
                       AInsectGuard::InitialiseClass, AInsectGuard::DeinitialiseClass, 0x10000,
                       sizeof(AInsectGuard), 16);

AInsectGuard::~AInsectGuard() {}

TINT AInsectGuard::Unk7F0E1B94() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT AInsectGuard::Unk7F0E1BA4() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT AInsectGuard::Unk7F0E1C30() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT AInsectGuard::Unk7F0E1C40() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT AInsectGuard::Unk7F0E1C50() { return m_pUnk78->m_pUnk14->m_fUnk10; }
void *AInsectGuard::Unk7F0E1C60() { return m_pUnk78->m_pUnk14->m_pUnk20; }
TFLOAT AInsectGuard::Unk7F0E1C70() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT AInsectGuard::Unk7F0E1C80() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT AInsectGuard::Unk7F0E1C90() { return m_pUnk78->m_pUnk14->m_fUnk74; }
TINT AInsectGuard::Unk7F0E1D4C() { return 9; }

TINT TUnk7F0E12EC::Unk7F0E1358() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk68; }
TINT TUnk7F0E12EC::Unk7F0E136C() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk6C; }
TINT TUnk7F0E12EC::Unk7F0E1380() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk70; }
TINT TUnk7F0E12EC::Unk7F0E1394() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk40; }
TINT TUnk7F0E12EC::Unk7F0E13A8() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk44; }
TFLOAT TUnk7F0E12EC::Unk7F0E14D4() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0E12EC::Unk7F0E14E8() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E12EC::Unk7F0E14FC() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT TUnk7F0E12EC::Unk7F0E1510() const { return m_pOwner->m_pUnk78->m_pUnk14->m_iUnk4C; }
TFLOAT TUnk7F0E15B0::Unk7F0E1660() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk30; }
TFLOAT TUnk7F0E15B0::Unk7F0E1674() const { return m_pOwner->m_pUnk78->m_pUnk14->m_fUnk34; }
void *TUnk7F0E15B0::Unk7F0E1688(TINT a_i) { return Unk7F0DCE10(a_i); }
TUnk7F0E15B0::~TUnk7F0E15B0() {}
TUnk7F0E12EC::~TUnk7F0E12EC() {}
void AInsectGuard::Unk7F0E19C8() { Unk7F0C2090(0x13); }
void AInsectGuard::Unk7F0E1A4C() { Unk7F0C2090(1); }
TBOOL AInsectGuard::Unk7F0E1A70() { return Unk7F0C471C(); }
void AInsectGuard::Unk7F0E1A90() { Unk7F0C2090(0x15); }
TBOOL AInsectGuard::Unk7F0E1AB4() { return Unk7F0C471C(); }
TFLOAT AInsectGuard::Unk7F0E1CA0() { return m_pUnk78->m_pUnk14->m_fUnk3C * m_pUnk78->m_pUnk14->m_fUnk3C; }
