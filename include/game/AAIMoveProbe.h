#ifndef GAME_AAIMOVEPROBE_H
#define GAME_AAIMOVEPROBE_H

#include "game/TUnk7F0C4B38.h"
#include "toshi/TVector4.h"

// Tests whether an AI character can make a move (OpenToshi's), 0x14 bytes.
// Code in game/Unk7F14D294.cpp (not written yet).
class AAIMoveProbe : public TUnk7F0C4B38 {
public:
    // 0-4 block the move.
    enum PROBERESULT {
        PROBERESULT_PushableObject = 1,
        PROBERESULT_Object = 2,
        PROBERESULT_Wall = 3,
        PROBERESULT_NoGround = 4,
        PROBERESULT_Clear = 5
    };

    AAIMoveProbe(void *a_pEntity) __asm__("fn_7F14D30C");
    virtual ~AAIMoveProbe();

    TINT CheckGroundMove(const TVector4 &a_rcStart, TVector4 &a_rvGoal, TUINT a_uiFlags) __asm__("fn_7F14D394");
    TINT CheckJumpMove(const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TUINT a_uiFlags) __asm__("fn_7F14E0DC");
    TINT CheckFlyMove(const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TUINT a_uiFlags) __asm__("fn_7F14E218");
    TINT CheckClimbMove(const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TUINT a_uiFlags) __asm__("fn_7F14DFE8");

    void *m_pUnk0C; // 0xC: a second vtable
    TINT m_iUnk10;  // 0x10
};

#endif
