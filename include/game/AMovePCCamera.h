#ifndef GAME_AMOVEPCCAMERA_H
#define GAME_AMOVEPCCAMERA_H

#include "game/AFreeCamera.h"

class ACharEntity;

// A free camera that moves a character to where it points (0x320 bytes). Code
// in game/AMovePCCamera.cpp.
class AMovePCCamera : public AFreeCamera {
    TDECLARE_CLASS();

public:
    AMovePCCamera();
    virtual ~AMovePCCamera();
    virtual void Update(TFLOAT a_fDeltaTime);

    // Drops the character there, and lets it go.
    void Release();
    // The place on the ground that it points to.
    TBOOL GetTarget(TVector4 &a_rvPosition);
    void UpdateSpeed();

    ACharEntity *m_pCharacter; // 0x310
    TBOOL m_bWasVisible;       // 0x314
    TUINT32 m_bMotorEnabled;   // 0x318
};

#endif
