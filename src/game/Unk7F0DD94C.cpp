#include <new>
#include "toshi/TObject.h"
#include "game/TUnkRootData.h"
#include "game/AEnemyScheduleStandIn.h"

// ---------------------------------------------------------------------------
// APropPlatform / ATurfMonster
// ---------------------------------------------------------------------------

class TUnkPrimaryRoot {
public:
    virtual TClass *GetClass() const __asm__("GetClass__C13APropPlatform");
    virtual void Delete() __asm__("Delete__7TObject");
    virtual ~TUnkPrimaryRoot();
};

class TUnkPrimary : public TUnkPrimaryRoot {
public:
    TUINT8 m_aUnk4[0x11c]; // 0x04..0x11f, primary base size 0x120

    virtual void v4() __asm__("fn_7F124E24");
    virtual TINT v5() __asm__("fn_7F0CC204");
    virtual void v6() __asm__("Unk7F0CAA60__5AProp");
    virtual void v7() __asm__("fn_7F124654");
    virtual void v8() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0DDE40() __asm__("OnDataLoad__11ABaseEntity");
    virtual void v10() __asm__("fn_7F124190");
    virtual void v11() __asm__("fn_7F0C27FC");
    virtual void v12() __asm__("fn_7F0CC2B0");
    virtual void v13() __asm__("fn_7F0CAD70");
    virtual void v14() __asm__("fn_7F0C2870");
    virtual void v15() __asm__("fn_7F0CAF30");
    virtual void v16() __asm__("fn_7F0CC3F0");
    virtual void v17() __asm__("fn_7F0CC3F8");
    virtual void v18() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void v19() __asm__("fn_7F0CC400");
    virtual void v20() __asm__("fn_7F124800");
    virtual void v21() __asm__("fn_7F1255BC");
    virtual void v22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void v23() __asm__("fn_7F0CC1B8");
    virtual void v24() __asm__("Unk7F0CB45C__5AProp");
    virtual void v25() __asm__("fn_7F0C297C");
    virtual void v26() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void v27() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void v28() __asm__("fn_7F0CAEA8");
    virtual void v29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void v30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void v31() __asm__("fn_7F0C29A0");
    virtual void v32() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void v33() __asm__("Unk7F0CB46C__5AProp");
    virtual void v34() __asm__("fn_7F0C22DC");
    virtual void v35() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void v36() __asm__("OnEnterState__11ABaseEntityi");
    virtual void v37() __asm__("fn_7F0CC408");
    virtual void v38() __asm__("Unk7F0CB464__5AProp");
    virtual void v39() __asm__("fn_7F0CAB14");
};

class TUnkSecondaryData {
public:
    TUINT8 m_aUnk[4];
};

class TUnkSecondary : public TUnkSecondaryData {
public:
    virtual ~TUnkSecondary();
    virtual void v10() __asm__("fn_7F124190");
    virtual void v7() __asm__("fn_7F124654");
    virtual void s4() __asm__("fn_7F0CBAC4");
    virtual void s5() __asm__("fn_7F0CBC24");
    virtual void s6() __asm__("fn_7F0CBD18");
};

class APropPlatform : public TUnkPrimary, public TUnkSecondary {
public:
    static TClass ms_oClass;
    virtual ~APropPlatform();
    TUINT8 m_aUnk128[0x23c - 0x128];
};

class ATurfMonster : public APropPlatform {
    TDECLARE_CLASS();

public:
    ATurfMonster() __asm__("fn_7F0DDDB8");
    virtual ~ATurfMonster();
    virtual void v4() __asm__("fn_7F0DDF7C");
    virtual TINT v5() __asm__("fn_7F0DE1D8");
    virtual void v7() __asm__("fn_7F0DDEB0");
    virtual void Unk7F0DDE40();
    virtual void v10() __asm__("fn_7F0DDE44");

    TUINT8 m_aUnk23c[4];
    TINT m_iUnk240;
    TUINT8 m_aUnk244[0xc];
};

TClass *ATurfMonster::GetClass() const { return &ms_oClass; }
TObject *ATurfMonster::CreateTObject() { return (TObject *)new ATurfMonster(); }
TObject *ATurfMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfMonster(); }
void ATurfMonster::InitialiseClass() {}
void ATurfMonster::DeinitialiseClass() {}
TClass ATurfMonster::ms_oClass("ATurfMonster", &APropPlatform::ms_oClass, ATurfMonster::CreateTObject, ATurfMonster::CreateTObjectInPlace,
                       ATurfMonster::InitialiseClass, ATurfMonster::DeinitialiseClass, 0x10000,
                       sizeof(ATurfMonster), 16);

