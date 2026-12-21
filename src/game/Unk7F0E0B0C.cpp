// Stub written by tools/gen_class_stubs.py: only the registration of
// class AVolcanicGruntMissile: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class AVolcanicGruntMissile;

class TAnimation {
public:
    TINT GetNode(const TCHAR *a_pName) __asm__("fn_7F0269B4");
};

class TModelInstance {
public:
    TUINT8 m_aUnk00[0xC];
    TAnimation *m_pAnimation;
};

class TUnk7F0E1110Target {
public:
    TUINT8 m_aUnk00[0x54];
    TINT m_iUnk54;
    TINT m_iUnk58;
    TINT m_iUnk5C;
    TFLOAT m_fUnk60;
};

class TUnk7F0E12EC {
public:
    TUnk7F0E12EC(AVolcanicGruntMissile *a_pOwner) __asm__("__12TUnk7F0E12EC");
    TUINT8 m_aUnk[0xF0];
};

class TUnk7F0E15B0 {
public:
    TUnk7F0E15B0(AVolcanicGruntMissile *a_pOwner) __asm__("__12TUnk7F0E15B0");
    TUINT8 m_aUnk[0x4C];
};

class ASandGruntMissile : public TObject {
public:
    virtual ~ASandGruntMissile();
    ASandGruntMissile() __asm__("fn_7F0DBAA0");
    void Unk7F0CC740() __asm__("fn_7F0CC740");
    void Unk7F0CC7D0() __asm__("fn_7F0CC7D0");
    static TClass ms_oClass;
};

struct TGruntMissileData {
    TUINT8 m_aUnk00[0x4];
    TUINT32 m_u04;
    TUINT32 m_u08;
    TVector4 *m_pVec0C;
    TFLOAT m_f10;
    TFLOAT m_f14;
    TFLOAT m_f18;
    TFLOAT m_f1c;
    TUINT32 m_u20;
    TFLOAT m_f24;
    TFLOAT m_f28;
    TFLOAT m_f2c;
    TFLOAT m_f30;
    TFLOAT m_f34;
    TUINT8 m_aUnk38[0x4];
    TFLOAT m_f3c;
    TUINT32 m_u40;
    TUINT32 m_u44;
    TFLOAT m_f48;
    TUINT32 m_u4c;
    TFLOAT m_f50;
    TFLOAT m_f54;
    TFLOAT m_f58;
    TFLOAT m_f5c;
    TFLOAT m_f60;
    TFLOAT m_f64;
    TUINT32 m_u68;
    TUINT32 m_u6c;
    TUINT32 m_u70;
    TUINT32 m_u74;
    TUINT32 m_u78;
    TUINT32 m_u7C;
    TFLOAT m_f80;
    TFLOAT m_f84;
    TFLOAT m_f88;
    TFLOAT m_f8C;
    TFLOAT m_f90;
    TFLOAT m_f94;
};

struct TGruntMissileInner {
    TUINT8 m_aUnk00[0x14];
    TGruntMissileData *m_pData;
};

class TGruntMissileEntity {
public:
    TUINT8 m_aUnk00[0x78];
    TGruntMissileInner *m_pTypeData;
};

class TUnk7F15ED1C {
public:
    TGruntMissileEntity *m_pEntity;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class TUnk7F0CF19C : public TUnk7F15ED1C {
public:
    TUnk7F0CF19C();
    virtual ~TUnk7F0CF19C();
    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xc8];
};

