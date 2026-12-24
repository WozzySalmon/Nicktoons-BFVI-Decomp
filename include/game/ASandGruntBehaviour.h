#ifndef GAME_ASANDGRUNTBEHAVIOUR_H
#define GAME_ASANDGRUNTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"
#include "game/ASandGrunt.h"

// The sand grunt's behaviour, the base of the other grunts' (code in
// game/ASandGruntBehaviour.cpp).
class ASandGruntBehaviour : public AEnemyBehaviour {
public:
    ASandGruntBehaviour(ABaseEntity *a_pEntity);
    virtual ~ASandGruntBehaviour();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
};

// The sand grunt's schedules, the base of the other grunts' (code in
// game/ASandGruntSchedule.cpp).
class ASandGruntSchedule : public AEnemySchedule {
public:
    enum {
        SANDGRUNTSCHEDULE_Teleport = 37
    };

    enum {
        TASK_Teleport = 38
    };

    ASandGruntSchedule(ABaseEntity *a_pEntity);
    virtual ~ASandGruntSchedule();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);
    virtual void HandleFailedPathBuildJob(TINT a_eTask, const TVector4 &a_rcGoal);

    static void InitialiseStatic();

    static const TScheduleTask ms_aTeleport[];
};

#endif
