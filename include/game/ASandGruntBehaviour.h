#ifndef GAME_ASANDGRUNTBEHAVIOUR_H
#define GAME_ASANDGRUNTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"
#include "game/AEnemySchedule.h"

// A sand grunt (or an enemy made from it) as its behaviour and schedule need
// it.
class ASandGruntOwner : public AEnemyBehaviourOwner {
public:
    TBOOL Unk7F0DA534() __asm__("Unk7F0DA534__10ASandGrunt");
    // Whether it can teleport there; keeps the place in m_vTeleport.
    TBOOL Unk7F0DA53C(const TVector4 &a_rcPosition) __asm__("fn_7F0DA53C");
    TBOOL IsLoaded() const TSTRIPPED;

    TUINT8 m_aUnk1A0[0x54];
    TINT m_iUnk1F4;       // 0x1F4: it's still hidden or on guard
    TVector4 m_vTeleport; // 0x200: VEC_ZERO for none
    TUINT8 m_aUnk210[0x14];
    TINT m_iAmmo;         // 0x224: of the grunts that shoot
};

inline TBOOL ASandGruntOwner::IsLoaded() const { return m_iAmmo != 0; }

// The sand grunt's behaviour, the base of the other grunts' (code in
// game/Unk7F0DA858.cpp).
class ASandGruntBehaviour : public AEnemyBehaviour {
public:
    ASandGruntBehaviour(ABaseEntity *a_pEntity);
    virtual ~ASandGruntBehaviour();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
};

// The sand grunt's schedules, the base of the other grunts' (code in
// game/Unk7F0DA93C.cpp).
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
