#ifndef GAME_TUNK7F164580_H
#define GAME_TUNK7F164580_H

#include "game/AEnemyBehaviour.h"

// The base of the turf grunts' behaviour (code in game/Unk7F162148.cpp).
class TUnk7F164580 : public AEnemyBehaviour {
public:
    TUnk7F164580(ABaseEntity *a_pEntity);
    virtual ~TUnk7F164580();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
};

#endif
