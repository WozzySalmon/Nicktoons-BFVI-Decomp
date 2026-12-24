#ifndef GAME_AGNDMOTORMANAGER_H
#define GAME_AGNDMOTORMANAGER_H

#include "game/AGndMotorComponent.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"

// The motors of the characters in the level (0x10 bytes): one of those that
// ask for it gets a turn each frame. Code in game/Unk7F0C91E0.cpp.
class AGndMotorManager : public TUnkSingletonBase<AGndMotorManager> {
public:
    AGndMotorManager() __asm__("fn_7F0C91E0");
    ~AGndMotorManager();

    void Add(AGndMotorComponent *a_pMotor);
    void Remove(AGndMotorComponent *a_pMotor);
    void Update(TFLOAT a_fDeltaTime);

    static AGndMotorManager *ms_pSingleton __asm__("lbl_80135548");

    T2DList<AGndMotorComponent> m_oMotors;         // 0x4
    T2DList<AGndMotorComponent>::Iterator m_itTurn; // 0xC: the last one that had its turn
};

#endif
