// Unit 0x7F0E6F68-0x7F0E722C: ADamnBirdBehaviour.
#include <new>
#include "game/AEnemyBehaviour.h"
#include "game/AEnemyTypeData.h"

struct ADamnBirdData : public AEnemyTypeData {
    TUINT8 m_aUnk80[0x4];
    TFLOAT m_fChooseAttackRangeMin;  // 0x84
    TFLOAT m_fChooseAttackRangeMax;  // 0x88
    TFLOAT m_fAttackRangeMin;        // 0x8C
    TFLOAT m_fAttackRangeMax;        // 0x90
    TFLOAT m_fAttackRangeOptimal;    // 0x94
};

class ADamnBirdBehaviour : public AEnemyBehaviour {
public:
    ADamnBirdBehaviour(ABaseEntity *a_pEntity) __asm__("fn_7F0E6F68");
    virtual ~ADamnBirdBehaviour();

    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetSelectEnemyType();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5,
                                  TFLOAT *a_pUnk6);
    virtual TINT GetMaxMobSquadSize();
    virtual TINT GetMobBehaviourType();

    ADamnBirdData *GetData() const TSTRIPPED;
};

inline ADamnBirdData *ADamnBirdBehaviour::GetData() const { return (ADamnBirdData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

ADamnBirdBehaviour::ADamnBirdBehaviour(ABaseEntity *a_pEntity)
    : AEnemyBehaviour(a_pEntity)
{
}

ADamnBirdBehaviour::~ADamnBirdBehaviour() {}

TINT ADamnBirdBehaviour::GetIdleType() { return GetData()->m_iIdleType; }
TINT ADamnBirdBehaviour::GetAttackType() { return GetData()->m_iAttackType; }
TINT ADamnBirdBehaviour::GetAttackedType() { return GetData()->m_iAttackedType; }
TINT ADamnBirdBehaviour::GetSelectEnemyType() { return GetData()->m_iSelectEnemyType; }
TINT ADamnBirdBehaviour::GetMaxMobSquadSize() { return GetData()->m_iMaxMobSquadSize; }

TBOOL ADamnBirdBehaviour::GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fChooseAttackRangeMin;
        *a_pMax = GetData()->m_fChooseAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetChooseAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TBOOL ADamnBirdBehaviour::GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType)
{
    if (a_iAttackType == -1)
        a_iAttackType = m_iAttackType;
    switch (a_iAttackType) {
    case 0:
        *a_pMin = GetData()->m_fAttackRangeMin;
        *a_pMax = GetData()->m_fAttackRangeMax;
        return TTRUE;
    default:
        return AAIBehaviour::GetAttackRange(a_pMin, a_pMax, a_iAttackType);
    }
}

TFLOAT ADamnBirdBehaviour::GetAttackRangeOptimal()
{
    switch (m_iAttackType) {
    case 0:
        return GetData()->m_fAttackRangeOptimal;
    default:
        return AAIBehaviour::GetAttackRangeOptimal();
    }
}

TFLOAT ADamnBirdBehaviour::GetLOSMemoryTime() { return GetData()->m_fLOSMemoryTime; }
TFLOAT ADamnBirdBehaviour::GetAttackedTimeOut() { return GetData()->m_fAttackedTimeOut; }
TFLOAT ADamnBirdBehaviour::GetBeenAttackedTime() { return GetData()->m_fBeenAttackedTime; }
TINT ADamnBirdBehaviour::GetMobBehaviourType() { return GetData()->m_iMobBehaviourType; }

void ADamnBirdBehaviour::GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5,
                                          TFLOAT *a_pUnk6)
{
    *a_pUnk1 = GetData()->m_afThreat[0];
    *a_pUnk2 = GetData()->m_afThreat[4];
    *a_pUnk3 = GetData()->m_afThreat[1];
    *a_pUnk4 = GetData()->m_afThreat[5];
    *a_pUnk5 = GetData()->m_afThreat[2];
    *a_pUnk6 = GetData()->m_afThreat[3];
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ADamnBirdBehaviour_Stripped()
{
    return -1.0f;
}