ATurfMonster::~ATurfMonster() {}

void ATurfMonster::Unk7F0DDE40() {}

TINT ATurfMonster::v5()
{
    return TUnkPrimary::v5();
}

// ---------------------------------------------------------------------------
// TUnk7F0DD94C
// ---------------------------------------------------------------------------

class TUnk7F0DD94COwner;

class TUnk7F0DD94CData {
public:
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fUnk24;
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TUINT8 m_aUnk30[0x10];
    TINT m_iUnk40;
    TINT m_iUnk44;
    TUINT8 m_aUnk48[4];
    TINT m_iUnk4C;
    TUINT8 m_aUnk50[0x18];
    TINT m_iUnk68;
    TINT m_iUnk6C;
    TINT m_iUnk70;
    TUINT8 m_aUnk74[0x90 - 0x74];
    TFLOAT m_fUnk90;
};

class TUnk7F0DD94CInner {
public:
    TUINT8 m_aUnk00[0x14];
    TUnk7F0DD94CData *m_pUnk14;
};

class TUnk7F0DD94COwner {
public:
    TUINT8 m_aUnk00[0x78];
    TUnk7F0DD94CInner *m_pUnk78;
    TUINT8 m_aUnk7c[0x1f0 - 0x7c];
    TINT m_iUnk1f0;
};

inline TUnk7F0DD94COwner *Owner(AEnemy *a_pEnemy) { return (TUnk7F0DD94COwner *)a_pEnemy; }

class TUnk7F0DD94CBase : public TUnkRootData {
public:
    virtual ~TUnk7F0DD94CBase();
};

class TUnk7F0DD94CBase_;

class TUnk7F0DD94C : public TUnk7F0DD94CBase {
public:
    virtual ~TUnk7F0DD94C();
    virtual void v2() __asm__("Unk7F0C4B8C__15AEnemyBehaviourf");
    virtual void v3() __asm__("Unk7F0C4B90__15AEnemyBehaviour");
    virtual void v4() __asm__("Unk7F0C4B94__C15AEnemyBehaviour");
    virtual void v5() __asm__("Unk7F0C4B9C__15AEnemyBehaviourP11ABaseEntityRC15AEntityIOPacket");
    virtual void v6() __asm__("OnScheduleStarted__15AEnemyBehaviouri");
    virtual void v7() __asm__("OnScheduleFinished__15AEnemyBehaviourii");
    virtual void v8() __asm__("SelectSchedule__15AEnemyBehaviour");
    virtual void v9() __asm__("UpdateEnvironment__15AEnemyBehaviour");
    virtual void v10() __asm__("OnDeath__15AEnemyBehaviour");
    virtual void v11() __asm__("SetSelectedEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void v12() __asm__("IsEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void v13() __asm__("ChooseAttack__12AAIBehaviourRC8TVector4ii");
    virtual void v14() __asm__("EntityGroundPosition__12AAIBehaviourP8TVector4fP12TUnk7F082750i");
    virtual void v15() __asm__("UpdateMemory__12AAIBehaviourf");
    virtual void v16() __asm__("CustomizedUpdateEnvironment__12AAIBehaviouri");
    virtual void v17() __asm__("OnEnemyInSight__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void v18() __asm__("JustBeenAttacked__15AEnemyBehaviourP11ABaseEntity");
    virtual void v19() __asm__("BeenAttackedTimedout__12AAIBehaviour");
    virtual void v20() __asm__("GetLOSCollisionFunctor__15AEnemyBehaviour");
    virtual TFLOAT Unk7F0DDBAC();
    virtual TFLOAT Unk7F0DDBC0();
    virtual TFLOAT Unk7F0DDBD4();
    virtual void v24() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void v25() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void v26() __asm__("fn_7F0DDA94");
    virtual void v27() __asm__("fn_7F0DDB00");
    virtual TFLOAT fn_7F0DDB6C() __asm__("fn_7F0DDB6C");
    virtual void v29() __asm__("GetAttackTypeForRanges__12AAIBehaviouri");
    virtual void v30() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void v31() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual TINT Unk7F0DDA6C();
    virtual void v33() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual TINT fn_7F0DD9B8() __asm__("fn_7F0DD9B8");
    virtual TINT fn_7F0DD9F4() __asm__("fn_7F0DD9F4");
    virtual void v36() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual TINT Unk7F0DDA30();
    virtual TINT Unk7F0DDA44();
    virtual TINT Unk7F0DDA58();
    virtual void v40() __asm__("fn_7F0DDBFC");
    virtual TINT Unk7F0DDA80();
    virtual void v42() __asm__("GetSituation__15AEnemyBehaviour");
    virtual TINT Unk7F0DDBE8();

    TINT fn_7F1645EC() __asm__("fn_7F1645EC");
    TINT fn_7F164628() __asm__("fn_7F164628");
    TFLOAT fn_7F15F8F4() __asm__("GetAttackRangeOptimal__12AAIBehaviour");

    TUINT8 m_aUnk0C[0x24 - 0x0c];
    TINT m_iUnk24;
};

TINT TUnk7F0DD94C::Unk7F0DDA30() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_iUnk68; }
TINT TUnk7F0DD94C::Unk7F0DDA44() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_iUnk6C; }
TINT TUnk7F0DD94C::Unk7F0DDA58() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_iUnk70; }
TINT TUnk7F0DD94C::Unk7F0DDA6C() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_iUnk40; }
TINT TUnk7F0DD94C::Unk7F0DDA80() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_iUnk44; }
TFLOAT TUnk7F0DD94C::Unk7F0DDBAC() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_fUnk24; }
TFLOAT TUnk7F0DD94C::Unk7F0DDBC0() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0DD94C::Unk7F0DDBD4() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_fUnk2C; }
TINT TUnk7F0DD94C::Unk7F0DDBE8() { return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_iUnk4C; }

