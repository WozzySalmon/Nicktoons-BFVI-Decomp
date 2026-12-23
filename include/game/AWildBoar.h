#ifndef GAME_AWILDBOAR_H
#define GAME_AWILDBOAR_H

#include "game/AEnemy.h"

struct AWildBoarData;

// The boar of the hunting game (0x210 bytes): runs along a path or away from
// the players and drops things. Code in game/Unk7F141604.cpp.
class AWildBoar : public AEnemy {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Appear = 18
    };

    AWildBoar();
    virtual ~AWildBoar();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C211C();
    virtual void Unk7F0C27F8();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void Unk7F0C29C0(TINT a_iState);
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TFLOAT GetFleeRange();
    virtual TINT GetMaxLife();
    virtual TBOOL IsDead();
    virtual void ApplyRecoil(TINT a_iRecoil, const TVector4 &a_rcDirection);
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TFLOAT GetRecoilFactor();
    virtual TBOOL UpdateIdleState(TFLOAT a_fDeltaTime);
    virtual void InitMoveState();
    virtual TBOOL UpdateMoveState(TFLOAT a_fDeltaTime);
    virtual TINT GetSquad();
    virtual void SetActive(TBOOL a_bActive, TBOOL a_bUnk);
    virtual TINT GetMaxTasks();
    virtual void InitTask28State();
    virtual TBOOL UpdateTask28State(TFLOAT a_fDeltaTime);
    virtual TFLOAT GetWidthScale();

    // The closest player in its visual range, or TNULL.
    ABaseEntity *GetClosestPlayer();
    void DropPickup(TINT a_iType);
    // All it still has, and one of type 1.
    void DropAllPickups();
    AWildBoarData *GetData() const TSTRIPPED;

    TFLOAT m_fTimer;         // 0x1F0: until the next drop; later until it's at its fastest
    TFLOAT m_fSpeedUp;       // 0x1F4: 0 the walking speed to 1 the running speed
    TFLOAT m_fHiddenTime;    // 0x1F8: how long nobody has seen it
    TFLOAT m_fHitTimer;      // 0x1FC: until it can be hit again
    TINT m_iNumDropped;      // 0x200
    TBOOL m_bDroppedAll;     // 0x204
    TFLOAT m_fLastDistance;  // 0x208: to the last point of its path, -1.0f before
};

inline AWildBoarData *AWildBoar::GetData() const { return (AWildBoarData *)GetTypeData(); }

#endif
