// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASam: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

struct TUnk7F116E94Params {
    TUINT8 m_aUnk00[0x18];
    TINT m_iUnk18;
    TINT *m_pUnk1C;
};

class APlayerEntity : public TObject {
public:
    virtual ~APlayerEntity();
    static TClass ms_oClass;

    void Unk7F0C23A4(TUnk7F116E94Params *a_pParams) __asm__("fn_7F0C23A4");
    void Unk7F101590(TFLOAT a_fDelta) __asm__("fn_7F101590");
    void SetState(TINT a_iState) __asm__("fn_7F0C2090");
    TBOOL Unk7F0C471C() __asm__("fn_7F0C471C");
    void Unk7F0FF464() __asm__("fn_7F0FF464");
    void Unk7F0FF594() __asm__("fn_7F0FF594");
    TBOOL Unk7F106240() __asm__("fn_7F106240");
    TINT Unk7F10A0DC(TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F10A0DC");
};

struct TUnk7F116E94Data {
    TUINT8 m_aUnk00[0x04];
    TINT m_iUnk04;
    TINT m_iUnk08;
    TFLOAT m_fUnk0C;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TFLOAT m_fUnk18;
    TFLOAT m_fUnk1C;
    TFLOAT m_fUnk20;
    TFLOAT m_fUnk24;
    TUINT8 m_aUnk28[0x30];
    TFLOAT m_fUnk58;
    TFLOAT m_fUnk5C;
    TFLOAT m_fUnk60;
    TFLOAT m_fUnk64;
    TUINT8 m_aUnk68[0x14];
    TFLOAT m_fUnk7C;
    TUINT8 m_aUnk80[0x4];
    TINT m_iUnk84;
    TINT m_iUnk88;
};

struct TUnk7F116E94Holder {
    TUINT8 m_aUnk00[0x14];
    TUnk7F116E94Data *m_pUnk14;
};

extern const TINT lbl_800648C4[] __asm__("lbl_800648C4");
extern const TINT lbl_800649A8[] __asm__("lbl_800649A8");

struct TUnk7F11704CTarget {
    TUINT8 m_aUnk[0x500];
    void *m_pUnk500;
};
extern TUnk7F11704CTarget *lbl_8007C5F8[] __asm__("lbl_8007C5F8");

class ASam;
class TUnk7F165BF8 {
public:
    TUnk7F165BF8(ASam *a_pOwner) __asm__("fn_7F165BF8");
    TUINT8 m_aUnk[0x1110];
};
class TUnk7F10F4CC {
public:
    TUnk7F10F4CC(ASam *a_pOwner) __asm__("fn_7F10F4CC");
    TUINT8 m_aUnk[0x70];
};

class ASam : public APlayerEntity {
    TDECLARE_CLASS();

public:
    virtual ~ASam();

    ASam() __asm__("fn_7F116F04");

    virtual void Unk7F11712C(TFLOAT a_fDelta);
    virtual void Unk7F116F90(TUnk7F116E94Params *a_pParams);
    virtual TBOOL Unk7F117158();
    virtual TBOOL Unk7F117178();
    virtual TINT Unk7F117948(TINT a_iUnk);
    virtual TBOOL Unk7F117A58();
    virtual TBOOL Unk7F117A78(TINT a_iUnk);
    virtual void Unk7F117AE0();
    virtual TBOOL Unk7F117B04();
    virtual TINT Unk7F118084(TINT a_iUnk);

    virtual TINT Unk7F117198();
    virtual TFLOAT Unk7F1171A8();
    virtual TFLOAT Unk7F1171B8();
    virtual TFLOAT Unk7F1171C8();
    virtual TFLOAT Unk7F1171D8();
    virtual TFLOAT Unk7F1171E8();
    virtual TFLOAT Unk7F1171F8();
    virtual TFLOAT Unk7F117208();
    virtual const TINT *Unk7F117218();
    virtual const TINT *Unk7F117224();
    virtual TINT Unk7F117984(TINT a_iValue);
    virtual TINT Unk7F1179A0(TINT a_iValue);
    virtual TFLOAT Unk7F117A48();
    virtual TINT Unk7F117AB0(TINT a_iValue);
    virtual TINT Unk7F117AC0(TINT a_iValue);
    virtual TINT Unk7F117AD0();
    virtual TINT Unk7F11807C();
    virtual TINT Unk7F1180B0(TINT a_iValue);
    virtual TINT Unk7F11815C();
    virtual TINT Unk7F118164();

    void Unk7F11704C();
    void Unk7F11709C();
    void Unk7F1170E4();
    TBOOL Unk7F11766C();
    TINT Unk7F1178FC();

    TUINT8 m_aUnk04[8];
    TINT16 m_iUnk0C;
    TUINT8 m_aUnk0E[0x6a];
    TUnk7F116E94Holder *m_pUnk78;
    TUINT8 m_aUnk7C[0x15c - 0x7c];
    TUnk7F165BF8 *m_pUnk15C;
    TUnk7F10F4CC *m_pUnk160;
    TUINT8 m_aUnk164[0x1c4 - 0x164];
    TINT8 m_iUnk1C4;
    TUINT8 m_aUnk1C5[0x31b];
    TINT m_iUnk4E0;
    TINT m_iUnk4E4;
    TINT m_iUnk4E8;
    TINT m_iUnk4EC;
    TUnk7F11704CTarget *m_pUnk4F0;
    TUINT8 m_aUnk4F4[0xc];
};

TClass *ASam::GetClass() const { return &ms_oClass; }
TObject *ASam::CreateTObject() { return (TObject *)new ASam(); }
TObject *ASam::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASam(); }
void ASam::InitialiseClass() {}
void ASam::DeinitialiseClass() {}
TClass ASam::ms_oClass("ASam", &APlayerEntity::ms_oClass, ASam::CreateTObject, ASam::CreateTObjectInPlace,
                       ASam::InitialiseClass, ASam::DeinitialiseClass, 0x10000,
                       sizeof(ASam), 16);