TUnk7F0DD94C::~TUnk7F0DD94C() {}

TINT TUnk7F0DD94C::fn_7F0DD9B8()
{
    if (Owner(m_pOwner)->m_iUnk1f0 == 0)
        return fn_7F1645EC();
    return 0x1f;
}

TINT TUnk7F0DD94C::fn_7F0DD9F4()
{
    if (Owner(m_pOwner)->m_iUnk1f0 == 0)
        return fn_7F164628();
    return 0x19;
}

TFLOAT TUnk7F0DD94C::fn_7F0DDB6C()
{
    if (m_iUnk24 == 0)
        return Owner(m_pOwner)->m_pUnk78->m_pUnk14->m_fUnk90;
    return fn_7F15F8F4();
}

// ---------------------------------------------------------------------------
// TUnk7F0DDC88
// ---------------------------------------------------------------------------

class TUnk7F0DDC88 : public AEnemySchedule {
public:
    TUnk7F0DDC88();
    virtual ~TUnk7F0DDC88();
    virtual void v2() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void v3() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual void v4() __asm__("fn_7F0D4328");
    virtual void v5() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual void v6() __asm__("fn_7F0DDD28");
    virtual void v7() __asm__("fn_7F0D41F4");
    virtual void v8() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual void v9() __asm__("fn_7F0D2F14");
    virtual void v10() __asm__("fn_7F0D3638");
    virtual void v11() __asm__("fn_7F0D3E94");
    virtual void v12(TINT a_i) __asm__("fn_7F0DDCF4");
    virtual void v13() __asm__("fn_7F0D41C4");
    virtual void v14() __asm__("fn_7F0D41D4");
    virtual void v15() __asm__("fn_7F0D41E4");
    virtual void v16() __asm__("fn_7F0D4188");

    void fn_7F0D429C() __asm__("fn_7F0D429C");
    void fn_7F0D3F6C(TINT a_i) __asm__("fn_7F0D3F6C");
};

TUnk7F0DDC88::TUnk7F0DDC88() {}
TUnk7F0DDC88::~TUnk7F0DDC88() {}

void TUnk7F0DDC88::v6()
{
    fn_7F0D429C();
}

void TUnk7F0DDC88::v12(TINT a_i)
{
    if (a_i == 0x1c)
        Owner(m_pOwner)->m_iUnk1f0 = 0;
    fn_7F0D3F6C(a_i);
}
