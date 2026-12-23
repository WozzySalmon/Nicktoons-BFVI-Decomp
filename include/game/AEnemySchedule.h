#ifndef GAME_AENEMYSCHEDULE_H
#define GAME_AENEMYSCHEDULE_H

#include "game/AAISchedule.h"
#include "toshi/TScheduleTable.h"

class AEnemyBehaviour;
class AEnemyBehaviourOwner;

// The schedules of the enemies (OpenToshi's), 0x4C bytes. Code in
// game/Unk7F0D2C6C.cpp.
class AEnemySchedule : public AAISchedule {
public:
    enum ENEMYSCHEDULE {
        ENEMYSCHEDULE_Spawn = 25,
        ENEMYSCHEDULE_StationaryAttack,
        ENEMYSCHEDULE_SurroundEnemy,
        ENEMYSCHEDULE_StareAtEnemy,
        ENEMYSCHEDULE_Taunt,
        ENEMYSCHEDULE_GotoScout,
        ENEMYSCHEDULE_Hidden,
        ENEMYSCHEDULE_Stunned,
        ENEMYSCHEDULE_Fall,
        ENEMYSCHEDULE_ChargeWayPoints,
        NUM_SCHEDULES = 10
    };

    AEnemySchedule(ABaseEntity *a_pEntity);
    virtual ~AEnemySchedule();
    virtual TUINT32 Unk7F0C4B94() const __asm__("fn_7F0D4328"); // OpenToshi's IsEnabled
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule) __asm__("fn_7F0D429C");
    virtual TBOOL StartSchedule(TINT a_eSchedule) __asm__("fn_7F0D41F4");
    virtual TBOOL StartTask(TINT a_eTask) __asm__("fn_7F0D2F14");
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime) __asm__("fn_7F0D3638");
    virtual void OnTaskFailed(TINT a_eTask) __asm__("fn_7F0D3E94");
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance) __asm__("fn_7F0D3F6C");
    virtual TFLOAT GetAttackRecoverTime() __asm__("fn_7F0D41C4");
    virtual TFLOAT GetGotoAttackTimeLimit() __asm__("fn_7F0D41D4");
    virtual TFLOAT GetGotoAttackTimeUpdate() __asm__("fn_7F0D41E4");
    virtual void HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rcGoal) __asm__("fn_7F0D4188");

    static void InitialiseStatic() __asm__("fn_7F0D2D08");

    // Whether a path is still being built for the task; starts the task's
    // states once it is there.
    TBOOL HasPathBuildJob(TINT a_eTask) __asm__("fn_7F0D4060");
    AEnemyBehaviourOwner *GetEnemy() const __asm__("fn_7F0D41BC");

    static const TScheduleTask ms_aSpawn[];
    static const TScheduleTask ms_aStationaryAttack[];
    static const TScheduleTask ms_aSurroundEnemy[];
    static const TScheduleTask ms_aTaunt[];
    static const TScheduleTask ms_aStareAtEnemy[];
    static const TScheduleTask ms_aGotoScout[];
    static const TScheduleTask ms_aHidden[];
    static const TScheduleTask ms_aStunned[];
    static const TScheduleTask ms_aFall[];
    static const TScheduleTask ms_aChargeWayPoints[];

    AEnemyBehaviour *m_pEnemyBehaviour; // 0x40
    TFLOAT m_fRepathTimer;              // 0x44: the way is checked again when it runs out
    TINT m_iNumPaths;                   // 0x48
};

#endif
