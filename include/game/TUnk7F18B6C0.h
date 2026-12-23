#ifndef GAME_TUNK7F18B6C0_H
#define GAME_TUNK7F18B6C0_H

#include "toshi/TInputGCDeviceController.h"

// Plays a list of rumble steps on a controller (0x18 bytes). Code in
// game/Unk7F18B6C0.cpp.
class TUnk7F18B6C0 {
public:
    enum {
        FLAG_ENABLED = 1,
        FLAG_PAUSED = 2,
    };

    TUnk7F18B6C0();
    ~TUnk7F18B6C0();

    // Sets the controller and enables the rumble.
    TBOOL Unk7F18B714(TInputGCDeviceController *a_pController);
    // Stops and forgets the controller.
    void Unk7F18B730();
    // Stops.
    void Unk7F18B768();
    // Enables or disables the rumble.
    void Unk7F18B7A8(TINT a_iEnable);
    // Plays the steps whose time has come.
    void Unk7F18B7F4(TFLOAT a_fDeltaTime);
    // Pauses or continues.
    void Unk7F18B8E4(TINT a_iPause);
    // Starts a list, unless one is playing.
    TBOOL Unk7F18B948(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps);

    TUINT32 m_uiFlags;                                // 0x0
    TInputGCDeviceController *m_pController;          // 0x4
    TInputGCDeviceController::MotorCommand *m_pSteps; // 0x8
    TINT m_iNumSteps;                                 // 0xC
    TINT m_iStep;                                     // 0x10
    TFLOAT m_fTime;                                   // 0x14
};

#endif
