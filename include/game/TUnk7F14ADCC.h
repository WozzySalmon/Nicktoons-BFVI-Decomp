#ifndef GAME_TUNK7F14ADCC_H
#define GAME_TUNK7F14ADCC_H

#include "game/APathfindingComponent.h"
#include "toshi/TVector4.h"

class ABaseEntity;

// Checks a climb for AAIMoveProbe (0x40 bytes). OpenToshi has nothing like
// it. Code in game/Unk7F14ADCC.cpp (not written yet).
class TUnk7F14ADCC {
public:
    TUnk7F14ADCC() __asm__("fn_7F14ADCC");
    virtual ~TUnk7F14ADCC();

    // Can a_pOwner climb from a_rcStart to a_rcGoal? What blocks it goes to
    // a_pObstruction.
    TBOOL Unk7F14AEC4(ABaseEntity *a_pOwner, const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TFLOAT a_fUnk,
                      TUINT a_uiFlags, APathfindingComponent::Obstruction *a_pObstruction) __asm__("fn_7F14AEC4");

    void *m_pUnk00;                               // 0x00
    TVector4 m_vUnk10 __attribute__((aligned(16))); // 0x10
    TVector4 m_vUnk20;                            // 0x20
    TINT m_iUnk30;                                // 0x30
    TFLOAT m_fUnk34;                              // 0x34
    // 0x38: vtable
};

#endif
