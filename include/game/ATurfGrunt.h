#ifndef GAME_ATURFGRUNT_H
#define GAME_ATURFGRUNT_H

#include "game/AEnemy.h"

// The base of the grunts that come out of the turf (0x200 bytes, abstract):
// hidden until something wakes it up. Code in game/ATurfGrunt.cpp.
class ATurfGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Hidden = 19,
        STATE_Appear = 20
    };

    ATurfGrunt();
    virtual ~ATurfGrunt();

    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    // a_bUnk: it stays hidden.
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bHidden);
    virtual TBOOL IsInvulnerable();
    virtual void InitAppearState();
    virtual TBOOL UpdateAppearState(TFLOAT a_fDeltaTime);
    virtual void InitHiddenState();
    virtual TBOOL UpdateHiddenState(TFLOAT a_fDeltaTime);

    TBOOL m_bHidden;       // 0x1F0: it's still hidden
    TUINT8 m_aUnk1F4[0xC];
};

#endif
