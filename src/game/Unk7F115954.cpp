// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASandy: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"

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
    TUINT8 m_aUnk88[0x4];
    TINT m_iUnk8C;
    TINT m_iUnk90;
};

struct TUnk7F115D00 {
    TUINT8 m_aUnk00[0x14];
    TUnk7F115C00 *m_pUnk14;
};

extern const TINT lbl_80064248[] __asm__("lbl_80064248");
extern const TINT lbl_8006432C[] __asm__("lbl_8006432C");

class ASandy;

class TUnk7F165BF8 {
public:
    TUnk7F165BF8(ASandy *a_pOwner) __asm__("fn_7F165BF8");
    TUINT8 m_aUnk[0x1110];
};

class TUnk7F10F4CC {
public:
    TUnk7F10F4CC(ASandy *a_pOwner) __asm__("fn_7F10F4CC");
    TUINT8 m_aUnk[0x70];
};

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
    void Unk7F115B84();
    void Unk7F115BCC();
    TBOOL Unk7F115C14();
    TBOOL Unk7F115C34();
    TBOOL Unk7F116248();
    TINT Unk7F116604(TINT a_iUnk);
    TBOOL Unk7F1166CC(TINT a_iUnk);
    TBOOL Unk7F1166E8(TINT a_iUnk);
    TBOOL Unk7F1167C4();
    TINT Unk7F116C14(TINT a_iUnk);
    TBOOL Unk7F106240() __asm__("fn_7F106240");

    TUINT8 m_aUnk00[0xC];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x78 - 0x0E];
    TUnk7F115D00 *m_pUnk78;
    TUINT8 m_aUnk7C[0x15C - 0x7C];
    TUnk7F165BF8 *m_pUnk15C;
    TUnk7F10F4CC *m_pUnk160;
    TUINT8 m_aUnk164[0x1C4 - 0x164];
    TINT8 m_i8Unk1C4;
    TUINT8 m_aUnk1C5[0x4F0 - 0x1C5];
    TINT m_iUnk4F0;
    TUINT8 m_aUnk4F4[0x4FC - 0x4F4];
};

TClass *ASandy::GetClass() const { return &ms_oClass; }
TObject *ASandy::CreateTObject() { return (TObject *)new ASandy(); }
TObject *ASandy::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASandy(); }
void ASandy::InitialiseClass() {}
void ASandy::DeinitialiseClass() {}
TMatrix44 lbl_800CE1D0(1.0f, 0.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, -1.0f, 0.0f,
                      0.0f, 1.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CE210(-1.0f, 0.0f, 0.0f, 0.0f,
                      0.0f, 1.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, -1.0f, 0.0f,
                      0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CE250(1.0f, 0.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, 1.0f, 0.0f,
                      0.0f, -1.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CE290(-1.0f, 0.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, 1.0f, 0.0f,
                      0.0f, -1.0f, 0.0f, 0.0f,
                      0.0f, 0.0f, 0.0f, 1.0f);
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

void ASandy::Unk7F115B84()
{
    m_pUnk15C = new TUnk7F165BF8(this);
}

void ASandy::Unk7F115BCC()
{
    m_pUnk160 = new TUnk7F10F4CC(this);
}

TBOOL ASandy::Unk7F115C14()
{
    return m_pUnk78->m_pUnk14->m_iUnk90 != 0;
}

TBOOL ASandy::Unk7F115C34()
{
    return m_pUnk78->m_pUnk14->m_iUnk8C != 0;
}

TBOOL ASandy::Unk7F116248()
{
    TBOOL bResult = TFALSE;
    if (m_iUnk4F0 != 0 && Unk7F106240())
        bResult = TTRUE;
    return bResult;
}

TINT ASandy::Unk7F116604(TINT a_iUnk)
{
    if (m_i8Unk1C4 > 3)
        return 0x1d;
    if (a_iUnk == 0x17)
        return 0x1a;
    if (a_iUnk == 0x1a)
        return 0x17;
    return -1;
}

TBOOL ASandy::Unk7F1166CC(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1f: case 0x20:
        return 1;
    default:
        return 0;
    }
}

TBOOL ASandy::Unk7F1166E8(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1f: case 0x20: case 0x23: case 0x26: case 0x29:
        return 1;
    default:
        return 0;
    }
}

TBOOL ASandy::Unk7F1167C4()
{
    switch (m_iUnk0C) {
    case 0x21: case 0x22: case 0x23: case 0x24: case 0x25:
    case 0x26: case 0x27: case 0x28: case 0x29:
        return 1;
    default:
        return 0;
    }
}

TINT ASandy::Unk7F116C14(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0: return 0x57;
    case 1: return 0x58;
    default: return -1;
    }
}
