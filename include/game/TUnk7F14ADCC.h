#ifndef GAME_TUNK7F14ADCC_H
#define GAME_TUNK7F14ADCC_H

#include "game/ABaseEntity.h"
#include "game/APathfindingComponent.h"
#include "toshi/TVector4.h"

// What Unk7F14B3F0 reads of a character that can climb.
class TUnk7F14B3F0Owner : public ABaseEntity {
public:
    TUINT8 m_aUnk90[0x140];                          // 0x90
    TVector4 m_vUnk1D0 __attribute__((aligned(16))); // 0x1D0: away from the wall
    TINT m_iUnk1E0;                                  // 0x1E0: set while climbing is possible
};

// A climb on an APropClimbable (0x40 bytes): checked by AAIMoveProbe and
// followed by TUnk7F0BE9A4 (at 0x380). OpenToshi has nothing like it. Code in
// game/Unk7F14ADCC.cpp.
class TUnk7F14ADCC {
public:
    TUnk7F14ADCC();
    virtual ~TUnk7F14ADCC();

    // Keeps a_rcGoal as the requested goal; TFALSE if it's a new one.
    TBOOL Unk7F14AE58(const TVector4 &a_rcGoal);
    // Can a_pOwner climb from a_rcStart to a_rcGoal? What blocks it goes to
    // a_pObstruction.
    TBOOL Unk7F14AEC4(ABaseEntity *a_pOwner, const TVector4 &a_rcStart, const TVector4 &a_rcGoal, TFLOAT a_fUnk,
                      TUINT a_uiFlags, APathfindingComponent::Obstruction *a_pObstruction);
    // The velocity to the goal; TTRUE when the owner is there.
    TBOOL Unk7F14B188(TVector4 &a_rvVelocity);
    // Where a_rcVelocity takes the owner; TFALSE if it doesn't move.
    TBOOL Unk7F14B2A0(const TVector4 &a_rcVelocity, TFLOAT a_fDeltaTime, TVector4 &a_rvPosition);
    void Unk7F14B3AC();
    // Moves a_rvGoal onto the climbable wall in front of it; TFALSE if
    // there's none within a_fDistance.
    static TBOOL Unk7F14B3F0(ABaseEntity *a_pOwner, TVector4 &a_rvGoal, TFLOAT a_fDistance);

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    ABaseEntity *m_pOwner;                         // 0x00
    TVector4 m_vGoal __attribute__((aligned(16))); // 0x10: on the wall
    TVector4 m_vRequestedGoal;                     // 0x20
    TINT m_iUnk30;                                 // 0x30
    TFLOAT m_fUnk34;                               // 0x34
    // 0x38: vtable
};

// Is the object an APropClimbable?
TBOOL Unk7F14B670(TObject *a_pObject);

#endif
