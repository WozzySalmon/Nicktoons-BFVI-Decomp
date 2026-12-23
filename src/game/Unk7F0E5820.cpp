// Seeded unit game/Unk7F0E5820.cpp (remaining functions are still original bytes).

#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/Defines.h"
#include "toshi/TScheduleTask.h"
#include "toshi/TScheduleEntry.h"
#include "game/AEnemyScheduleStandIn.h"

struct TUnk7F0E5820L3 {
    TUINT8 m_aPad00[0x28];
    TFLOAT m_fUnk28;
    TFLOAT m_fUnk2C;
    TFLOAT m_fUnk30;
    TFLOAT m_fUnk34;
    TFLOAT m_fUnk38;
    TUINT8 m_aPad3C[0x4];
    TUINT32 m_uiUnk40;
    TUINT32 m_uiUnk44;
    TUINT8 m_aPad48[0x4];
    TUINT32 m_uiUnk4C;
    TUINT8 m_aPad50[0x18];
    TUINT32 m_uiUnk68;
    TUINT32 m_uiUnk6C;
    TUINT32 m_uiUnk70;
    TUINT8 m_aPad74[0x9C - 0x74];
    TFLOAT m_fUnk9C;
    TUINT8 m_aPadA0[0xD0 - 0xA0];
    TFLOAT m_fUnkD0;
    TUINT8 m_aPadD4[0xF8 - 0xD4];
    TINT m_iUnkF8;
};
struct TUnk7F0E5820L2 { TUINT8 m_aPad[0x14]; TUnk7F0E5820L3 *m_pUnk14; };
struct TUnk7F0E5820L1 {
    TUINT8 m_aPad[0x78];
    TUnk7F0E5820L2 *m_pUnk78;
    TUINT8 m_aPad7C[0x204 - 0x7C];
    TINT m_iUnk204;
    TUINT8 m_aPad208[0x248 - 0x208];
    TINT m_iUnk248;
};

class TUnk7F15ED1C {
public:
    TUnk7F0E5820L1 *m_pUnk00;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class AEnemyBehaviour : public TUnk7F15ED1C {
public:
    AEnemyBehaviour() __asm__("__15AEnemyBehaviourP11ABaseEntity");
    virtual ~AEnemyBehaviour();
    TUINT8 m_aUnk0C[0x18];
    TINT m_iUnk24;
    TUINT8 m_aUnk28[0xc8];
};

class TUnk7F0E5820 : public AEnemyBehaviour {
public:
    virtual ~TUnk7F0E5820();
    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__15AEnemyBehaviourf");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__15AEnemyBehaviour");
    virtual void UnkSlot03() __asm__("Unk7F0C4B94__C15AEnemyBehaviour");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__15AEnemyBehaviourP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot05() __asm__("OnScheduleStarted__15AEnemyBehaviouri");
    virtual void Unk7F0E5894() __asm__("fn_7F0E5894");
    virtual void Unk7F0E5CE4() __asm__("fn_7F0E5CE4");
    virtual void UnkSlot08() __asm__("UpdateEnvironment__15AEnemyBehaviour");
    virtual void UnkSlot09() __asm__("OnDeath__15AEnemyBehaviour");
    virtual void UnkSlot10() __asm__("SetSelectedEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot11() __asm__("IsEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual TINT Unk7F0E59C0(TINT a_i0, TBOOL a_b0);
    virtual void UnkSlot13() __asm__("EntityGroundPosition__12AAIBehaviourP8TVector4fP12TUnk7F082750i");
    virtual void UnkSlot14() __asm__("UpdateMemory__12AAIBehaviourf");
    virtual void UnkSlot15() __asm__("CustomizedUpdateEnvironment__12AAIBehaviouri");
    virtual void UnkSlot16() __asm__("OnEnemyInSight__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void UnkSlot17() __asm__("JustBeenAttacked__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot18() __asm__("BeenAttackedTimedout__12AAIBehaviour");
    virtual void UnkSlot19() __asm__("GetLOSCollisionFunctor__15AEnemyBehaviour");
    virtual TFLOAT Unk7F0E5BE8() const;
    virtual TFLOAT Unk7F0E5BFC() const;
    virtual TFLOAT Unk7F0E5C10() const;
    virtual void UnkSlot23() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void UnkSlot24() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void Unk7F0E5A48() __asm__("fn_7F0E5A48");
    virtual void Unk7F0E5AE8() __asm__("fn_7F0E5AE8");
    virtual TFLOAT Unk7F0E5B88();
    virtual void UnkSlot28() __asm__("fn_7F0E5DB8");
    virtual void UnkSlot29() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void UnkSlot30() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual TUINT32 Unk7F0E5998() const;
    virtual void UnkSlot32() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual void UnkSlot33() __asm__("SelectIdleSchedule__15AEnemyBehaviour");
    virtual void UnkSlot34() __asm__("SelectAttackSchedule__15AEnemyBehaviour");
    virtual void UnkSlot35() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual TUINT32 Unk7F0E595C() const __asm__("fn_7F0E595C");
    virtual TUINT32 Unk7F0E5970() const;
    virtual TUINT32 Unk7F0E5984() const;
    virtual void Unk7F0E5C38() __asm__("fn_7F0E5C38");
    virtual TUINT32 Unk7F0E59AC() const;
    virtual void Unk7F0E5CC4();
    virtual TUINT32 Unk7F0E5C24() const;

    TFLOAT Unk7F0E6584() const;
    TFLOAT Unk7F0E6598() const;
    TINT fn_7F15F604(TINT a_i0, TBOOL a_b0) __asm__("ChooseAttack__12AAIBehaviourRC8TVector4ii");
    TFLOAT fn_7F15F8F4() __asm__("GetAttackRangeOptimal__12AAIBehaviour");
    void fn_7F0D06F8() __asm__("GetSituation__15AEnemyBehaviour");

    TINT m_iUnkF0;
};

TUINT32 TUnk7F0E5820::Unk7F0E595C() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk68; }
TUINT32 TUnk7F0E5820::Unk7F0E5970() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk6C; }
TUINT32 TUnk7F0E5820::Unk7F0E5984() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk70; }
TUINT32 TUnk7F0E5820::Unk7F0E5998() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk40; }
TUINT32 TUnk7F0E5820::Unk7F0E59AC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk44; }
TFLOAT TUnk7F0E5820::Unk7F0E5BE8() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk28; }
TFLOAT TUnk7F0E5820::Unk7F0E5BFC() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk2C; }
TFLOAT TUnk7F0E5820::Unk7F0E5C10() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk30; }
TUINT32 TUnk7F0E5820::Unk7F0E5C24() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_uiUnk4C; }
TFLOAT TUnk7F0E5820::Unk7F0E6584() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk34; }
TFLOAT TUnk7F0E5820::Unk7F0E6598() const { return m_pUnk00->m_pUnk78->m_pUnk14->m_fUnk38; }

