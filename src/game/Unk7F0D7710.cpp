// Registers class ASandMonster.
// Partly decompiled: some class layouts may still be placeholders of the right size.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/ASandMonster.h"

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
    void Unk7F163BA0(TFLOAT a_fValue) __asm__("fn_7F163BA0");
    TBOOL Unk7F164524() __asm__("fn_7F164524");
    TBOOL Unk7F1640E8() __asm__("fn_7F1640E8");
    void Unk7F164048(const TVector4 &a_rVec) __asm__("fn_7F164048");
};

struct TUnk7F0D7CD8Mid {
    TUINT8 m_aUnk00[0x14];
    TUnk7F0D7CD8Data *m_pUnk14;
};

struct TUnk7F0D7CFlags {
    TUINT32 m_uiFlags;
};

class ASandMonster;

class TUnk7F0D93E4 {
public:
    TUnk7F0D93E4(ASandMonster *a_pOwner) __asm__("__21ASandMonsterBehaviourP11ABaseEntity");
    TUINT8 m_aUnk[0xF0];
};

class TUnk7F0D98B4 {
public:
    TUnk7F0D98B4(ASandMonster *a_pOwner) __asm__("__20ASandMonsterScheduleP11ABaseEntity");
    TUINT8 m_aUnk[0x4C];
};

class TUnkObj;
struct TUnk158;
class TUnk7F0BE9A4;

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

void ASandMonster::Unk7F0D7C48() { m_pUnk15C = new TUnk7F0D93E4(this); }
void ASandMonster::Unk7F0D7C90() { m_pUnk160 = new TUnk7F0D98B4(this); }


void ASandMonster::Unk7F0D82CC(TFLOAT a_fDeltaTime) {
    if (m_pUnk2F8 != TNULL)
        m_pUnk2F8->Unk7F163BA0(a_fDeltaTime);
    Unk7F0D9E14(a_fDeltaTime);
}

void ASandMonster::Unk7F0D8B6C(TINT a_iState) {
    m_iUnk300 = a_iState;
    if (a_iState == 0)
        m_iUnk124 = Unk7F0D7CE8();
}

void ASandMonster::Unk7F0D8610() {
    if (Unk7F0D9384() != 0)
        Unk7F0C2090(0x20);
    else
        Unk7F0C2090(0);
}

TBOOL ASandMonster::Unk7F0D8674(TFLOAT a_fValue) {
    if (Unk7F0D9384() == 0)
        return Unk7F0CE514(a_fValue);
    return TTRUE;
}

void ASandMonster::Unk7F0D92B8() { m_pUnk2F8->Unk7F164048(m_vUnk40); }

TBOOL ASandMonster::Unk7F0D9234() {
    if (m_pUnk2F8 != TNULL)
        return m_pUnk2F8->Unk7F1640E8();
    return TTRUE;
}
