#ifndef GAME_AGNDMOTORMANAGER_H
#define GAME_AGNDMOTORMANAGER_H

#include "game/AGndMotorComponent.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2DList.h"

// The motors of the characters in the level (0x10 bytes): one of those that
// ask for it gets a turn each frame. Code in game/AGndMotorManager.cpp.
class AGndMotorManager : public TStaticSingleton<AGndMotorManager> {
public:
    AGndMotorManager();
    ~AGndMotorManager();

    void Add(AGndMotorComponent *a_pMotor);
    void Remove(AGndMotorComponent *a_pMotor);
    void Update(TFLOAT a_fDeltaTime);

    static AGndMotorManager *ms_pSingleton __asm__("lbl_80135548");

    T2DList<AGndMotorComponent> m_oMotors;         // 0x4
    T2DList<AGndMotorComponent>::Iterator m_itTurn; // 0xC: the last one that had its turn
};

#endif
