#ifndef GAME_TUNK80135548_H
#define GAME_TUNK80135548_H

#include "game/TUnk7F0BE9A4.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"

// The motors of the characters in the level (0x10 bytes): one of those that
// ask for it gets a turn each frame. Code in game/Unk7F0C91E0.cpp.
class TUnk80135548 : public TUnkSingletonBase<TUnk80135548> {
public:
    TUnk80135548() __asm__("fn_7F0C91E0");
    ~TUnk80135548();

    void Add(TUnk7F0BE9A4 *a_pMotor) __asm__("fn_7F0C924C");
    void Remove(TUnk7F0BE9A4 *a_pMotor) __asm__("fn_7F0C92B4");
    void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0C93B8");

    static TUnk80135548 *ms_pSingleton __asm__("lbl_80135548");

    T2DList<TUnk7F0BE9A4> m_oMotors;         // 0x4
    T2DList<TUnk7F0BE9A4>::Iterator m_itTurn; // 0xC: the last one that had its turn
};

#endif