void TUnk7F0E5820::Unk7F0E5CC4()
{
    fn_7F0D06F8();
}

struct TScheduleTable1 {
    TINT m_iBase;
    TScheduleEntry m_aEntries[1];

    TScheduleTable1() : m_iBase(-1) {}
};

extern const TScheduleTask lbl_80136BA0[] __asm__("lbl_80136BA0");
extern const TCHAR lbl_8005DD60[] __asm__("lbl_8005DD60");

TScheduleTable1 lbl_800CD8D8;

class TUnk7F0E5E88 : public AEnemySchedule {
public:
    TUnk7F0E5E88();
    virtual ~TUnk7F0E5E88();
    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__11AAISchedulef");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__11AAISchedule");
    virtual void UnkSlot03() __asm__("fn_7F0D4328");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__12TUnk7F0C4B38");
    virtual TScheduleEntry *Unk7F0E65AC(TINT a_iId);
    virtual void UnkSlot06() __asm__("fn_7F0D41F4");
    virtual void UnkSlot07() __asm__("CanScheduleInterrupt__11AAISchedulei");
    virtual void UnkSlot08() __asm__("fn_7F0E5F44");
    virtual void UnkSlot09() __asm__("fn_7F0E6238");
    virtual void UnkSlot10() __asm__("fn_7F0D3E94");
    virtual void UnkSlot11() __asm__("fn_7F0D3F6C");
    virtual void UnkSlot12() __asm__("fn_7F0E64FC");
    virtual TFLOAT Unk7F0E6584() const __asm__("Unk7F0E6584__C12TUnk7F0E5820");
    virtual TFLOAT Unk7F0E6598() const __asm__("Unk7F0E6598__C12TUnk7F0E5820");
    virtual void UnkSlot15() __asm__("fn_7F0D4188");

    void Unk7F0E5EF4();
    TScheduleEntry *fn_7F0D429C(TINT a_iId) __asm__("fn_7F0D429C");
};

void TUnk7F0E5E88::Unk7F0E5EF4()
{
    lbl_800CD8D8.m_iBase = 0x2f;
    lbl_800CD8D8.m_aEntries[0].Set(0x2f, lbl_80136BA0, 1, 2, lbl_8005DD60);
}
