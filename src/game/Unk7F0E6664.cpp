// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADamnBird: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemy {
public:
    static TClass ms_oClass;
};

class TUnk7F0E6664Data {
public:
    TUINT8 m_aUnk00[0x4];   // 0x00..0x03
    void *m_pUnk04;         // 0x04
    void *m_pUnk08;         // 0x08
    TUINT8 m_aUnk0C[0x4];   // 0x0C..0x0F
    TFLOAT m_fUnk10;        // 0x10
    TFLOAT m_fUnk14;        // 0x14
    TFLOAT m_fUnk18;        // 0x18
    TFLOAT m_fUnk1C;        // 0x1C
    void *m_pUnk20;         // 0x20
    TUINT8 m_aUnk24[0x18];  // 0x24..0x3B
    TFLOAT m_fUnk3C;        // 0x3C
    TUINT8 m_aUnk40[0x8];   // 0x40..0x47
    TFLOAT m_fUnk48;        // 0x48
    TUINT8 m_aUnk4C[0x28];  // 0x4C..0x73
    TFLOAT m_fUnk74;        // 0x74
};

class TUnk7F0E6664TypeData {
public:
    TUINT8 m_aUnk00[0x14];         // 0x00..0x13
    TUnk7F0E6664Data *m_pUnk14;    // 0x14
};

class ADamnBird {
    TDECLARE_CLASS();

public:
    ADamnBird() __asm__("fn_7F0E66D4");

    TFLOAT Unk7F0E6D48();
    void *Unk7F0E6D50();
    void *Unk7F0E6D60();
    TFLOAT Unk7F0E6DEC();
    TFLOAT Unk7F0E6DFC();
    TFLOAT Unk7F0E6E0C();
    void *Unk7F0E6E1C();
    TFLOAT Unk7F0E6E2C();
    TFLOAT Unk7F0E6E3C();
    TFLOAT Unk7F0E6E4C();
    TFLOAT Unk7F0E6E5C();
    TINT Unk7F0E6F08();

private:
    TUINT8 m_aUnk00[0x6c];           // 0x00..0x6B
    TFLOAT m_fUnk6C;                 // 0x6C
    TUINT8 m_aUnk70[0x8];            // 0x70..0x77
    TUnk7F0E6664TypeData *m_pUnk78;  // 0x78
    TUINT8 m_aUnk7C[0x180];          // 0x7C..0x1FB
};

TClass *ADamnBird::GetClass() const { return &ms_oClass; }
TObject *ADamnBird::CreateTObject() { return (TObject *)new ADamnBird(); }
TObject *ADamnBird::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADamnBird(); }
void ADamnBird::InitialiseClass() {}
void ADamnBird::DeinitialiseClass() {}
TClass ADamnBird::ms_oClass("ADamnBird", &AEnemy::ms_oClass, ADamnBird::CreateTObject, ADamnBird::CreateTObjectInPlace,
                       ADamnBird::InitialiseClass, ADamnBird::DeinitialiseClass, 0x10000,
                       sizeof(ADamnBird), 16);

TFLOAT ADamnBird::Unk7F0E6D48() { return m_fUnk6C; }

void *ADamnBird::Unk7F0E6D50() { return m_pUnk78->m_pUnk14->m_pUnk04; }

void *ADamnBird::Unk7F0E6D60() { return m_pUnk78->m_pUnk14->m_pUnk08; }

TFLOAT ADamnBird::Unk7F0E6DEC() { return m_pUnk78->m_pUnk14->m_fUnk14; }

TFLOAT ADamnBird::Unk7F0E6DFC() { return m_pUnk78->m_pUnk14->m_fUnk18; }

TFLOAT ADamnBird::Unk7F0E6E0C() { return m_pUnk78->m_pUnk14->m_fUnk10; }

void *ADamnBird::Unk7F0E6E1C() { return m_pUnk78->m_pUnk14->m_pUnk20; }

TFLOAT ADamnBird::Unk7F0E6E2C() { return m_pUnk78->m_pUnk14->m_fUnk48; }

TFLOAT ADamnBird::Unk7F0E6E3C() { return m_pUnk78->m_pUnk14->m_fUnk1C; }

TFLOAT ADamnBird::Unk7F0E6E4C() { return m_pUnk78->m_pUnk14->m_fUnk74; }

TFLOAT ADamnBird::Unk7F0E6E5C()
{
    TFLOAT fValue = m_pUnk78->m_pUnk14->m_fUnk3C;
    return fValue * fValue;
}

TINT ADamnBird::Unk7F0E6F08() { return 12; }
