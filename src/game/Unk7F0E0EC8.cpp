// Unit 0x7F0E0EC8-0x7F0E12EC: AVolcanicGruntMissile.

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TModelInstance.h"
#include "toshi/TSkeleton.h"
#include "game/TGruntMissileData.h"

class AVolcanicGruntMissile;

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
    TUnk7F0E12EC(AVolcanicGruntMissile *a_pOwner) __asm__("__30AVolcanicGruntMissileBehaviourP11ABaseEntity");
    TUINT8 m_aUnk[0xF0];
};

class TUnk7F0E15B0 {
public:
    TUnk7F0E15B0(AVolcanicGruntMissile *a_pOwner) __asm__("__29AVolcanicGruntMissileScheduleP11ABaseEntity");
    TUINT8 m_aUnk[0x4C];
};

class ASandGruntMissile : public TObject {
public:
    virtual ~ASandGruntMissile();
    ASandGruntMissile() __asm__("__17ASandGruntMissile");
    void Unk7F0CC740() __asm__("Unk7F0C211C__6AEnemy");
    void Unk7F0CC7D0() __asm__("Unk7F0C27F8__6AEnemy");
    static TClass ms_oClass;
};

class AVolcanicGruntMissile : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AVolcanicGruntMissile();

    AVolcanicGruntMissile();

    virtual void UnkSlot03() __asm__("Unk7F0C210C__17ASandGruntMissilef");
    virtual void UnkSlot04() __asm__("Unk7F0C27F0__17ASandGruntMissilei");
    virtual void Unk7F0E0FAC();
    virtual void UnkSlot06() __asm__("Unk7F0C27F4__6AEnemy");
    virtual void UnkSlot07() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0E1004();
    virtual void UnkSlot09() __asm__("fn_7F0C23A4");
    virtual void UnkSlot10() __asm__("fn_7F0C27FC");
    virtual void UnkSlot11() __asm__("Unk7F0C2808__6AEnemyi");
    virtual void UnkSlot12() __asm__("fn_7F0C4280");
    virtual void UnkSlot13() __asm__("fn_7F0C2870");
    virtual void UnkSlot14() __asm__("fn_7F0C289C");
    virtual TModelInstance *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot16() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot17() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void UnkSlot18() __asm__("fn_7F0CC400");
    virtual void UnkSlot19() __asm__("HandleEntityIO__6AEnemyP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot20() __asm__("fn_7F0C457C");
    virtual void UnkSlot21() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot22() __asm__("fn_7F0CC1B8");
    virtual void UnkSlot23() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void UnkSlot24() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void UnkSlot25() __asm__("Unk7F0C2988__6AEnemy");
    virtual void Unk7F0CED54(TVector4 a_v) __asm__("Unk7F0C2284__6AEnemyG8TVector4");
    virtual void UnkSlot27() __asm__("fn_7F0C29C4");
    virtual void UnkSlot28() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot29() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot30() __asm__("fn_7F0C29A0");
    virtual void UnkSlot31() __asm__("Unk7F0C29AC__6AEnemy");
    virtual void UnkSlot32() __asm__("Unk7F0C29B4__6AEnemy");
    virtual void UnkSlot33() __asm__("fn_7F0C22DC");
    virtual void UnkSlot34() __asm__("Unk7F0C29BC__10ASandGrunti");
    virtual void UnkSlot35() __asm__("Unk7F0C29C0__17ASandGruntMissilei");
    virtual void UnkSlot36() __asm__("fn_7F0CC408");
    virtual TUINT32 Unk7F0E1158();
    virtual void UnkSlot38() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot39() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C4848__11ACharEntity");
    virtual TFLOAT Unk7F0E1198();
    virtual TFLOAT Unk7F0E1178();
    virtual TFLOAT Unk7F0E1188();
    virtual void UnkSlot44() __asm__("GetFleeRange__6AEnemy");
    virtual void UnkSlot45() __asm__("StartStatesForTask__17ASandGruntMissilei");
    virtual void UnkSlot46() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot47() __asm__("HandleTaskFailed__11ACharEntityi");
    virtual void UnkSlot48() __asm__("HandleTaskFinished__11ACharEntityii");
    virtual TUINT32 Unk7F0E1168();
    virtual void UnkSlot50() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot51() __asm__("fn_7F0C431C");
    virtual void UnkSlot52() __asm__("OnRecoil__6AEnemyi");
    virtual void Unk7F0E1080();
    virtual void Unk7F0E10C8();
    virtual void UnkSlot55() __asm__("fn_7F0C2F78");
    virtual void UnkSlot56() __asm__("fn_7F0C3440");
    virtual void UnkSlot57() __asm__("CanHit__6AEnemyP11ABaseEntity");
    virtual void UnkSlot58() __asm__("fn_7F0C3174");
    virtual void UnkSlot59() __asm__("UpdateCurrentStateTask__17ASandGruntMissilef");
    virtual void UnkSlot60() __asm__("UpdateFacing__6AEnemyf");
    virtual void UnkSlot61() __asm__("fn_7F0C3F20");
    virtual void UnkSlot62() __asm__("fn_7F0C3F50");
    virtual void UnkSlot63() __asm__("UpdateKnock__6AEnemyf");
    virtual TFLOAT Unk7F0E11C8();
    virtual void UnkSlot65() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void UnkSlot66() __asm__("InitIdleState__17ASandGruntMissile");
    virtual void UnkSlot67() __asm__("UpdateIdleState__17ASandGruntMissilef");
    virtual void UnkSlot68() __asm__("InitFidgetState__6AEnemy");
    virtual void UnkSlot69() __asm__("UpdateFidgetState__6AEnemyf");
    virtual void UnkSlot70() __asm__("InitMoveState__6AEnemy");
    virtual void UnkSlot71() __asm__("UpdateMoveState__6AEnemyf");
    virtual void UnkSlot72() __asm__("InitAttackState__17ASandGruntMissile");
    virtual void UnkSlot73() __asm__("UpdateAttackState__17ASandGruntMissilef");
    virtual void UnkSlot74() __asm__("InitRecoilState__17ASandGruntMissile");
    virtual void UnkSlot75() __asm__("fn_7F0C33BC");
    virtual void UnkSlot76() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot77() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void UnkSlot78() __asm__("InitDeathState__6AEnemy");
    virtual void UnkSlot79() __asm__("UpdateDeathState__6AEnemyf");
    virtual TINT Unk7F0E128C() { return 8; }
    virtual void UnkSlot81() __asm__("SetActive__10ASandGruntii");
    virtual void UnkSlot82() __asm__("IsInvulnerable__10ASandGrunt");
    virtual void UnkSlot83() __asm__("OnDeath__17ASandGruntMissileRC15AEntityIOPacket");
    virtual void UnkSlot84() __asm__("Unk85__6AEnemy");
    virtual TUINT32 Unk7F0E11A8();
    virtual TFLOAT Unk7F0E11E0();
    virtual void UnkSlot87() __asm__("GetFidgetFreq__6AEnemy");
    virtual void UnkSlot88() __asm__("Unk89__6AEnemyP11ABaseEntity");
    virtual void UnkSlot89() __asm__("TakeDamage__6AEnemyi");
    virtual void UnkSlot90() __asm__("Unk91__6AEnemy");
    virtual void UnkSlot91() __asm__("CanChangeEnemy__6AEnemy");
    virtual void UnkSlot92() __asm__("OnInactiveTimeOut__6AEnemy");
    virtual void UnkSlot93() __asm__("UpdateLowLOD__6AEnemyf");
    virtual void UnkSlot94() __asm__("UpdateMediumLOD__6AEnemyf");
    virtual void UnkSlot95() __asm__("InitTask12State__6AEnemy");
    virtual void UnkSlot96() __asm__("UpdateTask12State__6AEnemyf");
    virtual void UnkSlot97() __asm__("InitTask31State__6AEnemy");
    virtual void UnkSlot98() __asm__("UpdateTask31State__6AEnemyf");
    virtual void UnkSlot99() __asm__("InitTask28State__10ASandGrunt");
    virtual void UnkSlot100() __asm__("UpdateTask28State__10ASandGruntf");
    virtual void UnkSlot101() __asm__("InitTask34State__6AEnemy");
    virtual void UnkSlot102() __asm__("UpdateTask34State__6AEnemyf");
    virtual void UnkSlot103() __asm__("Unk104__6AEnemyf");
    virtual void UnkSlot104() __asm__("InitFallState__6AEnemy");
    virtual void UnkSlot105() __asm__("UpdateFallState__6AEnemyf");
    virtual void UnkSlot106() __asm__("StartJump__6AEnemyRC8TVector4i");
    virtual void UnkSlot107() __asm__("GetJumpSpeed__6AEnemy");
    virtual void UnkSlot108() __asm__("GetJumpMin__6AEnemy");
    virtual void UnkSlot109() __asm__("GetJumpMax__6AEnemy");
    virtual void UnkSlot110() __asm__("GetJumpExtra__6AEnemy");
    virtual void UnkSlot111() __asm__("Unk112__6AEnemy");
    virtual void UnkSlot112() __asm__("Unk113__6AEnemy");
    virtual TFLOAT Unk7F0E11B8();
    virtual void UnkSlot114() __asm__("SetAlpha__6AEnemyf");
    virtual void UnkSlot115() __asm__("CanPlayFallSchedule__6AEnemy");
    virtual void UnkSlot116() __asm__("Unk117__6AEnemyR8TVector4i");
    virtual void UnkSlot117() __asm__("Unk118__6AEnemy");
    virtual void UnkSlot118() __asm__("InitTeleportState__10ASandGrunt");
    virtual void UnkSlot119() __asm__("UpdateTeleportState__10ASandGruntf");
    virtual void UnkSlot120() __asm__("InitHiddenState__10ASandGrunt");
    virtual void UnkSlot121() __asm__("UpdateHiddenState__10ASandGruntf");
    virtual TINT Unk7F0E11D8();
    virtual void Unk7F0E1110();
    virtual void UnkSlot124() __asm__("ThrowProjectile__17ASandGruntMissile");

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

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TClass AVolcanicGruntMissile::ms_oClass("AVolcanicGruntMissile", &ASandGruntMissile::ms_oClass, AVolcanicGruntMissile::CreateTObject, AVolcanicGruntMissile::CreateTObjectInPlace,
                       AVolcanicGruntMissile::InitialiseClass, AVolcanicGruntMissile::DeinitialiseClass, 0x10000,
                       sizeof(AVolcanicGruntMissile), 16);

TClass *AVolcanicGruntMissile::GetClass() const { return &ms_oClass; }

TObject *AVolcanicGruntMissile::CreateTObject() { return (TObject *)new AVolcanicGruntMissile(); }

TObject *AVolcanicGruntMissile::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AVolcanicGruntMissile(); }

