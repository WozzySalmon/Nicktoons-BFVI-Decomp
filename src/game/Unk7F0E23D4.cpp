// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFuriousFlora: the TClass object, GetClass, the functions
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

class TUnkFloraProperties {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TINT m_iUnk20;
    TUINT8 m_aUnk24[0x24];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0x78];
    TFLOAT m_fUnkC4;
};

class TUnkFloraHolder {
public:
    TUINT8 m_aUnk00[0x14];
    TUnkFloraProperties *m_pProperties;
};

class AFuriousFlora : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~AFuriousFlora();

    AFuriousFlora() __asm__("fn_7F0E2444");

    TINT Unk7F0E25B4();
    TINT Unk7F0E25C4();
    TFLOAT Unk7F0E2650();
    TFLOAT Unk7F0E2660();
    TFLOAT Unk7F0E2670();
    TINT Unk7F0E2680();
    TFLOAT Unk7F0E2690();
    TFLOAT Unk7F0E26A0();
    TINT Unk7F0E3168();
    TINT Unk7F0E3170();

    TUINT8 m_aUnk[0x74];
    TUnkFloraHolder *m_pUnk78;
    TUINT8 m_aUnk7C[0x184];
};

TClass *AFuriousFlora::GetClass() const { return &ms_oClass; }
TObject *AFuriousFlora::CreateTObject() { return (TObject *)new AFuriousFlora(); }
TObject *AFuriousFlora::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFuriousFlora(); }
void AFuriousFlora::InitialiseClass() {}
void AFuriousFlora::DeinitialiseClass() {}
TClass AFuriousFlora::ms_oClass("AFuriousFlora", &AEnemy::ms_oClass, AFuriousFlora::CreateTObject, AFuriousFlora::CreateTObjectInPlace,
                       AFuriousFlora::InitialiseClass, AFuriousFlora::DeinitialiseClass, 0x10000,
                       sizeof(AFuriousFlora), 16);

AFuriousFlora::~AFuriousFlora() {}

TINT AFuriousFlora::Unk7F0E25B4() { return m_pUnk78->m_pProperties->m_iUnk04; }
TINT AFuriousFlora::Unk7F0E25C4() { return m_pUnk78->m_pProperties->m_iUnk08; }
TFLOAT AFuriousFlora::Unk7F0E2650() { return m_pUnk78->m_pProperties->m_fUnk14; }
TFLOAT AFuriousFlora::Unk7F0E2660() { return m_pUnk78->m_pProperties->m_fUnk18; }
TFLOAT AFuriousFlora::Unk7F0E2670() { return m_pUnk78->m_pProperties->m_fUnk10; }
TINT AFuriousFlora::Unk7F0E2680() { return m_pUnk78->m_pProperties->m_iUnk20; }
TFLOAT AFuriousFlora::Unk7F0E2690() { return m_pUnk78->m_pProperties->m_fUnk48; }
TFLOAT AFuriousFlora::Unk7F0E26A0() { return m_pUnk78->m_pProperties->m_fUnk1C; }
TINT AFuriousFlora::Unk7F0E3168() { return 10; }
TINT AFuriousFlora::Unk7F0E3170() { return 11; }
