#ifndef GAME_AFAIRY_H
#define GAME_AFAIRY_H

#include "game/AVisibleEntity.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

class APlayerEntity;

// A fairy that flies around Timmy: Cosmo or Wanda (0x160 bytes). Code in
// game/Unk7F0FCB9C.cpp.
class AFairy : public AVisibleEntity {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Orbit,
        STATE_Follow, // back to its orbit
        STATE_Teleport,
        STATE_Tumble, // the player was hit
        STATE_StopTumbling,
        STATE_Stop,
        STATE_OrbitInFront,
        STATE_Hidden,
        STATE_Attack
    };

    // The data of Timmy's type (ABaseEntity::GetTypeData); his fairies use it
    // too.
    struct Data {
        TUINT8 m_aUnk00[0x4];
        const TCHAR *m_szModel;     // 0x04
        const TCHAR *m_szIcon;      // 0x08
        TFLOAT m_fVisualRange;      // 0x0C
        TFLOAT m_fAttackEndTime;    // 0x10: how long he keeps the mallet after an attack
        TFLOAT m_fTargetRange;      // 0x14
        TFLOAT m_fTargetMinDot;     // 0x18
        TFLOAT m_fTargetAngle;      // 0x1C
        TFLOAT m_fUnk20;            // 0x20: his special range, and how far ahead Wanda aims without a target
        TFLOAT m_fSpecialMinDot;    // 0x24
        TFLOAT m_fSpecialAngle;     // 0x28
        TFLOAT m_fLungeSpeed;       // 0x2C: of the first two attacks
        TFLOAT m_fLungeDrag;        // 0x30
        TINT m_iDamage;             // 0x34
        TINT m_iRecoil;             // 0x38
        TFLOAT m_fAttackAngle;      // 0x3C
        TFLOAT m_fAttackMinDot;     // 0x40
        TFLOAT m_fAttackHeight;     // 0x44
        TFLOAT m_fAttackRadius;     // 0x48
        TFLOAT m_fLunge3Speed;      // 0x4C: and of the third one
        TFLOAT m_fLunge3Drag;       // 0x50
        TINT m_iDamage3;            // 0x54
        TINT m_iRecoil3;            // 0x58
        TFLOAT m_fAttack3Angle;     // 0x5C
        TFLOAT m_fAttack3MinDot;    // 0x60
        TFLOAT m_fAttack3Height;    // 0x64
        TFLOAT m_fAttack3Radius;    // 0x68
        TFLOAT m_fStarSpeed;        // 0x6C
        TFLOAT m_fStarDeceleration; // 0x70
        TFLOAT m_fStarGravity;      // 0x74
        TFLOAT m_fStarLifetime;     // 0x78
        TINT m_iStarDamage;         // 0x7C
        TFLOAT m_fSpecialCost;      // 0x80
        TINT m_iStarRecoil;         // 0x84
        TFLOAT m_fHeight;           // 0x88
        TFLOAT m_fOrbitSpeed;       // 0x8C
        TFLOAT m_fOrbitRadius;      // 0x90
        TFLOAT m_fBobFrequency;     // 0x94
        TFLOAT m_fBobHeight;        // 0x98
        TFLOAT m_fMaxSpeed;         // 0x9C
        TFLOAT m_fAcceleration;     // 0xA0
        TFLOAT m_fDeceleration;     // 0xA4
        TUINT8 m_aUnkA8[0x4];
        TFLOAT m_fSlowDistance;     // 0xAC
        TFLOAT m_fTurnSpeed;        // 0xB0
        TFLOAT m_fTumbleSpeed;      // 0xB4
        TFLOAT m_fTumbleDeceleration; // 0xB8
        TFLOAT m_fTumbleDistance;   // 0xBC: how near a fairy is to tumble when he is hit
        TFLOAT m_fSpinSpeed;        // 0xC0
        TBOOL m_bUnkC4;             // 0xC4
        TBOOL m_bUnkC8;             // 0xC8
    };

    AFairy(TFLOAT a_fAngle) __asm__("fn_7F0FCBC0");
    virtual ~AFairy();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0FD10C");
    virtual void Create() __asm__("Unk7F0FCCC8__6AFairy");
    virtual void OnLeaveState(TINT a_iState) __asm__("fn_7F0FD08C");
    virtual void OnEnterState(TINT a_iState) __asm__("fn_7F0FCDB8");
    virtual TBOOL CanAttack() = 0;

    TBOOL IsTumbling() const TSTRIPPED;
    Data *GetFairyData() __asm__("Unk7F0FCDA8__6AFairy");
    void Decelerate(TFLOAT a_fDeceleration, TFLOAT a_fDeltaTime) __asm__("fn_7F0FD4AC");
    TVector4 GetOrbitPosition(TFLOAT a_fAngle) __asm__("fn_7F0FD5DC");
    // Towards its place in the orbit; TTRUE when it is there.
    TBOOL UpdateVelocity(TFLOAT a_fDeltaTime) __asm__("fn_7F0FD720");
    void Turn(TFLOAT a_fDeltaTime) __asm__("fn_7F0FDC00");
    void Move(TFLOAT a_fDeltaTime) __asm__("fn_7F0FDEF4");

    APlayerEntity *m_pPlayer; // 0x120
    TFLOAT m_fAngle;          // 0x124: in the orbit
    TVector4 m_vVelocity;     // 0x130
    TVector4 m_vTumbleAxis;   // 0x140
    TQuaternion m_qRotation;  // 0x150: while it tumbles
};

inline TBOOL AFairy::IsTumbling() const
{
    TBOOL bTumbling = TFALSE;
    if (GetState() == STATE_Tumble || GetState() == STATE_StopTumbling)
        bTumbling = TTRUE;
    return bTumbling;
}

#endif
