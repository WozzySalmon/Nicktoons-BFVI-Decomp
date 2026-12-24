#ifndef GAME_ATURFGRUNTBEHAVIOUR_H
#define GAME_ATURFGRUNTBEHAVIOUR_H

#include "game/AEnemyBehaviour.h"

// The base of the turf grunts' behaviour (code in game/AEntityPoseController.cpp).
class ATurfGruntBehaviour : public AEnemyBehaviour {
public:
    ATurfGruntBehaviour(ABaseEntity *a_pEntity);
    virtual ~ATurfGruntBehaviour();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
};

#endif
