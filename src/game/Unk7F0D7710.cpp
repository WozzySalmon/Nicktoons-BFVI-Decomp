// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandMonster: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ASandGrunt {
public:
    static TClass ms_oClass;
};

struct TUnk7F0D7CD8Data {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TUINT8 m_aUnk0C[0x0C];
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TINT m_iUnk2C;
    TUINT8 m_aUnk30[0x84];
    TFLOAT m_fUnkB4;
    TFLOAT m_fUnkB8;
    TFLOAT m_fUnBBC;
};

class TUnk7F163B80 {
public:
    void Unk7F163B80() __asm__("fn_7F163B80");
    TBOOL Unk7F164524() __asm__("fn_7F164524");
};

struct TUnk7F0D7CD8Mid {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0D7CD8Data *m_pUnk14;
};

class ASandMonster {
    TDECLARE_CLASS();

public:
    ASandMonster() __asm__("fn_7F0D791C");

    TINT Unk7F0D7CD8() const;
    TINT Unk7F0D7CE8() const;
    TFLOAT Unk7F0D7CF8() const;
    TFLOAT Unk7F0D7D08() const;
    TFLOAT Unk7F0D7D18() const;
    TINT Unk7F0D7D28() const;
    TFLOAT Unk7F0D7D38() const;
    TFLOAT Unk7F0D7D48() const;
    TFLOAT Unk7F0D7D58() const;
    TFLOAT Unk7F0D7D68() const;
    TFLOAT Unk7F0D7D78() const;
    void Unk7F0D82AC(TINT a_iState);
    void Unk7F0D87AC();
    TBOOL Unk7F0D8BBC();
    void Unk7F0D8BD4();
    TBOOL Unk7F0D920C();
    TBOOL Unk7F0D9268();
    void Unk7F0D9294();
    TINT Unk7F0D937C() const;
    TINT Unk7F0D9384() const;
    void Unk7F0C2090(TINT a_iState) __asm__("fn_7F0C2090");
    void Unk7F0DA12C(TINT a_iState) __asm__("fn_7F0DA12C");

    TUINT8 m_aUnk04[0x78];
    TUnk7F0D7CD8Mid *m_pUnk78;
    TUINT8 m_aUnk7C[0xA8];
    TINT m_iUnk124;
    TUINT8 m_aUnk128[0x40];
    TBOOL m_bUnk168;
    TUINT8 m_aUnk16C[0x18C];
    TUnk7F163B80 *m_pUnk2F8;
    TUINT8 m_aUnk2FC[0x4];
    TINT m_iUnk300;
    TUINT8 m_aUnk304[0x18];
};

TClass *ASandMonster::GetClass() const { return &ms_oClass; }
TObject *ASandMonster::CreateTObject() { return (TObject *)new ASandMonster(); }
TObject *ASandMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandMonster(); }
void ASandMonster::InitialiseClass() {}
void ASandMonster::DeinitialiseClass() {}
TClass ASandMonster::ms_oClass("ASandMonster", &ASandGrunt::ms_oClass, ASandMonster::CreateTObject, ASandMonster::CreateTObjectInPlace,
                       ASandMonster::InitialiseClass, ASandMonster::DeinitialiseClass, 0x10000,
                       sizeof(ASandMonster), 16);

TINT ASandMonster::Unk7F0D7CD8() const { return m_pUnk78->m_pUnk14->m_iUnk04; }
TINT ASandMonster::Unk7F0D7CE8() const { return m_pUnk78->m_pUnk14->m_iUnk08; }
TFLOAT ASandMonster::Unk7F0D7CF8() const { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASandMonster::Unk7F0D7D08() const { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ASandMonster::Unk7F0D7D18() const { return m_pUnk78->m_pUnk14->m_fUnk18; }
TINT ASandMonster::Unk7F0D7D28() const { return m_pUnk78->m_pUnk14->m_iUnk2C; }
TFLOAT ASandMonster::Unk7F0D7D38() const { return m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT ASandMonster::Unk7F0D7D48() const { return m_pUnk78->m_pUnk14->m_fUnkB4; }
TFLOAT ASandMonster::Unk7F0D7D58() const { return m_pUnk78->m_pUnk14->m_fUnkB8; }
TFLOAT ASandMonster::Unk7F0D7D68() const { return m_pUnk78->m_pUnk14->m_fUnBBC; }
TFLOAT ASandMonster::Unk7F0D7D78() const { return m_pUnk78->m_pUnk14->m_fUnk24; }
void ASandMonster::Unk7F0D82AC(TINT a_iState) { Unk7F0DA12C(a_iState); }
void ASandMonster::Unk7F0D87AC() { Unk7F0C2090(0x20); }
TBOOL ASandMonster::Unk7F0D8BBC() {
    if (m_iUnk124 <= 0)
        return TTRUE;
    return TFALSE;
}
void ASandMonster::Unk7F0D8BD4() {}
TBOOL ASandMonster::Unk7F0D920C() {
    if (m_bUnk168 != TFALSE) {
        m_bUnk168 = TFALSE;
        return TTRUE;
    }
    return TFALSE;
}
TBOOL ASandMonster::Unk7F0D9268() { return m_pUnk2F8->Unk7F164524() == TFALSE; }
void ASandMonster::Unk7F0D9294() { m_pUnk2F8->Unk7F163B80(); }
TINT ASandMonster::Unk7F0D937C() const { return 2; }
TINT ASandMonster::Unk7F0D9384() const { return m_iUnk300; }