class AVolcanicGruntMeleeBehaviour : public TUnk7F0CF19C {
public:
    AVolcanicGruntMeleeBehaviour();
    virtual ~AVolcanicGruntMeleeBehaviour();
    virtual void UnkSlot01() __asm__("Unk7F0CF3C8__12TUnk7F0CF19Cf");
    virtual void UnkSlot02() __asm__("fn_7F0CF254");
    virtual void UnkSlot03() __asm__("fn_7F0D2AA0");
    virtual void UnkSlot04() __asm__("fn_7F0CFDD0");
    virtual void UnkSlot05() __asm__("fn_7F0D0220");
    virtual void UnkSlot06() __asm__("fn_7F0D02F0");
    virtual void UnkSlot07() __asm__("fn_7F0D04EC");
    virtual void UnkSlot08() __asm__("fn_7F0CF904");
    virtual void UnkSlot09() __asm__("fn_7F0D0038");
    virtual void UnkSlot10() __asm__("fn_7F0D2ACC");
    virtual void UnkSlot11() __asm__("fn_7F0D17C8");
    virtual void UnkSlot12() __asm__("fn_7F15F604");
    virtual void UnkSlot13() __asm__("fn_7F15FD00");
    virtual void UnkSlot14() __asm__("fn_7F15EF58");
    virtual void UnkSlot15() __asm__("Unk7F15FE18__12TUnk7F15DDE0");
    virtual void UnkSlot16() __asm__("fn_7F0CFCE4");
    virtual void UnkSlot17() __asm__("fn_7F0D00C8");
    virtual void UnkSlot18() __asm__("fn_7F15EFB8");
    virtual void UnkSlot19() __asm__("Unk7F0D2B0C__12TUnk7F0CF19C");
    virtual TFLOAT Unk7F0E0CF4();
    virtual TFLOAT Unk7F0E0D08();
    virtual TFLOAT Unk7F0E0D1C();
    virtual void UnkSlot23() __asm__("fn_7F0D132C");
    virtual void UnkSlot24() __asm__("fn_7F0D0D40");
    virtual TBOOL Unk7F0E0BDC(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex);
    virtual TBOOL Unk7F0E0C48(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex);
    virtual TFLOAT Unk7F0E0CB4();
    virtual void UnkSlot28() __asm__("fn_7F15F760");
    virtual void UnkSlot29() __asm__("fn_7F0D2230");
    virtual void UnkSlot30() __asm__("fn_7F0D0E74");
    virtual TUINT32 Unk7F0E0BB4();
    virtual void UnkSlot32() __asm__("fn_7F0D0F08");
    virtual void UnkSlot33() __asm__("fn_7F0D0734");
    virtual void UnkSlot34() __asm__("fn_7F0D0A70");
    virtual void UnkSlot35() __asm__("fn_7F0D0C30");
    virtual TUINT32 Unk7F0E0B78();
    virtual TUINT32 Unk7F0E0B8C();
    virtual TUINT32 Unk7F0E0BA0();
    virtual void Unk7F0E0D44(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5);
    virtual TUINT32 Unk7F0E0BC8();
    virtual void UnkSlot41() __asm__("fn_7F0D06F8");
    virtual TUINT32 Unk7F0E0D30();

