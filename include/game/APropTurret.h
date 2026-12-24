#ifndef GAME_APROPTURRET_H
#define GAME_APROPTURRET_H

#include "game/ACharEntity.h"
#include "game/AProp.h"
#include "game/TUnk7F090298.h"

class APlayerEntity;
class APropTurretBase;

// A turret that shoots at the players (0x230 bytes). Code in
// game/Unk7F12A6A4.cpp.
class APropTurret : public AProp {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Idle,
        STATE_Fidget,
        STATE_StartAttack,
        STATE_EndAttack,
        STATE_StartBurst,
        STATE_EndBurst, // shoots the rest of the burst
        STATE_Destroyed,
        STATE_Hidden,
        NUM_STATES
    };

    enum MISSILE {
        MISSILE_Fish,
        MISSILE_Ooze,
        MISSILE_Crystal,
        NUM_MISSILES
    };

    APropTurret();
    virtual ~APropTurret();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pParams) __asm__("Unk7F12A8CC__11APropTurretP13AEntityParams");
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TVector4 GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity);
    virtual TINT Unk7F0C29AC() { return TTRUE; }

    // Puts it back as at the start.
    void Reset();

private:
    void UpdateState(TFLOAT a_fDeltaTime);
    // Whether it sees a player.
    TBOOL FindTarget();
    void SetState(TINT a_iState);
    void Shoot(const TVector4 &a_rcPosition);
    void UpdateAnimation(TFLOAT a_fDeltaTime);
    void Hide();
    void Turn(TFLOAT a_fDeltaTime);
    void PlayTurnAnimation(TFLOAT a_fAngle, const ACharEntity::TurnSettings &a_rcSettings);
    void UpdateDirection();
    // Of its state.
    TFLOAT GetAnimationLength();

public:
    TINT m_iState;              // 0x140
    TINT m_aiAnims[NUM_STATES]; // 0x144
    TINT m_iTurnLeftAnim;       // 0x164
    TINT m_iTurnRightAnim;      // 0x168
    TFLOAT m_fVisualRange;      // 0x16C
    APropTurretBase *m_pBase;   // 0x170
    TINT m_iMissileType;        // 0x174
    TINT m_iMissileNode;        // 0x178
    TFLOAT m_fMissileVelocity;  // 0x17C
    TFLOAT m_fMissileMass;      // 0x180
    TUINT8 m_aUnk184[0x8];
    TFLOAT m_fMissileLag;       // 0x18C
    TVector4 m_vDirection;      // 0x190: to its target
    TFLOAT m_fTurnSpeed;        // 0x1A0
    APlayerEntity *m_pTarget;   // 0x1A4
    TVector4 m_vTarget;         // 0x1B0: where the target was seen
    TFLOAT m_fReloadTime;       // 0x1C0
    TFLOAT m_fNoAttackTime;     // 0x1C4: until it can attack again
    TINT m_iDamage;             // 0x1C8
    TINT m_iRecoil;             // 0x1CC
    TINT m_iBurstShots;         // 0x1D0
    TINT m_iBurstCount;         // 0x1D4
    TFLOAT m_fBurstTiming;      // 0x1D8
    TFLOAT m_fBurstTime;        // 0x1DC: since the last shot
    TFLOAT m_fIdleTime;         // 0x1E0
    TBOOL m_bUnk1E4;            // 0x1E4: always TFALSE
    TBOOL m_bUnk1E8;            // 0x1E8: always TFALSE; it wouldn't do anything
    TFLOAT m_fDeathFlyDelay;    // 0x1EC: -1 for never
    TFLOAT m_fDeathYVelocity;   // 0x1F0
    TUnk7F090298 m_oShadow;     // 0x200
};

#endif
