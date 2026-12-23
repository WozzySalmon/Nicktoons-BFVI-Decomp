#ifndef GAME_APATHFINDINGCOMPONENT_H
#define GAME_APATHFINDINGCOMPONENT_H

#include "game/AAIMoveProbe.h"
#include "game/TUnk7F0C4B38.h"
#include "toshi/TVector4.h"

class AAINavigator;
class AAIPathFinder;
class AAISteer;

// The path finding of an AI character (OpenToshi's), 0x50 bytes: ticks its
// move probe, steering, path finder and navigator. ABaseEntity's
// Unk7F0C2928 returns it. Code in game/Unk7F1462A8.cpp (not written yet).
class APathfindingComponent : public TUnk7F0C4B38 {
public:
    // m_uiFlags: how the character can move
    enum {
        FLAG_Walk = 1,
        FLAG_Jump = 2,
        FLAG_DoubleJump = 4
    };

    APathfindingComponent(void *a_pEntity, TUnk7F0C4B38 *a_pMotor) __asm__("fn_7F14AAB4");
    virtual ~APathfindingComponent();

    TBOOL IsFlagged(TUINT8 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }
    void SetFlag(TUINT8 a_uiFlag) { m_uiFlags |= a_uiFlag; }

    TUnk7F0C4B38 *m_pMotor;       // 0xC
    AAIMoveProbe *m_pMoveProbe;   // 0x10
    AAISteer *m_pSteer;           // 0x14
    AAIPathFinder *m_pPathFinder; // 0x18
    AAINavigator *m_pNavigator;   // 0x1C
    TINT m_iCollisionFlags;       // 0x20
    TUINT8 m_uiFlags;             // 0x24
    TFLOAT m_fUnk28;              // 0x28
    TINT m_iUnk2C;                // 0x2C
    void *m_pObstruction;         // 0x30
    TVector4 m_vObstructionNormal; // 0x34
    TINT m_iUnk44[3];
};

#endif
