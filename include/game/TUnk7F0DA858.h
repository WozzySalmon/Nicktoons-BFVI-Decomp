#ifndef GAME_TUNK7F0DA858_H
#define GAME_TUNK7F0DA858_H

#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class TUnk7F0DA858;

class ASandGrunt;

class TUnk7F15ED1C {
public:
    ASandGrunt *m_pOwner;
    TUINT32 m_uUnk04;
    virtual ~TUnk7F15ED1C();
};

class AEnemyBehaviour : public TUnk7F15ED1C {
public:
    AEnemyBehaviour() __asm__("__15AEnemyBehaviourP11ABaseEntity");
    virtual ~AEnemyBehaviour();

    TUINT8 m_aUnk0C[0x14];
    TINT m_iUnk20;
    TUINT8 m_aUnk24[4];
    TUINT8 m_aUnk28[0xBC];
    TINT m_iUnkE4;
    TUINT8 m_aUnkE8[8];

    TVector4 Unk7F0D1848(TFLOAT a_f, TINT a_i1, TINT a_i2) __asm__("GetEnemyPredictedPosition__15AEnemyBehaviourP11ACharEntityfPC8TVector4");
    TBOOL Unk7F15F7B8(const TVector4 &a_rVec, TINT a_i) __asm__("WithinAttackRange__12AAIBehaviourRC8TVector4i");
    TBOOL Unk7F0D1AC0(TFLOAT a_f, const TVector4 &a_rVec, TINT a_i0, TINT a_i1,
                      TINT a_i2, TINT a_i3, TINT a_i4,
                      const TVector4 &a_rZero) __asm__("GetSurroundPoint__15AEnemyBehaviourR8TVector4P11ABaseEntityfiiiiRC8TVector4");
};

class TUnk7F0DA858 : public AEnemyBehaviour {
public:
    TUnk7F0DA858();
    virtual ~TUnk7F0DA858();

