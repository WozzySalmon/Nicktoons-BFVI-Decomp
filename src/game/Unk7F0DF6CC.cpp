// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVolcanicGruntMelee: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGruntMelee : public TObject {
public:
    virtual ~ASandGruntMelee();
    static TClass ms_oClass;
};

class TUnk7F0E0980;

class TUnk7F0E09A0 {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TUINT8 *m_pUnk20;
    TUINT8 m_aUnk24[0x18];
    TFLOAT m_fUnk3C;
    TUINT8 m_aUnk40[0x8];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x20];
    TINT m_iUnk6C;
};

class TUnk7F0E0980 {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0E09A0 *m_pUnk14;
};

class AVolcanicGruntMelee : public ASandGruntMelee {
    TDECLARE_CLASS();

public:
    virtual ~AVolcanicGruntMelee();

    AVolcanicGruntMelee() __asm__("fn_7F0E06E8");

    virtual TINT Unk7F0E0980();
    virtual TINT Unk7F0E0990();
    virtual TFLOAT Unk7F0E09A0();
    virtual TFLOAT Unk7F0E09B0();
    virtual TFLOAT Unk7F0E09C0();
    virtual TINT Unk7F0E09D0();
    virtual TFLOAT Unk7F0E09E0();
    virtual TFLOAT Unk7F0E09F0();
    virtual TFLOAT Unk7F0E0A00();
    virtual TINT Unk7F0E0AAC();

    TUINT8 m_aUnk04[0x74];
    TUnk7F0E0980 *m_pUnk78;
    TUINT8 m_aUnk7C[0x1b4];
};

class TUnk7F0DF6CC {
public:
    TINT Unk7F0DF8D0();

    AVolcanicGruntMelee *m_pUnk00;
};

TClass *AVolcanicGruntMelee::GetClass() const { return &ms_oClass; }
TObject *AVolcanicGruntMelee::CreateTObject() { return (TObject *)new AVolcanicGruntMelee(); }
TObject *AVolcanicGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVolcanicGruntMelee(); }
void AVolcanicGruntMelee::InitialiseClass() {}
void AVolcanicGruntMelee::DeinitialiseClass() {}
TClass AVolcanicGruntMelee::ms_oClass("AVolcanicGruntMelee", &ASandGruntMelee::ms_oClass, AVolcanicGruntMelee::CreateTObject, AVolcanicGruntMelee::CreateTObjectInPlace,
                       AVolcanicGruntMelee::InitialiseClass, AVolcanicGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(AVolcanicGruntMelee), 16);

AVolcanicGruntMelee::~AVolcanicGruntMelee() {}

TINT AVolcanicGruntMelee::Unk7F0E0980() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT AVolcanicGruntMelee::Unk7F0E0990() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT AVolcanicGruntMelee::Unk7F0E09A0() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT AVolcanicGruntMelee::Unk7F0E09B0() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT AVolcanicGruntMelee::Unk7F0E09C0() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT AVolcanicGruntMelee::Unk7F0E09D0() { return (TINT)m_pUnk78->m_pUnk14->m_pUnk20; }
TFLOAT AVolcanicGruntMelee::Unk7F0E09E0() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT AVolcanicGruntMelee::Unk7F0E09F0() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT AVolcanicGruntMelee::Unk7F0E0A00() { return m_pUnk78->m_pUnk14->m_fUnk3C * m_pUnk78->m_pUnk14->m_fUnk3C; }
TINT AVolcanicGruntMelee::Unk7F0E0AAC() { return 7; }

TINT TUnk7F0DF6CC::Unk7F0DF8D0() { return m_pUnk00->m_pUnk78->m_pUnk14->m_iUnk6C; }
