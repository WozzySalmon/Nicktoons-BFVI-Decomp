#ifndef GAME_TUNK7F164580_H
#define GAME_TUNK7F164580_H

#include "game/AEnemyBehaviour.h"

// A turf grunt as its behaviour and schedule need it.
class TUnk7F164580Owner : public AEnemyBehaviourOwner {
public:
    TUINT8 m_aUnk1A0[0x50];
    TINT m_iUnk1F0; // 0x1F0: it's still hidden or on guard
};

// The base of the turf grunts' behaviour (code in game/Unk7F162148.cpp).
class TUnk7F164580 : public AEnemyBehaviour {
public:
    TUnk7F164580(ABaseEntity *a_pEntity);
    virtual ~TUnk7F164580();
    virtual TINT SelectIdleSchedule();
    virtual TINT SelectAttackSchedule();
};

#endif
