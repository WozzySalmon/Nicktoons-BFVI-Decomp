// Unit 0x7F0E0B0C-0x7F0E0DD0: AVolcanicGruntMeleeBehaviour.

#include <new>
#include "game/TGruntMissileData.h"

class AVolcanicGruntMeleeBehaviour : public AEnemyBehaviour {
public:
    AVolcanicGruntMeleeBehaviour();
    virtual ~AVolcanicGruntMeleeBehaviour();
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
    virtual TFLOAT Unk7F0E0CF4();
    virtual TFLOAT Unk7F0E0D08();
    virtual TFLOAT Unk7F0E0D1C();
    virtual void UnkSlot23() __asm__("CalculateEnemyThreat__15AEnemyBehaviourPQ212AAIBehaviour5Enemyff");
    virtual void UnkSlot24() __asm__("AddedNewEnemy__15AEnemyBehaviourPQ212AAIBehaviour5Enemy");
    virtual TBOOL Unk7F0E0BDC(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex);
    virtual TBOOL Unk7F0E0C48(TFLOAT *a_pOut0, TFLOAT *a_pOut1, TINT a_iIndex);
    virtual TFLOAT Unk7F0E0CB4();
    virtual void UnkSlot28() __asm__("GetAttackTypeForRanges__12AAIBehaviouri");
    virtual void UnkSlot29() __asm__("GetAttackPoint__15AEnemyBehaviourP11ABaseEntityP8TVector4f");
    virtual void UnkSlot30() __asm__("Unk7F0D0E74__15AEnemyBehaviourP11ABaseEntityi");
    virtual TUINT32 Unk7F0E0BB4();
    virtual void UnkSlot32() __asm__("SelectEnemy__15AEnemyBehaviour");
    virtual void UnkSlot33() __asm__("SelectIdleSchedule__15AEnemyBehaviour");
    virtual void UnkSlot34() __asm__("SelectAttackSchedule__15AEnemyBehaviour");
    virtual void UnkSlot35() __asm__("SelectAttackedSchedule__15AEnemyBehaviour");
    virtual TUINT32 Unk7F0E0B78();
    virtual TUINT32 Unk7F0E0B8C();
    virtual TUINT32 Unk7F0E0BA0();
    virtual void Unk7F0E0D44(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5);
    virtual TUINT32 Unk7F0E0BC8();
    virtual void UnkSlot41() __asm__("GetSituation__15AEnemyBehaviour");
    virtual TUINT32 Unk7F0E0D30();

    TFLOAT fn_7F15F8F4() __asm__("GetAttackRangeOptimal__12AAIBehaviour");
    TBOOL Unk7F15F8C4(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("GetChooseAttackRange__12AAIBehaviourPfT1i");
    TBOOL Unk7F15F8DC(TFLOAT *a_pOut0, TFLOAT *a_pOut1) __asm__("GetAttackRange__12AAIBehaviourPfT1i");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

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

TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0CB4()
{
    if (m_iUnk24 == 0)
        return m_pEntity->m_pTypeData->m_pData->m_f90;
    return fn_7F15F8F4();
}

TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0CF4() { return m_pEntity->m_pTypeData->m_pData->m_f24; }

TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0D08() { return m_pEntity->m_pTypeData->m_pData->m_f28; }

TFLOAT AVolcanicGruntMeleeBehaviour::Unk7F0E0D1C() { return m_pEntity->m_pTypeData->m_pData->m_f2c; }

TUINT32 AVolcanicGruntMeleeBehaviour::Unk7F0E0D30() { return m_pEntity->m_pTypeData->m_pData->m_u4c; }

void AVolcanicGruntMeleeBehaviour::Unk7F0E0D44(TFLOAT *a_p0, TFLOAT *a_p1, TFLOAT *a_p2, TFLOAT *a_p3, TFLOAT *a_p4, TFLOAT *a_p5)
{
    *a_p0 = m_pEntity->m_pTypeData->m_pData->m_f50;
    *a_p1 = m_pEntity->m_pTypeData->m_pData->m_f60;
    *a_p2 = m_pEntity->m_pTypeData->m_pData->m_f54;
    *a_p3 = m_pEntity->m_pTypeData->m_pData->m_f64;
    *a_p4 = m_pEntity->m_pTypeData->m_pData->m_f58;
    *a_p5 = m_pEntity->m_pTypeData->m_pData->m_f5c;
}

TFLOAT AVolcanicGruntMeleeBehaviour::UnkStripped() { return -1.0f; }