    TFLOAT fn_7F15F8F4() __asm__("fn_7F15F8F4");
    TBOOL Unk7F15F8C4(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("fn_7F15F8C4");
    TBOOL Unk7F15F8DC(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("fn_7F15F8DC");
};

class TUnk7F0DA93C {
public:
    TGruntMissileEntity *m_pEntity;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F0DA93C();
};

class TUnk7F0DB938 : public TUnk7F0DA93C {
public:
    TUnk7F0DB938();
    virtual ~TUnk7F0DB938();
    TUINT8 m_aUnk0C[0x34];
    TUnk7F0CF19C *m_pUnk40;
    TUINT8 m_aUnk44[0x8];
};

class AVolcanicGruntMeleeSchedule : public TUnk7F0DB938 {
public:
    AVolcanicGruntMeleeSchedule();
    virtual ~AVolcanicGruntMeleeSchedule();
    virtual void UnkSlot01() __asm__("fn_7F160544");
    virtual void UnkSlot02() __asm__("fn_7F1604B0");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void Unk7F0E0EA8();
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("fn_7F161390");
    virtual void UnkSlot08() __asm__("UnkSlot08__12TUnk7F0DA93Ci");
    virtual void UnkSlot09() __asm__("UnkSlot09__12TUnk7F0DA93Cif");
    virtual void UnkSlot10() __asm__("fn_7F0D3E94");
    virtual void UnkSlot11() __asm__("fn_7F0DADB8");
    virtual TFLOAT Unk7F0E0E3C();
    virtual TFLOAT Unk7F0E0E80();
    virtual TFLOAT Unk7F0E0E94();
    virtual void UnkSlot15() __asm__("fn_7F0DAD0C");

    void fn_7F0DBA10() __asm__("fn_7F0DBA10");
    TFLOAT fn_7F0D41C4() __asm__("fn_7F0D41C4");
};

class AVolcanicGruntMissile : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AVolcanicGruntMissile();

    AVolcanicGruntMissile();

    virtual void UnkSlot03() __asm__("fn_7F0DBCD0");
    virtual void UnkSlot04() __asm__("Unk7F0CCCF0__17ASandGruntMissilei");
    virtual void Unk7F0E0FAC();
    virtual void UnkSlot06() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void UnkSlot07() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0E1004();
    virtual void UnkSlot09() __asm__("fn_7F0C23A4");
    virtual void UnkSlot10() __asm__("fn_7F0C27FC");
    virtual void UnkSlot11() __asm__("fn_7F0CCBB0");
    virtual void UnkSlot12() __asm__("fn_7F0C4280");
    virtual void UnkSlot13() __asm__("fn_7F0C2870");
    virtual void UnkSlot14() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot16() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot17() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void UnkSlot18() __asm__("fn_7F0CC400");
    virtual void UnkSlot19() __asm__("fn_7F0CDE50");
    virtual void UnkSlot20() __asm__("fn_7F0C457C");
    virtual void UnkSlot21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot22() __asm__("fn_7F0CC1B8");
    virtual void UnkSlot23() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void UnkSlot24() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void UnkSlot25() __asm__("fn_7F0CE2BC");
    virtual void Unk7F0CED54(TVector4 a_v) __asm__("fn_7F0CED54");
    virtual void UnkSlot27() __asm__("fn_7F0C29C4");
    virtual void UnkSlot28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot30() __asm__("fn_7F0C29A0");
    virtual void UnkSlot31() __asm__("Unk7F0CF084__6AEnemy");
    virtual void UnkSlot32() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void UnkSlot33() __asm__("fn_7F0C22DC");
    virtual void UnkSlot34() __asm__("fn_7F0DA12C");
    virtual void UnkSlot35() __asm__("fn_7F0DBE88");
    virtual void UnkSlot36() __asm__("fn_7F0CC408");
    virtual TUINT32 Unk7F0E1158();
    virtual void UnkSlot38() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot39() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E1198();
    virtual TFLOAT Unk7F0E1178();
    virtual TFLOAT Unk7F0E1188();
    virtual void UnkSlot44() __asm__("Unk7F0CED24__6AEnemy");
    virtual void UnkSlot45() __asm__("fn_7F0DBF74");
    virtual void UnkSlot46() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot47() __asm__("fn_7F0C3DF0");
    virtual void UnkSlot48() __asm__("fn_7F0C3E38");
    virtual TUINT32 Unk7F0E1168();
    virtual void UnkSlot50() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot51() __asm__("fn_7F0C431C");
    virtual void UnkSlot52() __asm__("fn_7F0CD290");
    virtual void Unk7F0E1080();
    virtual void Unk7F0E10C8();
    virtual void UnkSlot55() __asm__("fn_7F0C2F78");
    virtual void UnkSlot56() __asm__("fn_7F0C3440");
    virtual void UnkSlot57() __asm__("fn_7F0CE280");
    virtual void UnkSlot58() __asm__("fn_7F0C3174");
    virtual void UnkSlot59() __asm__("fn_7F0DBFB8");
    virtual void UnkSlot60() __asm__("fn_7F0CE6C0");
    virtual void UnkSlot61() __asm__("fn_7F0C3F20");
    virtual void UnkSlot62() __asm__("fn_7F0C3F50");
    virtual void UnkSlot63() __asm__("fn_7F0CD31C");
    virtual TFLOAT Unk7F0E11C8();
    virtual void UnkSlot65() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void UnkSlot66() __asm__("fn_7F0DBFEC");
    virtual void UnkSlot67() __asm__("Unk7F0CE514__17ASandGruntMissilef");
    virtual void UnkSlot68() __asm__("fn_7F0CE5BC");
    virtual void UnkSlot69() __asm__("fn_7F0CE5E0");
    virtual void UnkSlot70() __asm__("fn_7F0CE63C");
    virtual void UnkSlot71() __asm__("Unk7F0CF0CC__6AEnemy");
    virtual void UnkSlot72() __asm__("Unk7F0DC0D0__17ASandGruntMissile");
    virtual void UnkSlot73() __asm__("Unk7F0C4AC0__17ASandGruntMissile");
    virtual void UnkSlot74() __asm__("fn_7F0DC1B4");
    virtual void UnkSlot75() __asm__("fn_7F0C33BC");
    virtual void UnkSlot76() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot77() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void UnkSlot78() __asm__("fn_7F0CE758");
    virtual void UnkSlot79() __asm__("fn_7F0CE7B0");
    virtual TINT Unk7F0E128C();
    virtual void UnkSlot81() __asm__("fn_7F0D9D4C");
    virtual void UnkSlot82() __asm__("fn_7F0D9E54");
    virtual void UnkSlot83() __asm__("Unk7F0CE208__17ASandGruntMissilePv");
    virtual void UnkSlot84() __asm__("Unk7F0CF094__6AEnemy");
    virtual TUINT32 Unk7F0E11A8();
    virtual TFLOAT Unk7F0E11E0();
    virtual void UnkSlot87() __asm__("Unk7F0CED44__6AEnemy");
    virtual void UnkSlot88() __asm__("fn_7F0CE184");
    virtual void UnkSlot89() __asm__("fn_7F0CF0AC");
    virtual void UnkSlot90() __asm__("Unk7F0CF0BC__6AEnemy");
    virtual void UnkSlot91() __asm__("Unk7F0CF0C4__6AEnemy");
    virtual void UnkSlot92() __asm__("Unk7F0CCE74__6AEnemy");
    virtual void UnkSlot93() __asm__("fn_7F0CCC30");
    virtual void UnkSlot94() __asm__("fn_7F0CCC80");
    virtual void UnkSlot95() __asm__("fn_7F0CE580");
    virtual void UnkSlot96() __asm__("fn_7F0CE5A4");
    virtual void UnkSlot97() __asm__("Unk7F0CF0D4__6AEnemy");
    virtual void UnkSlot98() __asm__("Unk7F0CF0D8__6AEnemy");
    virtual void UnkSlot99() __asm__("fn_7F0DA24C");
    virtual void UnkSlot100() __asm__("fn_7F0DA270");
    virtual void UnkSlot101() __asm__("Unk7F0CF0EC__6AEnemy");
    virtual void UnkSlot102() __asm__("Unk7F0CF0F0__6AEnemy");
    virtual void UnkSlot103() __asm__("Unk7F0CF0F8__6AEnemy");
    virtual void UnkSlot104() __asm__("fn_7F0CEB54");
    virtual void UnkSlot105() __asm__("fn_7F0CEB78");
    virtual void UnkSlot106() __asm__("fn_7F0CD4FC");
    virtual void UnkSlot107() __asm__("Unk7F0CF0FC__6AEnemy");
    virtual void UnkSlot108() __asm__("Unk7F0CF108__6AEnemy");
    virtual void UnkSlot109() __asm__("Unk7F0CF114__6AEnemy");
    virtual void UnkSlot110() __asm__("Unk7F0CF120__6AEnemy");
    virtual void UnkSlot111() __asm__("Unk7F0CF12C__6AEnemy");
    virtual void UnkSlot112() __asm__("Unk7F0CF134__6AEnemy");
    virtual TFLOAT Unk7F0E11B8();
    virtual void UnkSlot114() __asm__("fn_7F0CE474");
    virtual void UnkSlot115() __asm__("fn_7F0CEC04");
    virtual void UnkSlot116() __asm__("Unk7F0CF138__6AEnemy");
    virtual void UnkSlot117() __asm__("Unk7F0CF140__6AEnemy");
    virtual void UnkSlot118() __asm__("fn_7F0DA350");
    virtual void UnkSlot119() __asm__("fn_7F0DA374");
    virtual void UnkSlot120() __asm__("fn_7F0DA73C");
    virtual void UnkSlot121() __asm__("fn_7F0DA7F8");
    virtual TINT Unk7F0E11D8();
    virtual void Unk7F0E1110();
    virtual void UnkSlot124() __asm__("fn_7F0DC2A0");

    TUINT8 m_aUnk00[0x74];
    TGruntMissileInner *m_pInner;
    TUINT8 m_aUnk7C[0xE0];
    TUnk7F0E12EC *m_pUnk15C;
    TUnk7F0E15B0 *m_pUnk160;
    TUINT8 m_aUnk164[0xAC];
    TUINT32 m_uUnk210;
    TUINT8 m_aUnk214[0xC];
    TINT m_iUnk220;
    TUnk7F0E1110Target *m_pUnk224;
    TUINT8 m_aUnk228[0x8];
};

TClass *AVolcanicGruntMissile::GetClass() const { return &ms_oClass; }
TObject *AVolcanicGruntMissile::CreateTObject() { return (TObject *)new AVolcanicGruntMissile(); }
TObject *AVolcanicGruntMissile::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVolcanicGruntMissile(); }
void AVolcanicGruntMissile::InitialiseClass() {}
void AVolcanicGruntMissile::DeinitialiseClass() {}
TClass AVolcanicGruntMissile::ms_oClass("AVolcanicGruntMissile", &ASandGruntMissile::ms_oClass, AVolcanicGruntMissile::CreateTObject, AVolcanicGruntMissile::CreateTObjectInPlace,
                       AVolcanicGruntMissile::InitialiseClass, AVolcanicGruntMissile::DeinitialiseClass, 0x10000,
                       sizeof(AVolcanicGruntMissile), 16);

