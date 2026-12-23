// ATurfGrunt: a grunt enemy (abstract base of ATurfGruntMelee).
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TDList.h"
#include "game/TUnk158.h"

// A list node with a polymorphic part at 0x8. Only slot 7 is called here.
class TUnk160 : public TGenericDList::TNode {
public:
    virtual void UnkSlot1();
    virtual void UnkSlot2();
    virtual void UnkSlot3();
    virtual void UnkSlot4();
    virtual void UnkSlot5();
    virtual void UnkSlot6();
    virtual void UnkSlot7(TINT a_iUnk);
};

class AEnemy : public TObject {
public:
    AEnemy() __asm__("__6AEnemy");

    virtual ~AEnemy();
    virtual void UnkSlot4() __asm__("Unk7F0C210C__6AEnemyf");
    virtual void UnkSlot5() __asm__("Unk7F0C27F0__6AEnemyi");
    virtual void UnkSlot6() __asm__("Unk7F0C211C__6AEnemy");
    virtual void UnkSlot7() __asm__("Unk7F0C27F4__6AEnemy");
    virtual void UnkSlot8() __asm__("Destroy__11ABaseEntity");
    virtual void UnkSlot9() __asm__("Unk7F0C27F8__6AEnemy");
    virtual void UnkSlot10() __asm__("fn_7F0C23A4");
    virtual void UnkSlot11() __asm__("fn_7F0C27FC");
    virtual void Unk12(TBOOL a_bUnk) __asm__("Unk7F0C2808__6AEnemyi");
    virtual void UnkSlot13() __asm__("fn_7F0C4280");
    virtual void UnkSlot14() __asm__("fn_7F0C2870");
    virtual void UnkSlot15() __asm__("fn_7F0C289C");
    virtual void UnkSlot16() __asm__("fn_7F0CC3F0");
    virtual void UnkSlot17() __asm__("fn_7F0CC3F8");
    virtual void UnkSlot18() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void UnkSlot19() __asm__("fn_7F0CC400");
    virtual void UnkSlot20() __asm__("HandleEntityIO__6AEnemyP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot21() __asm__("fn_7F0C457C");
    virtual void UnkSlot22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void UnkSlot23() __asm__("fn_7F0CC1B8");
    virtual void UnkSlot24() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void UnkSlot25() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void UnkSlot26() __asm__("Unk7F0C2988__6AEnemy");
    virtual void UnkSlot27() __asm__("Unk7F0C2284__6AEnemyG8TVector4");
    virtual void UnkSlot28() __asm__("fn_7F0C29C4");
    virtual void UnkSlot29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void UnkSlot30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void UnkSlot31() __asm__("fn_7F0C29A0");
    virtual void UnkSlot32() __asm__("Unk7F0C29AC__6AEnemy");
    virtual void UnkSlot33() __asm__("Unk7F0C29B4__6AEnemy");
    virtual void UnkSlot34() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DD190(TINT a_iUnk) __asm__("Unk7F0C29BC__6AEnemyi");
    virtual void Unk7F0DD0F4(TINT a_iUnk) __asm__("Unk7F0C29C0__6AEnemyi");
    virtual void UnkSlot37() __asm__("fn_7F0CC408");
    virtual void UnkSlot38() = 0;
    virtual TUnk160 *Unk39() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void UnkSlot40() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void UnkSlot41() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void UnkSlot42() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void UnkSlot43() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void UnkSlot44() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void UnkSlot45() __asm__("GetFleeRange__6AEnemy");
    virtual void Unk7F0DD050(TINT a_iUnk) __asm__("StartStatesForTask__6AEnemyi");
    virtual void UnkSlot47() __asm__("Unk7F0C4A4C__11ACharEntity");
    virtual void UnkSlot48() __asm__("HandleTaskFailed__11ACharEntityi");
    virtual void UnkSlot49() __asm__("HandleTaskFinished__11ACharEntityii");
    virtual void UnkSlot50() = 0;
    virtual void UnkSlot51() __asm__("Unk7F0C4A5C__11ACharEntity");
    virtual void UnkSlot52() __asm__("fn_7F0C431C");
    virtual void UnkSlot53() __asm__("OnRecoil__6AEnemyi");
    virtual void UnkSlot54() = 0;
    virtual void UnkSlot55() = 0;
    virtual void UnkSlot56() __asm__("fn_7F0C2F78");
    virtual void UnkSlot57() __asm__("fn_7F0C3440");
    virtual void UnkSlot58() __asm__("CanHit__6AEnemyP11ABaseEntity");
    virtual void UnkSlot59() __asm__("fn_7F0C3174");
    virtual void Unk7F0DD0A8() __asm__("UpdateCurrentStateTask__6AEnemyf");
    virtual void UnkSlot61() __asm__("UpdateFacing__6AEnemyf");
    virtual void UnkSlot62() __asm__("fn_7F0C3F20");
    virtual void UnkSlot63() __asm__("fn_7F0C3F50");
    virtual void UnkSlot64() __asm__("UpdateKnock__6AEnemyf");
    virtual void UnkSlot65() __asm__("Unk7F0C4A88__11ACharEntity");
    virtual void UnkSlot66() __asm__("Unk7F0C4A94__11ACharEntity");
    virtual void UnkSlot67() __asm__("InitIdleState__6AEnemy");
    virtual void UnkSlot68() __asm__("UpdateIdleState__6AEnemyf");
    virtual void UnkSlot69() __asm__("InitFidgetState__6AEnemy");
    virtual void UnkSlot70() __asm__("UpdateFidgetState__6AEnemyf");
    virtual void UnkSlot71() __asm__("InitMoveState__6AEnemy");
    virtual void UnkSlot72() __asm__("UpdateMoveState__6AEnemyf");
    virtual void UnkSlot73() __asm__("Unk7F0C4ABC__11ACharEntity");
    virtual void UnkSlot74() __asm__("Unk7F0C4AC0__11ACharEntity");
    virtual void UnkSlot75() __asm__("fn_7F0C3380");
    virtual void UnkSlot76() __asm__("fn_7F0C33BC");
    virtual void UnkSlot77() __asm__("Unk7F0C4AC8__11ACharEntity");
    virtual void UnkSlot78() __asm__("Unk7F0C4ACC__11ACharEntity");
    virtual void UnkSlot79() __asm__("InitDeathState__6AEnemy");
    virtual void UnkSlot80() __asm__("UpdateDeathState__6AEnemyf");
    virtual void UnkSlot81() = 0;
    virtual void Unk7F0DCF60(TINT a_iUnk, TBOOL a_bUnk) __asm__("SetActive__6AEnemyii");
    virtual TBOOL Unk7F0DD01C();
    virtual void UnkSlot84() __asm__("OnDeath__6AEnemyRC15AEntityIOPacket");
    virtual void UnkSlot85() __asm__("Unk85__6AEnemy");
    virtual void UnkSlot86() __asm__("GetMaxTasks__6AEnemy");
    virtual void UnkSlot87() __asm__("GetLeaderRange__6AEnemy");
    virtual void UnkSlot88() __asm__("GetFidgetFreq__6AEnemy");
    virtual void UnkSlot89() __asm__("Unk89__6AEnemyP11ABaseEntity");
    virtual void UnkSlot90() __asm__("TakeDamage__6AEnemyi");
    virtual void UnkSlot91() __asm__("Unk91__6AEnemy");
    virtual void UnkSlot92() __asm__("CanChangeEnemy__6AEnemy");
    virtual void UnkSlot93() __asm__("OnInactiveTimeOut__6AEnemy");
    virtual void UnkSlot94() __asm__("UpdateLowLOD__6AEnemyf");
    virtual void UnkSlot95() __asm__("UpdateMediumLOD__6AEnemyf");
    virtual void UnkSlot96() __asm__("InitTask12State__6AEnemy");
    virtual void UnkSlot97() __asm__("UpdateTask12State__6AEnemyf");
    virtual void UnkSlot98() __asm__("InitTask31State__6AEnemy");
    virtual void UnkSlot99() __asm__("UpdateTask31State__6AEnemyf");
    virtual void Unk7F0DD1C4();
    virtual TBOOL Unk7F0DD1E8() __asm__("fn_7F0C21CC");
    virtual void UnkSlot102() __asm__("InitTask34State__6AEnemy");
    virtual void UnkSlot103() __asm__("UpdateTask34State__6AEnemyf");
    virtual void UnkSlot104() __asm__("Unk104__6AEnemyf");
    virtual void UnkSlot105() __asm__("InitFallState__6AEnemy");
    virtual void UnkSlot106() __asm__("UpdateFallState__6AEnemyf");
    virtual void UnkSlot107() __asm__("StartJump__6AEnemyRC8TVector4i");
    virtual void UnkSlot108() __asm__("GetJumpSpeed__6AEnemy");
    virtual void UnkSlot109() __asm__("GetJumpMin__6AEnemy");
    virtual void UnkSlot110() __asm__("GetJumpMax__6AEnemy");
    virtual void UnkSlot111() __asm__("GetJumpExtra__6AEnemy");
    virtual void UnkSlot112() __asm__("Unk112__6AEnemyP11ABaseEntity");
    virtual void UnkSlot113() __asm__("Unk113__6AEnemy");
    virtual void UnkSlot114() __asm__("GetWidthScale__6AEnemy");
    virtual void UnkSlot115() __asm__("SetAlpha__6AEnemyf");
    virtual void UnkSlot116() __asm__("CanPlayFallSchedule__6AEnemy");
    virtual void UnkSlot117() __asm__("Unk117__6AEnemyR8TVector4i");
    virtual void UnkSlot118() __asm__("Unk118__6AEnemy");
    virtual void Unk7F0DD208();
    virtual TBOOL Unk7F0DD2C4();

    void UnkInit() __asm__("__6AEnemy");
    void Unk7F0C2090(TINT a_iUnk) __asm__("fn_7F0C2090");

    static TClass ms_oClass;

    TUINT8 m_aUnk04[8];     // 0x04..0x0B
    TINT16 m_iUnk0C;        // 0x0C
    TUINT8 m_aUnk0E[0x142]; // 0x0E..0x14F
    TINT m_iUnk150;         // 0x150
    TUINT8 m_aUnk154[4];    // 0x154..0x157
    TUnk158 *m_pUnk158;     // 0x158
    TUINT8 m_aUnk15C[4];    // 0x15C..0x15F
    TUnk160 *m_pUnk160;     // 0x160
    TUINT8 m_aUnk164[0x8c]; // 0x164..0x1EF
};

class ATurfGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    ATurfGrunt();
    virtual ~ATurfGrunt();

