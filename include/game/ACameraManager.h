#ifndef GAME_ACAMERAMANAGER_H
#define GAME_ACAMERAMANAGER_H

#include "game/ACamera.h"
#include "toshi/TSingleton.h"

class ACameraManager;

template <> class TSingleton<ACameraManager> {
public:
    TSingleton();
    ~TSingleton();

    static ACameraManager *ms_pSingleton __asm__("lbl_80135134");
};

// The camera manager (0x18 bytes). Code in game/AFreeCamera.cpp.
class ACameraManager : public TSingleton<ACameraManager> {
public:
    enum CAMERA {
        CAMERA_Game,     // AGameCamera
        CAMERA_Scripted, // AScriptedCamera
        CAMERA_Free,     // AFreeCamera
        CAMERA_MovePC,   // AMovePCCamera
        NUM_CAMERAS
    };

    ACameraManager();
    ~ACameraManager();

    // Updates the camera in use.
    void Update(TFLOAT a_fDeltaTime);
    // The camera in use.
    ACamera *GetCurrentCamera();
    // Changes to camera a_iIndex.
    void SetCurrentCamera(TINT a_iIndex);
    void Unload();

    // 0x0 is TSingleton (an empty base takes a word here).
    TINT m_iCurrentCamera;                      // 0x4: the camera in use
    ACamera *m_apCameras[NUM_CAMERAS]; // 0x8
};

inline TSingleton<ACameraManager>::TSingleton()
{
    ms_pSingleton = static_cast<ACameraManager *>(this);
}

inline TSingleton<ACameraManager>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

extern ACameraManager *lbl_80135134;

#endif