ASam::~ASam() {}

TINT ASam::Unk7F117198() { return m_pUnk78->m_pUnk14->m_iUnk04; }
TFLOAT ASam::Unk7F1171A8() { return m_pUnk78->m_pUnk14->m_fUnk0C; }
TFLOAT ASam::Unk7F1171B8() { return m_pUnk78->m_pUnk14->m_fUnk10; }
TFLOAT ASam::Unk7F1171C8() { return m_pUnk78->m_pUnk14->m_fUnk14; }
TFLOAT ASam::Unk7F1171D8() { return m_pUnk78->m_pUnk14->m_fUnk1C; }
TFLOAT ASam::Unk7F1171E8() { return m_pUnk78->m_pUnk14->m_fUnk20; }
TFLOAT ASam::Unk7F1171F8() { return m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT ASam::Unk7F117208() { return m_pUnk78->m_pUnk14->m_fUnk18; }
const TINT *ASam::Unk7F117218() { return lbl_800648C4; }
const TINT *ASam::Unk7F117224() { return lbl_800649A8; }
TINT ASam::Unk7F117984(TINT a_iValue) { return a_iValue == 0x19 || a_iValue == 0x1c; }
TINT ASam::Unk7F1179A0(TINT a_iValue)
{
    switch (a_iValue) {
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x1c:
    case 0x1d:
    case 0x1e:
        return 1;
    default:
        return 0;
    }
}
TFLOAT ASam::Unk7F117A48() { return m_pUnk78->m_pUnk14->m_fUnk7C; }
TINT ASam::Unk7F117AB0(TINT a_iValue) { return a_iValue == 0x1f; }
TINT ASam::Unk7F117AC0(TINT a_iValue) { return a_iValue == 0x1f; }
TINT ASam::Unk7F117AD0() { return m_pUnk78->m_pUnk14->m_iUnk08; }
TINT ASam::Unk7F11807C() { return 2; }
TINT ASam::Unk7F1180B0(TINT a_iValue) { return (TUINT)(a_iValue - 0x54) < 2; }
TINT ASam::Unk7F11815C() { return 4; }
TINT ASam::Unk7F118164() { return 1; }

void ASam::Unk7F11712C(TFLOAT a_fDelta)
{
    if (m_iUnk4EC == 0)
        Unk7F101590(a_fDelta);
}

void ASam::Unk7F116F90(TUnk7F116E94Params *a_pParams)
{
    APlayerEntity::Unk7F0C23A4(a_pParams);
    if (a_pParams->m_iUnk18 > 0)
        m_iUnk4E8 = a_pParams->m_pUnk1C[0];
}

TBOOL ASam::Unk7F117158()
{
    return m_pUnk78->m_pUnk14->m_iUnk88 != 0;
}

TBOOL ASam::Unk7F117178()
{
    return m_pUnk78->m_pUnk14->m_iUnk84 != 0;
}

TINT ASam::Unk7F117948(TINT a_iUnk)
{
    if (m_iUnk1C4 > 3)
        return 0x1d;
    if (a_iUnk == 0x17)
        return 0x1a;
    if (a_iUnk == 0x1a)
        return 0x17;
    return -1;
}

TBOOL ASam::Unk7F117A58()
{
    switch (m_iUnk0C) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        return 1;
    default:
        return 0;
    }
}

TBOOL ASam::Unk7F117A78(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x1f:
    case 0x22:
    case 0x25:
    case 0x28:
        return 1;
    default:
        return 0;
    }
}

void ASam::Unk7F117AE0()
{
    SetState(0x52);
}

TBOOL ASam::Unk7F117B04()
{
    return Unk7F0C471C();
}

TINT ASam::Unk7F118084(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0:
        return 0x54;
    case 1:
        return 0x55;
    default:
        return -1;
    }
}

void ASam::Unk7F11704C()
{
    APlayerEntity::Unk7F0FF464();
    if (m_iUnk4E8 != -1) {
        TUnk7F11704CTarget *pTarget = lbl_8007C5F8[m_iUnk4E8];
        m_pUnk4F0 = pTarget;
        pTarget->m_pUnk500 = this;
    }
}

void ASam::Unk7F11709C()
{
    m_pUnk15C = new TUnk7F165BF8(this);
}

void ASam::Unk7F1170E4()
{
    m_pUnk160 = new TUnk7F10F4CC(this);
}

TBOOL ASam::Unk7F11766C()
{
    return m_iUnk4E4 != 0 && Unk7F106240() != 0;
}

TINT ASam::Unk7F1178FC()
{
    TUnk7F116E94Data *pData = m_pUnk78->m_pUnk14;
    TINT iResult = Unk7F10A0DC(pData->m_fUnk58, pData->m_fUnk5C, pData->m_fUnk64, pData->m_fUnk60 + pData->m_fUnk60);
    if (iResult == 1)
        return 0x1d;
    return 0x17;
}
