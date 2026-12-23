#ifndef GAME_ASCRIPTEDCAMERA_H
#define GAME_ASCRIPTEDCAMERA_H

#include "game/ACamera.h"

class AModelInstance;
class TAnimation;

class AScriptedCamera : public ACamera {
    TDECLARE_CLASS();

public:
    AScriptedCamera();
    virtual ~AScriptedCamera();

    TBOOL InitialiseActor(const TCHAR *a_szFileName);
    void DeinitialiseActor();
    virtual void Update(TFLOAT a_fDeltaTime);
    TBOOL PlayAnimation(const TCHAR *a_szName);
    TBOOL IsAnimating();
    void StopAnimation();
    // Removed by the linker; only their 0.0f are left.
    TFLOAT UnkStripped1() TSTRIPPED;
    TFLOAT UnkStripped2() TSTRIPPED;
    TFLOAT UnkStripped3() TSTRIPPED;

    AModelInstance *m_pModelInstance; // 0x300
    TBOOL m_bUnk304;                  // 0x304
    TINT m_iBone;                     // 0x308
    TINT m_iSequence;                 // 0x30C
    TFLOAT m_fUnk310;                 // 0x310
    TAnimation *m_pAnimation;         // 0x314
    TUINT8 m_aUnk318[8];              // 0x318
};

#endif