    virtual void Unk7F0DD190(TINT a_iUnk);
    virtual void Unk7F0DD0F4(TINT a_iUnk);
    virtual void Unk7F0DD050(TINT a_iUnk);
    virtual void Unk7F0DD0A8();
    virtual void Unk7F0DCF60(TINT a_iUnk, TBOOL a_bUnk);
    virtual TBOOL Unk7F0DD01C();
    virtual void Unk7F0DD1C4();
    virtual TBOOL Unk7F0DD1E8();
    virtual void Unk7F0DD208();
    virtual TBOOL Unk7F0DD2C4();

    TINT m_iUnk1F0;        // 0x1F0
    TUINT8 m_aUnk1F4[0xc]; // 0x1F4..0x1FF
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TDEFINE_CLASS_NORUNTIME(ATurfGrunt, AEnemy, 0x10000, 1);

ATurfGrunt::ATurfGrunt()
{
    m_iUnk1F0 = 0;
}

ATurfGrunt::~ATurfGrunt() {}

void ATurfGrunt::Unk7F0DCF60(TINT a_iUnk, TBOOL a_bUnk)
{
    AEnemy::Unk7F0DCF60(a_iUnk, TFALSE);
    if (a_iUnk) {
        if (a_bUnk) {
            m_iUnk1F0 = 1;
            Unk39()->UnkSlot7(0x1f);
        } else {
            Unk39()->UnkSlot7(0x19);
        }
    }
}

TBOOL ATurfGrunt::Unk7F0DD01C()
{
    switch (m_iUnk0C) {
    case 0x0f:
    case 0x10:
    case 0x13:
    case 0x14:
        return TTRUE;
    default:
        return TFALSE;
    }
}

void ATurfGrunt::Unk7F0DD050(TINT a_iUnk)
{
    if (a_iUnk == 0x23)
        Unk7F0DD208();
    AEnemy::Unk7F0DD050(a_iUnk);
}

void ATurfGrunt::Unk7F0DD0A8()
{
    if (m_iUnk150 != 0x23) {
        AEnemy::Unk7F0DD0A8();
        return;
    }
    Unk7F0DD2C4();
}

void ATurfGrunt::Unk7F0DD0F4(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 0x13:
        Unk12(TFALSE);
        m_pUnk158->m_iUnk8C = 0;
        break;
    case 0x14:
        Unk12(TTRUE);
        m_pUnk158->m_iUnk8C = -0xb1;
        break;
    default:
        AEnemy::Unk7F0DD0F4(a_iUnk);
        break;
    }
}

void ATurfGrunt::Unk7F0DD190(TINT a_iUnk)
{
    if (a_iUnk == 0x14)
        m_iUnk1F0 = 0;
    else
        AEnemy::Unk7F0DD190(a_iUnk);
}

void ATurfGrunt::Unk7F0DD1C4()
{
    Unk7F0C2090(0x14);
}

TBOOL ATurfGrunt::Unk7F0DD1E8()
{
    return AEnemy::Unk7F0DD1E8();
}

void ATurfGrunt::Unk7F0DD208()
{
    Unk7F0C2090(0x13);
}

inline TBOOL ATurfGrunt::Unk7F0DD2C4()
{
    return TFALSE;
}

TFLOAT ATurfGrunt::UnkStripped() { return -1.0f; }
