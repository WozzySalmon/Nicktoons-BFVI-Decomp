// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandy: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerEntity {
public:
    static TClass ms_oClass;
};

struct TUnk7F115D00;

struct TUnk7F115C00 {
    TUINT8 m_aUnk00[0xC];
    TINT m_iUnk0C;
    TFLOAT m_fUnk10;
    TUINT8 m_aUnk14[0x4];
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x54];
    TFLOAT m_fUnk84;
};

struct TUnk7F115D00 {
    TUINT8 m_aUnk00[0x14];
    TUnk7F115C00 *m_pUnk14;
};

extern const TINT lbl_80064248[] __asm__("lbl_80064248");
extern const TINT lbl_8006432C[] __asm__("lbl_8006432C");

class ASandy {
    TDECLARE_CLASS();

public:
    ASandy() __asm__("fn_7F1159C4");

    TFLOAT Unk7F115CB8();
    TFLOAT Unk7F115CC8();
    TFLOAT Unk7F115CD8();
    TFLOAT Unk7F115CE8();
    TFLOAT Unk7F115CF8();
    TFLOAT Unk7F115D08();
    TFLOAT Unk7F115D18();
    const TINT *Unk7F115D28();
    const TINT *Unk7F115D34();
    TINT Unk7F115D40();
    TBOOL Unk7F116640(TINT a_iUnk);
    TBOOL Unk7F11665C(TINT a_iUnk);
    TBOOL Unk7F116678(TINT a_iUnk);
    TBOOL Unk7F116694(TINT a_iUnk);
    TBOOL Unk7F1166B0(TINT a_iUnk);
    TFLOAT Unk7F1167B4();
    TINT Unk7F116C0C();
    TBOOL Unk7F116C40(TINT a_iUnk);
    TINT Unk7F116E2C();
    TINT Unk7F116E34();

    TUINT8 m_aUnk00[0x78];
    TUnk7F115D00 *m_pUnk78;
    TUINT8 m_aUnk7C[0x480];
};

TClass *ASandy::GetClass() const { return &ms_oClass; }
TObject *ASandy::CreateTObject() { return (TObject *)new ASandy(); }
TObject *ASandy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandy(); }
void ASandy::InitialiseClass() {}
void ASandy::DeinitialiseClass() {}
TClass ASandy::ms_oClass("ASandy", &APlayerEntity::ms_oClass, ASandy::CreateTObject, ASandy::CreateTObjectInPlace,
                       ASandy::InitialiseClass, ASandy::DeinitialiseClass, 0x10000,
                       sizeof(ASandy), 16);

TFLOAT ASandy::Unk7F115CB8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TFLOAT ASandy::Unk7F115CC8() { return m_pUnk78->m_pUnk14->m_fUnk18; }
TFLOAT ASandy::Unk7F115CD8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASandy::Unk7F115CE8() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ASandy::Unk7F115CF8() { return m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT ASandy::Unk7F115D08() { return m_pUnk78->m_pUnk14->m_fUnk2C; }
TFLOAT ASandy::Unk7F115D18() { return m_pUnk78->m_pUnk14->m_fUnk20; }
const TINT *ASandy::Unk7F115D28() { return lbl_80064248; }
const TINT *ASandy::Unk7F115D34() { return lbl_8006432C; }
TINT ASandy::Unk7F115D40() { return m_pUnk78->m_pUnk14->m_iUnk0C; }
TBOOL ASandy::Unk7F116640(TINT a_iUnk) { return a_iUnk == 0x19 || a_iUnk == 0x1c; }
TBOOL ASandy::Unk7F11665C(TINT a_iUnk) {
    switch (a_iUnk) {
    case 0x17: case 0x18: case 0x19: case 0x1a:
    case 0x1b: case 0x1c: case 0x1d: case 0x1e:
        return 1;
    default:
        return 0;
    }
}
TBOOL ASandy::Unk7F116678(TINT a_iUnk) {
    switch (a_iUnk) {
    case 0x1f: case 0x20:
        return 1;
    default:
        return 0;
    }
}
TBOOL ASandy::Unk7F116694(TINT a_iUnk) {
    switch (a_iUnk) {
    case 0x1f: case 0x20:
        return 1;
    default:
        return 0;
    }
}
TBOOL ASandy::Unk7F1166B0(TINT a_iUnk) {
    switch (a_iUnk) {
    case 0x1f: case 0x20:
        return 1;
    default:
        return 0;
    }
}
TFLOAT ASandy::Unk7F1167B4() { return m_pUnk78->m_pUnk14->m_fUnk84; }
TINT ASandy::Unk7F116C0C() { return 2; }
TBOOL ASandy::Unk7F116C40(TINT a_iUnk) { return a_iUnk == 0x57 || a_iUnk == 0x58; }
TINT ASandy::Unk7F116E2C() { return 3; }
TINT ASandy::Unk7F116E34() { return 1; }