void AVolcanicGruntMissile::InitialiseClass() {}

void AVolcanicGruntMissile::DeinitialiseClass() {}

AVolcanicGruntMissile::AVolcanicGruntMissile()
{
    m_uUnk210 = 0;
}

AVolcanicGruntMissile::~AVolcanicGruntMissile() {}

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

TUINT32 AVolcanicGruntMissile::Unk7F0E1158() { return m_pInner->m_pData->m_u04; }

TUINT32 AVolcanicGruntMissile::Unk7F0E1168() { return m_pInner->m_pData->m_u08; }

TFLOAT AVolcanicGruntMissile::Unk7F0E1178() { return m_pInner->m_pData->m_f14; }

TFLOAT AVolcanicGruntMissile::Unk7F0E1188() { return m_pInner->m_pData->m_f18; }

TFLOAT AVolcanicGruntMissile::Unk7F0E1198() { return m_pInner->m_pData->m_f10; }

TUINT32 AVolcanicGruntMissile::Unk7F0E11A8() { return m_pInner->m_pData->m_u20; }

TFLOAT AVolcanicGruntMissile::Unk7F0E11B8() { return m_pInner->m_pData->m_f48; }

TFLOAT AVolcanicGruntMissile::Unk7F0E11C8() { return m_pInner->m_pData->m_f1c; }

TINT AVolcanicGruntMissile::Unk7F0E11D8() { return 0xC; }

TFLOAT AVolcanicGruntMissile::Unk7F0E11E0()
{
    TFLOAT f = m_pInner->m_pData->m_f3c;
    return f * f;
}

TFLOAT AVolcanicGruntMissile::UnkStripped() { return -1.0f; }
