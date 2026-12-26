#ifndef TOSHI_TVIBRATOR_H
#define TOSHI_TVIBRATOR_H

#include "toshi/TInputGCDeviceController.h"

// Plays a list of rumble steps on a controller (0x18 bytes). Code in
// toshi/TVibrator.cpp.
class TVibrator {
public:
    enum {
        FLAG_ENABLED = 1,
        FLAG_PAUSED = 2,
    };

    TVibrator();
    ~TVibrator();

    // Sets the controller and enables the rumble.
    TBOOL Create(TInputGCDeviceController *a_pController);
    // Stops and forgets the controller.
    void Destroy();
    // Stops.
    void Reset();
    // Enables or disables the rumble.
    void Enable(TINT a_iEnable);
    // Plays the steps whose time has come.
    void Update(TFLOAT a_fDeltaTime);
    // Pauses or continues.
    void Pause(TINT a_iPause);
    // Starts a list, unless one is playing.
    TBOOL RunScript(TInputGCDeviceController::MotorCommand *a_pSteps, TINT a_iNumSteps);

    TUINT32 m_uiFlags;                                // 0x0
    TInputGCDeviceController *m_pController;          // 0x4
    TInputGCDeviceController::MotorCommand *m_pSteps; // 0x8
    TINT m_iNumSteps;                                 // 0xC
    TINT m_iStep;                                     // 0x10
    TFLOAT m_fTime;                                   // 0x14
};

#endif
