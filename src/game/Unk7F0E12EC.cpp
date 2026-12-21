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
    TUINT8 m_aUnk34[0xC];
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

    AInsectGuard() __asm__("fn_7F0E1718");

    TUINT8 m_aUnk04[0x74];
    TUnk7F0E1B94 *m_pUnk78;
    TUINT8 m_aUnk7C[0x174];
};

class TUnk7F0E12EC {
public:
    AInsectGuard *m_pOwner;
    TUINT8 m_aUnk04[0xEC];

    TINT Unk7F0E1358() const;
    TINT Unk7F0E136C() const;
    TINT Unk7F0E1380() const;
    TINT Unk7F0E1394() const;
    TINT Unk7F0E13A8() const;
    TFLOAT Unk7F0E14D4() const;
    TFLOAT Unk7F0E14E8() const;
    TFLOAT Unk7F0E14FC() const;
    TINT Unk7F0E1510() const;
};

class TUnk7F0E15B0 {
public:
    AInsectGuard *m_pOwner;
    TUINT8 m_aUnk04[0x48];

    TFLOAT Unk7F0E1660() const;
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
