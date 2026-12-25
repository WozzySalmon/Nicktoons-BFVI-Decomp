#ifndef GAME_ASANDGRUNT_H
#define GAME_ASANDGRUNT_H

#include "game/AEnemy.h"

// The base of the grunts that come out of the sand (0x220 bytes, abstract):
// hidden until something wakes it up, and it can teleport. Code in
// game/ASandGrunt.cpp.
class ASandGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Hidden = 19,
        STATE_Appear = 20,       // out of the sand
        STATE_TeleportIn = 21,   // at its new place
        STATE_TeleportOut = 22
    };

    ASandGrunt();
    virtual ~ASandGrunt();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual void StartStatesForTask(TINT a_eTask);
    virtual TBOOL UpdateCurrentStateTask(TFLOAT a_fDeltaTime);
    // a_bUnk: it stays hidden.
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bHidden);
    virtual TBOOL IsInvulnerable();
    virtual void InitTask28State();
    virtual TBOOL UpdateTask28State(TFLOAT a_fDeltaTime);
    virtual void InitTeleportState();
    virtual TBOOL UpdateTeleportState(TFLOAT a_fDeltaTime);
    virtual void InitHiddenState();
    virtual TBOOL UpdateHiddenState(TFLOAT a_fDeltaTime);

    TBOOL CanTeleport();
    // Whether it can teleport there; keeps the place in m_vTeleport.
    TBOOL SetTeleport(const TVector4 &a_rcPosition);
    // How long the animation of a state is.
    TFLOAT GetStateTime(TINT a_iState) TSTRIPPED;

    TFLOAT m_fUnused1F0;
    TBOOL m_bHidden;        // 0x1F4: it's still hidden
    TVector4 m_vTeleport;   // 0x200: VEC_ZERO for none
    TINT m_iUnused210;
    TFLOAT m_fTeleportTime; // 0x214: until it can do it again
};

inline TFLOAT ASandGrunt::GetStateTime(TINT a_iState)
{
    if (GetStateComponent()->GetStateLength(a_iState) > 0.0f)
        return GetStateComponent()->GetStateLength(a_iState);
    return GetPoseController()->GetPoseLength(a_iState);
}

#endif
