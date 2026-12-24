#ifndef GAME_APLAYERSCHEDULE_H
#define GAME_APLAYERSCHEDULE_H

#include "game/AAISchedule.h"
#include "toshi/TScheduleTable.h"

class ABaseEntity;
class APlayerBehaviour;
class APlayerEntity;

// The schedules of a player the AI plays, the companion (0x70 bytes). The name
// is Nicktoons Unite!'s; the schedules have their own names in the code. Code
// in game/APlayerSchedule.cpp.
class APlayerSchedule : public AAISchedule {
public:
    enum PLAYERSCHEDULE {
        PLAYERSCHEDULE_Cower = 13,
        PLAYERSCHEDULE_InteractLever,
        PLAYERSCHEDULE_GoToRun = 18,
        PLAYERSCHEDULE_GoToWalk,
        PLAYERSCHEDULE_AIHint,
        PLAYERSCHEDULE_Celebrate,
        PLAYERSCHEDULE_AvoidPlayer,
        NUM_SCHEDULES = 10
    };

    // The tasks of its own
    enum {
        TASK_Cower = 18,
        TASK_WalkToHint = 19,
        TASK_InteractLever = 20,
        TASK_GoToRun = 21,
        TASK_GoToWalk = 22,
        TASK_GoToHint = 23,
        TASK_Hint = 24,
        TASK_CelebrateWait = 25,
        TASK_Celebrate = 26,
        TASK_AvoidPlayer = 27
    };

    APlayerSchedule(ABaseEntity *a_pEntity);
    virtual ~APlayerSchedule();
    virtual TUINT32 IsEnabled() const;
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule);
    virtual TBOOL StartTask(TINT a_eTask);
    virtual void UpdateTask(TINT a_eTask, TFLOAT a_fDeltaTime);
    virtual void OnTaskFailed(TINT a_eTask);
    virtual void OnTaskFinished(TINT a_eTask, TBOOL a_bNoAdvance);
    virtual TFLOAT GetAttackRecoverTime();
    virtual TFLOAT GetGotoAttackTimeLimit();
    virtual TFLOAT GetGotoAttackTimeUpdate();

    static void InitialiseStatic();

    // Where to step out of the way of an entity that comes along a_rcDirection.
    TBOOL GetAvoidPosition(const TVector4 &a_rcDirection, ABaseEntity *a_pEntity, TVector4 &a_rvPosition);
    // Is a player about to run into it? Returns the way that one moves, too.
    TBOOL FindPlayerToAvoid(TVector4 &a_rvDirection, ABaseEntity *&a_rpPlayer);
    APlayerEntity *GetPlayer() const;
    TBOOL StartPathBuildJob(const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TBOOL a_bAuxPath);

    static const TScheduleTask ms_aCower[];
    static const TScheduleTask ms_aInteractLever[];
    static const TScheduleTask ms_aAIHint[];
    static const TScheduleTask ms_aGoToRun[];
    static const TScheduleTask ms_aGoToWalk[];
    static const TScheduleTask ms_aCelebrate[];
    static const TScheduleTask ms_aAvoidPlayer[];

    APlayerBehaviour *m_pPlayerBehaviour; // 0x40
    TUINT8 m_aUnk44[0x4];
    TBOOL m_bNextPath;                    // 0x48: the path to where the leader is now is being built
    TBOOL m_bFollowNextPath;              // 0x4C: it is there
    APlayerEntity *m_pLeader;             // 0x50: the player it follows
    ABaseEntity *m_pAvoidEntity;          // 0x54: the player it gets out of the way of
    TVector4 m_vAvoidDirection;           // 0x60: the way that one moves
};

#endif