    virtual void UnkSlot01() __asm__("Unk7F0C4B8C__15AEnemyBehaviourf");
    virtual void UnkSlot02() __asm__("Unk7F0C4B90__15AEnemyBehaviour");
    virtual void UnkSlot03() __asm__("Unk7F0C4B94__C15AEnemyBehaviour");
    virtual void UnkSlot04() __asm__("Unk7F0C4B9C__15AEnemyBehaviourP11ABaseEntityRC15AEntityIOPacket");
    virtual void UnkSlot05() __asm__("OnScheduleStarted__15AEnemyBehaviouri");
    virtual void UnkSlot06() __asm__("OnScheduleFinished__15AEnemyBehaviourii");
    virtual void UnkSlot07() __asm__("SelectSchedule__15AEnemyBehaviour");
    virtual void UnkSlot08() __asm__("UpdateEnvironment__15AEnemyBehaviour");
    virtual void UnkSlot09() __asm__("OnDeath__15AEnemyBehaviour");
    virtual void UnkSlot10() __asm__("SetSelectedEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot11() __asm__("IsEnemy__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot12() __asm__("ChooseAttack__12AAIBehaviourRC8TVector4ii");
    virtual void UnkSlot13() __asm__("EntityGroundPosition__12AAIBehaviourP8TVector4fP12TUnk7F082750i");
    virtual void UnkSlot14() __asm__("UpdateMemory__12AAIBehaviourf");
    virtual void UnkSlot15() __asm__("CustomizedUpdateEnvironment__12AAIBehaviouri");
    virtual void UnkSlot16() __asm__("OnEnemyInSight__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void UnkSlot17() __asm__("JustBeenAttacked__15AEnemyBehaviourP11ABaseEntity");
    virtual void UnkSlot18() __asm__("BeenAttackedTimedout__12AAIBehaviour");
    virtual void UnkSlot19() __asm__("GetLOSCollisionFunctor__15AEnemyBehaviour");
    virtual void UnkSlot20() __asm__("GetLOSMemoryTime__12AAIBehaviour");
    virtual void UnkSlot21() __asm__("GetAttackedTimeOut__12AAIBehaviour");
    virtual void UnkSlot22() __asm__("GetBeenAttackedTime__12AAIBehaviour");
    virtual void UnkSlot23() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void UnkSlot24() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual void UnkSlot25() __asm__("GetChooseAttackRange__12AAIBehaviourPfT1i");
    virtual void UnkSlot26() __asm__("GetAttackRange__12AAIBehaviourPfT1i");
    virtual void UnkSlot27() __asm__("GetAttackRangeOptimal__12AAIBehaviour");
    virtual void UnkSlot28() __asm__("GetAttackTypeForRanges__12AAIBehaviouri");
    virtual void UnkSlot29() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void UnkSlot30() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual void UnkSlot31() __asm__("GetSelectEnemyType__15AEnemyBehaviour");
    virtual void UnkSlot32() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual TINT UnkSlot33();
    virtual TINT UnkSlot34();
    virtual void UnkSlot35() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual void UnkSlot36() = 0;
    virtual void UnkSlot37() = 0;
    virtual void UnkSlot38() = 0;
    virtual void UnkSlot39() __asm__("GetThreatFactors__15AEnemyBehaviourPfN51");
    virtual void UnkSlot40() __asm__("GetMaxMobSquadSize__15AEnemyBehaviour");
    virtual void UnkSlot41() __asm__("GetSituation__15AEnemyBehaviour");
    virtual void UnkSlot42() __asm__("GetMobBehaviourType__15AEnemyBehaviour");

    TINT Unk7F0D0734() __asm__("SelectIdleSchedule__15AEnemyBehaviour");
    TINT Unk7F0D0A70() __asm__("SelectAttackSchedule__15AEnemyBehaviour");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

class TUnk158 {
public:
    TUINT8 m_aUnk00[0x1C];
    void *m_pUnk1C;
};

class AEnemy : public TObject {
public:
    virtual ~AEnemy();
    virtual void Unk7F0D9E14(TFLOAT a_fDeltaTime) __asm__("fn_7F0CCA5C");
    virtual void Unk7F0CCCF0() __asm__("fn_7F0CCCF0");
    virtual void Unk7F0E7D74() __asm__("fn_7F0CC740");
    virtual void Unk7F0CC7CC() __asm__("Unk7F0CC7CC__6AEnemy");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0E7DCC() __asm__("fn_7F0CC7D0");
    virtual void Unk7F0C23A4() __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CCBB0() __asm__("Unk7F0CCBB0__6AEnemyi");
    virtual void Unk7F0C4280() __asm__("fn_7F0C4280");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual void Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual TUnk158 *Unk7F0C4A00() __asm__("Unk7F0C4A00__11ACharEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0CDE50() __asm__("fn_7F0CDE50");
    virtual void Unk7F0C457C() __asm__("fn_7F0C457C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C4A08() __asm__("Unk7F0C4A08__11ACharEntity");
    virtual void Unk7F0C4A10() __asm__("Unk7F0C4A10__11ACharEntity");
    virtual void Unk7F0CE2BC() __asm__("Unk7F0CE2BC__6AEnemy");
    virtual void Unk7F0CED54() __asm__("fn_7F0CED54");
    virtual void Unk7F0C29C4() __asm__("fn_7F0C29C4");
    virtual void Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0CF084() __asm__("Unk7F0CF084__6AEnemy");
    virtual void Unk7F0CF08C() __asm__("Unk7F0CF08C__6AEnemy");
    virtual void Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0DA12C(TINT a_iUnk) __asm__("fn_7F0CD228");
    virtual void Unk7F0D9F88(TINT a_iUnk) __asm__("fn_7F0CCE84");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void UnkPure37() = 0;
    virtual void Unk7F0C49F0() __asm__("Unk7F0C49F0__11ACharEntity");
    virtual void Unk7F0C49F8() __asm__("Unk7F0C49F8__11ACharEntity");
    virtual void Unk7F0C4848() __asm__("Unk7F0C4848__11ACharEntity");
    virtual void Unk7F0C4A1C() __asm__("Unk7F0C4A1C__11ACharEntity");
    virtual void Unk7F0C4A28() __asm__("Unk7F0C4A28__11ACharEntity");
    virtual void Unk7F0C4A34() __asm__("Unk7F0C4A34__11ACharEntity");
    virtual void Unk7F0CED24() __asm__("Unk7F0CED24__6AEnemy");
    virtual void Unk7F0D9E90(TINT a_iUnk) __asm__("fn_7F0CDC24");

    TUINT8 m_aUnk04[8];
    TINT16 m_iState;
    TUINT8 m_aUnk0E[0x40 - 0x0E];
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x150 - 0x50];
    TINT m_iUnk150;
    TUINT8 m_aUnk154[0x1F0 - 0x154];
};

class ASandGrunt : public AEnemy {
public:
    TBOOL Unk7F0DA534() __asm__("Unk7F0DA534__10ASandGrunt");
    TBOOL Unk7F0DA53C(const TVector4 &a_rVec) __asm__("fn_7F0DA53C");

    TFLOAT m_fUnk1F0;
    TINT m_iUnk1F4;
    TUINT8 m_aUnk1F8[8];
    TVector4 m_vUnk200;
};

#endif
