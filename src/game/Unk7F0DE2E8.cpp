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
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x4];
    TFLOAT m_fUnk2C;
    TINT m_iUnk30;
    TUINT8 m_aUnk34[0xBC - 0x34];
    TFLOAT m_fUnkBC;
    TFLOAT m_fUnkC0;
    TUINT8 m_aUnkC4[0xC8 - 0xC4];
    TFLOAT m_fUnkC8;
    TUINT8 m_aUnkCC[0xD0 - 0xCC];
    TFLOAT m_fUnkD0;
};

class TUnk7F0DE2E8Outer {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DE2E8Inner *m_pUnk14;
};

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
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
    void Unk7F0DF07C();
    TBOOL Unk7F0DEED0();
    void Unk7F0DE968();
    void Unk7F0DEEAC();
    void Unk7F0DEEF0();
    TFLOAT Unk7F0DF474();
    TFLOAT Unk7F0DF510();
    TFLOAT Unk7F0DF520();
    TFLOAT Unk7F0DF530();
    TFLOAT Unk7F0DF540();
    TINT Unk7F0DF66C();

    TUINT8 m_aUnk[0x74];
    TUnk7F0DE2E8Outer *m_pUnk78;
    TUINT8 m_aUnk7C[0x1FC - 0x7C];
    TINT m_iUnk1FC;
    TFLOAT m_fUnk200;
    TUINT8 m_aUnk204[0x210 - 0x204];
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
void ARockMonster::Unk7F0DF07C()
{
    m_iUnk1FC = 0;
    m_fUnk200 = 0.0f;
}
TBOOL ARockMonster::Unk7F0DEED0() { return Unk7F0C471C(); }
void ARockMonster::Unk7F0DE968() { SetState(0x1e); }
void ARockMonster::Unk7F0DEEAC() { SetState(0x20); }
void ARockMonster::Unk7F0DEEF0() { SetState(0x21); }
TFLOAT ARockMonster::Unk7F0DF474() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ARockMonster::Unk7F0DF510() { return m_pUnk78->m_pUnk14->m_fUnkD0; }
TFLOAT ARockMonster::Unk7F0DF520() { return m_pUnk78->m_pUnk14->m_fUnkBC; }
TFLOAT ARockMonster::Unk7F0DF530() { return m_pUnk78->m_pUnk14->m_fUnkC0; }
TFLOAT ARockMonster::Unk7F0DF540() { return m_pUnk78->m_pUnk14->m_fUnkC8; }
TINT ARockMonster::Unk7F0DF66C() { return 6; }
