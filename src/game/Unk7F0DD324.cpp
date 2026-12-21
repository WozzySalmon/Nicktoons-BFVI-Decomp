// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATurfGruntMelee: the TClass object, GetClass, the functions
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

class TUnk7F0DD324Data {
public:
    TUINT8 m_aUnk00[0x4];
    TUINT32 m_uiUnk04;
    TUINT32 m_uiUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TUINT32 m_uiUnk20;
    TUINT8 m_aUnk24[0x24];
    TFLOAT m_fUnk48;
    TUINT8 m_aUnk4C[0xa0 - 0x4c];
    TFLOAT m_fUnkA0;
};

class TUnk7F0DD324Ref {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DD324Data *m_pUnk14;
};

class ATurfGruntMelee {
    TDECLARE_CLASS();

public:
    ATurfGruntMelee() __asm__("fn_7F0DD394");

    TUINT32 Unk7F0DD578();
    TUINT32 Unk7F0DD588();
    TFLOAT Unk7F0DD598();
    TFLOAT Unk7F0DD5A8();
    TFLOAT Unk7F0DD5B8();
    TUINT32 Unk7F0DD5C8();
    TFLOAT Unk7F0DD5D8();
    TFLOAT Unk7F0DD5E8();
    TFLOAT Unk7F0DD5F8();
    TINT Unk7F0DD8EC();

    TUINT8 m_aUnk[0x78];
    TUnk7F0DD324Ref *m_pUnk78;
    TUINT8 m_aUnk7C[0x190];
};

TClass *ATurfGruntMelee::GetClass() const { return &ms_oClass; }
TObject *ATurfGruntMelee::CreateTObject() { return (TObject *)new ATurfGruntMelee(); }
TObject *ATurfGruntMelee::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfGruntMelee(); }
void ATurfGruntMelee::InitialiseClass() {}
void ATurfGruntMelee::DeinitialiseClass() {}
TClass ATurfGruntMelee::ms_oClass("ATurfGruntMelee", &AEnemy::ms_oClass, ATurfGruntMelee::CreateTObject, ATurfGruntMelee::CreateTObjectInPlace,
                       ATurfGruntMelee::InitialiseClass, ATurfGruntMelee::DeinitialiseClass, 0x10000,
                       sizeof(ATurfGruntMelee), 16);

TUINT32 ATurfGruntMelee::Unk7F0DD578() { return m_pUnk78->m_pUnk14->m_uiUnk04; }
TUINT32 ATurfGruntMelee::Unk7F0DD588() { return m_pUnk78->m_pUnk14->m_uiUnk08; }
TFLOAT ATurfGruntMelee::Unk7F0DD598() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ATurfGruntMelee::Unk7F0DD5A8() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ATurfGruntMelee::Unk7F0DD5B8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TUINT32 ATurfGruntMelee::Unk7F0DD5C8() { return m_pUnk78->m_pUnk14->m_uiUnk20; }
TFLOAT ATurfGruntMelee::Unk7F0DD5D8() { return m_pUnk78->m_pUnk14->m_fUnk48; }
TFLOAT ATurfGruntMelee::Unk7F0DD5E8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ATurfGruntMelee::Unk7F0DD5F8() { return m_pUnk78->m_pUnk14->m_fUnkA0; }
TINT ATurfGruntMelee::Unk7F0DD8EC() { return 3; }
