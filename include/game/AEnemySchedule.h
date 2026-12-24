#ifndef GAME_AENEMYSCHEDULE_H
#define GAME_AENEMYSCHEDULE_H

#include "game/AAISchedule.h"
#include "toshi/TScheduleTable.h"

class AEnemy;
class AEnemyBehaviour;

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
    virtual TUINT32 IsEnabled() const; // OpenToshi's IsEnabled
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask) __asm__("fn_7F0D2F14");
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFailed(TINT a_eTask);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();
    virtual void HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rcGoal);

    static void InitialiseStatic();

    // Whether a path is still being built for the task; starts the task's
    // states once it is there.
    TBOOL HasPathBuildJob(TINT a_eTask);
    AEnemy *GetEnemy() const;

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