AVolcanicGruntMissile::~AVolcanicGruntMissile() {}

AVolcanicGruntMissile::AVolcanicGruntMissile()
{
    m_uUnk210 = 0;
}

TUINT32 AVolcanicGruntMissile::Unk7F0E1158() { return m_pInner->m_pData->m_u04; }
TUINT32 AVolcanicGruntMissile::Unk7F0E1168() { return m_pInner->m_pData->m_u08; }
TFLOAT AVolcanicGruntMissile::Unk7F0E1178() { return m_pInner->m_pData->m_f14; }
TFLOAT AVolcanicGruntMissile::Unk7F0E1188() { return m_pInner->m_pData->m_f18; }
TFLOAT AVolcanicGruntMissile::Unk7F0E1198() { return m_pInner->m_pData->m_f10; }
TUINT32 AVolcanicGruntMissile::Unk7F0E11A8() { return m_pInner->m_pData->m_u20; }
TFLOAT AVolcanicGruntMissile::Unk7F0E11B8() { return m_pInner->m_pData->m_f48; }
TFLOAT AVolcanicGruntMissile::Unk7F0E11C8() { return m_pInner->m_pData->m_f1c; }
TINT AVolcanicGruntMissile::Unk7F0E11D8() { return 0xC; }
TINT AVolcanicGruntMissile::Unk7F0E128C() { return 8; }

