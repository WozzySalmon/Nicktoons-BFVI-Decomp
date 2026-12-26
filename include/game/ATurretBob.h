#ifndef GAME_ATURRETBOB_H
#define GAME_ATURRETBOB_H

#include "game/AVisibleEntity.h"
#include "game/AInputManager2.h"

class ACharEntity;
class ABubbleStreams;

// The data of ATurretBob.
struct ATurretBobData {
    const TCHAR *m_szName; // 0x0: the type's name, like "ATurretBob"; not read
    TFLOAT m_fBubbleSpeed;       // 0x04: for its bubbles, like the ones at 0x8, 0x20 and 0x24
    TFLOAT m_fBubbleGravity;       // 0x08
    TFLOAT m_fMaxTurnSpeed; // 0x0C
    TFLOAT m_fMinTurnSpeed; // 0x10
    TFLOAT m_fMinAngle;    // 0x14: below it, it doesn't turn
    TFLOAT m_fAcceleration; // 0x18
    TFLOAT m_fDeceleration; // 0x1C
    TINT m_iBubbleDamage;         // 0x20
    TINT m_iBubbleRecoil;         // 0x24
};

// What packet 28 tells it.
struct ATurretBobStart {
    ABaseEntity *m_pTurret;              // 0x0: itself
    TFLOAT m_fPitch;                     // 0x4
    AInputDeviceHandle m_oController; // 0x8
};

// SpongeBob as a turret that squirts bubbles (0x140 bytes). Code in
// game/ATurretBob.cpp.
class ATurretBob : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Start,
        STATE_Idle,
        STATE_Squirt,
        STATE_End,
        STATE_Hidden,
        STATE_Thrown // until the player is on the ground
    };

    ATurretBob();
    virtual ~ATurretBob();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Create();
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void OnLeaveState(TINT a_iState);
    virtual void OnEnterState(TINT a_iState);
    virtual const TCHAR *GetModelName();

    // Its controller's buttons.
    TBOOL IsLeavePressed();
    TBOOL IsSquirtPressed();
    // Adds where the stick points, seen from the camera, to a_rvDirection.
    TBOOL ReadStick(TVector4 &a_rvDirection);

    ATurretBobData *GetData() const TSTRIPPED;

    ACharEntity *m_pPlayer;              // 0x120
    ABubbleStreams *m_pBubbles;            // 0x124
    TINT m_iNozzleNode;                  // 0x128
    AInputDeviceHandle m_oController; // 0x12C
    TFLOAT m_fPitch;                     // 0x134
    TFLOAT m_fTurnSpeed;                 // 0x138
    TBOOL m_bIgnoreLeave;                // 0x13C: until the button is let go
};

inline ATurretBobData *ATurretBob::GetData() const { return (ATurretBobData *)GetTypeData(); }

#endif
