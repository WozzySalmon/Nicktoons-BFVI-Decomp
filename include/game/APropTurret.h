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

    APropTurret() __asm__("fn_7F12A714");
    virtual ~APropTurret();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F12AC48");
    virtual void PostCreate() __asm__("fn_7F12AB28");
    virtual void ProcessParams(AEntityParams *a_pParams) __asm__("Unk7F12A8CC__11APropTurretP13AEntityParams");
    virtual void SetVisible(TBOOL a_bVisible) __asm__("fn_7F12BF5C");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F12B3F8");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F12B760");
    virtual TVector4 GetReactionForce(void *a_pUnk, ABaseEntity *a_pEntity) __asm__("fn_7F12C0F4");
    virtual TINT Unk7F0C29AC() { return TTRUE; }

    // Puts it back as at the start.
    void Reset() __asm__("fn_7F12C008");

private:
    void UpdateState(TFLOAT a_fDeltaTime) __asm__("fn_7F12AD44");
    // Whether it sees a player.
    TBOOL FindTarget() __asm__("fn_7F12B050");
    void SetState(TINT a_iState) __asm__("fn_7F12B270");
    void Shoot(const TVector4 &a_rcPosition) __asm__("fn_7F12B464");
    void UpdateAnimation(TFLOAT a_fDeltaTime) __asm__("fn_7F12B790");
    void Hide() __asm__("fn_7F12B9A8");
    void Turn(TFLOAT a_fDeltaTime) __asm__("fn_7F12BA5C");
    void PlayTurnAnimation(TFLOAT a_fAngle, const ACharEntity::TurnSettings &a_rcSettings) __asm__("fn_7F12BD1C");
    void UpdateDirection() __asm__("fn_7F12BE48");
    // Of its state.
    TFLOAT GetAnimationLength() __asm__("fn_7F12BF00");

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
