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

    // The fairies' settings, in the data of the player's type.
    struct Data {
        TUINT8 m_aUnk00[0x20];
        TFLOAT m_fUnk20;            // 0x20: how far ahead Wanda aims without a target
        TUINT8 m_aUnk24[0x48];
        TFLOAT m_fStarSpeed;        // 0x6C
        TFLOAT m_fStarDeceleration; // 0x70
        TFLOAT m_fStarGravity;      // 0x74
        TFLOAT m_fStarLifetime;     // 0x78
        TINT m_iStarDamage;         // 0x7C
        TUINT8 m_aUnk80[0x4];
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
        TUINT8 m_aUnkBC[0x4];
        TFLOAT m_fSpinSpeed;        // 0xC0
    };

    AFairy(TFLOAT a_fAngle) __asm__("fn_7F0FCBC0");
    virtual ~AFairy();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F0FD10C");
    virtual void Create() __asm__("Unk7F0FCCC8__6AFairy");
    virtual void OnLeaveState(TINT a_iState) __asm__("fn_7F0FD08C");
    virtual void OnEnterState(TINT a_iState) __asm__("fn_7F0FCDB8");
    virtual TBOOL CanAttack() = 0;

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

#endif
