#ifndef GAME_TUNK80135134_H
#define GAME_TUNK80135134_H

#include "game/ACamera.h"
#include "toshi/TSingleton.h"

class TUnk80135134;

template <> class TSingleton<TUnk80135134> {
public:
    TSingleton();
    ~TSingleton();

    static TUnk80135134 *ms_pSingleton __asm__("lbl_80135134");
};

// The camera manager (0x18 bytes). Code in game/Unk7F029C54.cpp.
class TUnk80135134 : public TSingleton<TUnk80135134> {
public:
    enum CAMERA {
        CAMERA_Game,     // AGameCamera
        CAMERA_Scripted, // AScriptedCamera
        CAMERA_Free,     // AFreeCamera
        CAMERA_MovePC,   // AMovePCCamera
        NUM_CAMERAS
    };

    TUnk80135134();
    ~TUnk80135134();

    // Updates the camera in use.
    void Update(TFLOAT a_fDeltaTime);
    // The camera in use.
    ACamera *Unk7F029DBC();
    // Changes to camera a_iIndex.
    void Unk7F029DD0(TINT a_iIndex);
    void Unk7F029E38();

    TINT GetCameraIndex() const TSTRIPPED;

    // 0x0 is TSingleton (an empty base takes a word here).
    TINT m_iUnk04;                      // 0x4: the camera in use
    ACamera *m_apCameras[NUM_CAMERAS]; // 0x8
};

inline TSingleton<TUnk80135134>::TSingleton()
{
    ms_pSingleton = static_cast<TUnk80135134 *>(this);
}

inline TSingleton<TUnk80135134>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

inline TINT TUnk80135134::GetCameraIndex() const
{
    return m_iUnk04;
}

extern TUnk80135134 *lbl_80135134;

#endif
