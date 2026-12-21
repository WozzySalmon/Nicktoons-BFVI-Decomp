// Stub written by tools/gen_class_stubs.py: only the registration of
// class ARockMonster: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

extern TUINT8 lbl_800CD7C0[0x14];

class TUnk7F0DE2E8Inner {
public:
    TUINT8 m_aUnk00[0x4];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x4];
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TUINT8 m_aUnk1C[0x4];
    TFLOAT m_fUnk20;
    TUINT8 m_aUnk24[0x8];
    TFLOAT m_fUnk2C;
    TINT m_iUnk30;
};

class TUnk7F0DE2E8Outer {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DE2E8Inner *m_pUnk14;
};

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    static TClass ms_oClass;
};

class ARockMonster : public AEnemy {
    TDECLARE_CLASS();

public:
    virtual ~ARockMonster() {};

    ARockMonster() __asm__("fn_7F0DE358");

    void *Unk7F0DEE04();
    TFLOAT Unk7F0DEF90();
    TINT Unk7F0DF388();
    TINT Unk7F0DF398();
    TFLOAT Unk7F0DF424();
    TFLOAT Unk7F0DF434();
    TFLOAT Unk7F0DF444();
    TFLOAT Unk7F0DF454();
    TINT Unk7F0DF464();
    TINT Unk7F0DF66C();

    TUINT8 m_aUnk[0x74];
    TUnk7F0DE2E8Outer *m_pUnk78;
    TUINT8 m_aUnk7C[0x194];
};

TClass *ARockMonster::GetClass() const { return &ms_oClass; }
TObject *ARockMonster::CreateTObject() { return (TObject *)new ARockMonster(); }
TObject *ARockMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ARockMonster(); }
void ARockMonster::InitialiseClass() {}
void ARockMonster::DeinitialiseClass() {}
TClass ARockMonster::ms_oClass("ARockMonster", &AEnemy::ms_oClass, ARockMonster::CreateTObject, ARockMonster::CreateTObjectInPlace,
                       ARockMonster::InitialiseClass, ARockMonster::DeinitialiseClass, 0x10000,
                       sizeof(ARockMonster), 16);

void *ARockMonster::Unk7F0DEE04() { return lbl_800CD7C0; }
TFLOAT ARockMonster::Unk7F0DEF90() { return m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT ARockMonster::Unk7F0DF388() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ARockMonster::Unk7F0DF398() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ARockMonster::Unk7F0DF424() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ARockMonster::Unk7F0DF434() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ARockMonster::Unk7F0DF444() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ARockMonster::Unk7F0DF454() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TINT ARockMonster::Unk7F0DF464() { return m_pUnk78->m_pUnk14->m_iUnk30; }
TINT ARockMonster::Unk7F0DF66C() { return 6; }
