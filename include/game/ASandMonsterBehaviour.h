#ifndef GAME_ASANDMONSTERBEHAVIOUR_H
#define GAME_ASANDMONSTERBEHAVIOUR_H

#include "game/ASandGruntBehaviour.h"

// The sand monster as its behaviour and schedule need it.
class ASandMonsterOwner : public AEnemyBehaviourOwner {
public:
    TBOOL Unk7F0D920C() __asm__("Unk7F0D920C__12ASandMonster");
    TBOOL Unk7F0D9234() __asm__("Unk7F0D9234__12ASandMonster");
    TBOOL Unk7F0D9268() __asm__("Unk7F0D9268__12ASandMonster");
    void Unk7F0D9294() __asm__("Unk7F0D9294__12ASandMonster");
    ABaseEntity *Unk7F0D92B8() __asm__("Unk7F0D92B8__12ASandMonster");
};

// The data of the ASandMonster.
struct ASandMonsterData {
    TUINT8 m_aUnk00[0x30];
    TFLOAT m_fLOSMemoryTime; // 0x30
    TFLOAT m_fAttackedTimeOut; // 0x34
    TFLOAT m_fBeenAttackedTime; // 0x38
    TFLOAT m_fGotoAttackTimeLimit; // 0x3C
    TFLOAT m_fGotoAttackTimeUpdate; // 0x40
    TFLOAT m_fUnk44; // 0x44
    TINT m_iSelectEnemyType; // 0x48
    TINT m_iMobBehaviourType; // 0x4C
    TFLOAT m_afThreat[6]; // 0x50
    TINT m_iIdleType; // 0x68
    TINT m_iAttackType; // 0x6C
    TINT m_iAttackedType; // 0x70
    TUINT8 m_aUnk74[0x18];
    TFLOAT m_fChooseAttackRange0Min; // 0x8C
    TFLOAT m_fChooseAttackRange0Max; // 0x90
    TFLOAT m_fAttackRange0Min; // 0x94
    TFLOAT m_fAttackRange0Max; // 0x98
    TFLOAT m_fAttackRangeOptimal0; // 0x9C
    TFLOAT m_fAttackRecoverTime; // 0xA0
    TUINT8 m_aUnkA4[0x24];
    TFLOAT m_fChooseAttackRange1Min; // 0xC8
    TFLOAT m_fChooseAttackRange1Max; // 0xCC
    TFLOAT m_fAttackRange1Min; // 0xD0
    TFLOAT m_fAttackRange1Max; // 0xD4
    TUINT8 m_aUnkD8[0x4];
    TFLOAT m_fAttackRangeOptimal1; // 0xDC
};

// Its behaviour (code in game/Unk7F0D93E4.cpp).
class ASandMonsterBehaviour : public ASandGruntBehaviour {
public:
    ASandMonsterBehaviour(ABaseEntity *a_pEntity);
    virtual ~ASandMonsterBehaviour();
    virtual void OnScheduleFinished(TINT a_eSchedule, TINT a_iResult);
    virtual void SelectSchedule();
    virtual TFLOAT GetLOSMemoryTime();
    virtual TFLOAT GetAttackedTimeOut();
    virtual TFLOAT GetBeenAttackedTime();
    virtual TBOOL GetChooseAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TBOOL GetAttackRange(TFLOAT *a_pMin, TFLOAT *a_pMax, TINT a_iAttackType);
    virtual TFLOAT GetAttackRangeOptimal();
    virtual TINT GetAttackTypeForRanges(TINT a_iRanges);
    virtual TINT GetSelectEnemyType();
    virtual ABaseEntity *SelectEnemy();
    virtual TINT GetIdleType();
    virtual TINT GetAttackType();
    virtual TINT GetAttackedType();
    virtual void GetThreatFactors(TFLOAT *a_pUnk1, TFLOAT *a_pUnk2, TFLOAT *a_pUnk3, TFLOAT *a_pUnk4, TFLOAT *a_pUnk5, TFLOAT *a_pUnk6);
    virtual TINT GetMobBehaviourType();

    ASandMonsterData *GetData() const TSTRIPPED;
};

inline ASandMonsterData *ASandMonsterBehaviour::GetData() const { return (ASandMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

// Its schedules (code in game/Unk7F0D98B4.cpp).
class ASandMonsterSchedule : public ASandGruntSchedule {
public:
    enum {
        SANDMONSTERSCHEDULE_Stunned = 43,
        SANDMONSTERSCHEDULE_BlockMelee = 44
    };

    enum {
        TASK_Stunned = 40,
        TASK_BlockMelee = 41
    };

    ASandMonsterSchedule(ABaseEntity *a_pEntity);
    virtual ~ASandMonsterSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL CanScheduleInterrupt(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    static const TScheduleTask ms_aStunned[];
    static const TScheduleTask ms_aBlockMelee[];

    ASandMonsterData *GetData() const TSTRIPPED;
};

inline ASandMonsterData *ASandMonsterSchedule::GetData() const { return (ASandMonsterData *)((ABaseEntity *)m_pOwner)->GetTypeData(); }

#endif
