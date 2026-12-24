#ifndef GAME_AFREECAMERA_H
#define GAME_AFREECAMERA_H

#include "game/ACamera.h"
#include "game/AInputManager2.h"

// The debug free camera (0x310 bytes): a controller's sticks move and turn it.
// Code in game/Unk7F029C54.cpp.
class AFreeCamera : public ACamera {
    TDECLARE_CLASS();

public:
    AFreeCamera();
    virtual ~AFreeCamera();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Unk7F029BF0(TBOOL a_bDisabled) { m_bDisabled = a_bDisabled; }
    virtual TBOOL Unk7F029BF4() { return m_bDisabled; }
    // The controller it listens to.
    virtual AInputDeviceHandle GetController() { return m_oController; }

    void MoveBackward(TFLOAT a_fDeltaTime);
    void MoveForward(TFLOAT a_fDeltaTime);
    void MoveLeft(TFLOAT a_fDeltaTime);
    void MoveRight(TFLOAT a_fDeltaTime);
    void Turn(TFLOAT a_fAngle);
    void Tilt(TFLOAT a_fAngle);
    void SetSpeed(TFLOAT a_fSpeed);

    TBOOL m_bDisabled;              // 0x300
    TFLOAT m_fSpeed;                // 0x304
    AInputDeviceHandle m_oController; // 0x308
};

#endif