TFLOAT AVolcanicGruntMissile::Unk7F0E11E0()
{
    TFLOAT f = m_pInner->m_pData->m_f3c;
    return f * f;
}

AVolcanicGruntMeleeBehaviour::AVolcanicGruntMeleeBehaviour()
{
}

AVolcanicGruntMeleeBehaviour::~AVolcanicGruntMeleeBehaviour()
{
}

TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0B78() { return m_pEntity->m_pTypeData->m_pData->m_u68; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0B8C() { return m_pEntity->m_pTypeData->m_pData->m_u6c; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0BA0() { return m_pEntity->m_pTypeData->m_pData->m_u70; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0BB4() { return m_pEntity->m_pTypeData->m_pData->m_u40; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0BC8() { return m_pEntity->m_pTypeData->m_pData->m_u44; }
TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0CF4() { return m_pEntity->m_pTypeData->m_pData->m_f24; }
TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0D08() { return m_pEntity->m_pTypeData->m_pData->m_f28; }
TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0D1C() { return m_pEntity->m_pTypeData->m_pData->m_f2c; }
TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0D30() { return m_pEntity->m_pTypeData->m_pData->m_u4c; }

TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0CB4()
{
    if (m_iUnk24 == 0)
        return m_pEntity->m_pTypeData->m_pData->m_f90;
    return fn_7F15F8F4();
}

AVolcanicGruntMeleeSchedule::AVolcanicGruntMeleeSchedule()
{
}

AVolcanicGruntMeleeSchedule::~AVolcanicGruntMeleeSchedule()
{
}

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E80() { return m_pEntity->m_pTypeData->m_pData->m_f30; }

void AVolcanicGruntMeleeSchedule::Unk7F0E0EA8()
{
    fn_7F0DBA10();
}

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E94() { return m_pEntity->m_pTypeData->m_pData->m_f34; }

TFLOAT AVolcanicGruntMeleeSchedule::Unk7F0E0E3C()
{
    if (m_pUnk40->m_iUnk24 == 0)
        return m_pEntity->m_pTypeData->m_pData->m_f94;
    return fn_7F0D41C4();
}

void AVolcanicGruntMissile::Unk7F0E0FAC()
{
    Unk7F0CC740();
    m_iUnk220 = Unk7F0CC3F0()->m_pAnimation->GetNode("Locator_Ball");
}

void AVolcanicGruntMissile::Unk7F0E1004()
{
    Unk7F0CED54(*m_pInner->m_pData->m_pVec0C);
    Unk7F0CC7D0();
}

void AVolcanicGruntMissile::Unk7F0E1080()
{
    m_pUnk15C = new TUnk7F0E12EC(this);
}

void AVolcanicGruntMissile::Unk7F0E10C8()
{
    m_pUnk160 = new TUnk7F0E15B0(this);
}

void AVolcanicGruntMissile::Unk7F0E1110()
{
    m_pUnk224->m_iUnk58 = m_pInner->m_pData->m_u78;
    m_pUnk224->m_iUnk54 = 0x23;
    m_pUnk224->m_iUnk5C = m_pInner->m_pData->m_u7C;
    m_pUnk224->m_fUnk60 = 1.0f;
}

TBOOL AVolcanicGruntMeleeBehaviour::Unk7F0E0BDC(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;
    if (a_iIndex == 0)
    {
        *a_pOut0 = m_pEntity->m_pTypeData->m_pData->m_f80;
        *a_pOut1 = m_pEntity->m_pTypeData->m_pData->m_f84;
        return 1;
    }
    return Unk7F15F8C4(a_pOut0, a_pOut1);
}

TBOOL AVolcanicGruntMeleeBehaviour::Unk7F0E0C48(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex)
{
    if (a_iIndex == -1)
        a_iIndex = m_iUnk24;
    if (a_iIndex == 0)
    {
        *a_pOut0 = m_pEntity->m_pTypeData->m_pData->m_f88;
        *a_pOut1 = m_pEntity->m_pTypeData->m_pData->m_f8C;
        return 1;
    }
    return Unk7F15F8DC(a_pOut0, a_pOut1);
}

void AVolcanicGruntMeleeBehaviour::Unk7F0E0D44(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5)
{
    *a_p0 = m_pEntity->m_pTypeData->m_pData->m_f50;
    *a_p1 = m_pEntity->m_pTypeData->m_pData->m_f60;
    *a_p2 = m_pEntity->m_pTypeData->m_pData->m_f54;
    *a_p3 = m_pEntity->m_pTypeData->m_pData->m_f64;
    *a_p4 = m_pEntity->m_pTypeData->m_pData->m_f58;
    *a_p5 = m_pEntity->m_pTypeData->m_pData->m_f5c;
}
