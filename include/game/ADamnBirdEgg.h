#ifndef GAME_ADAMNBIRDEGG_H
#define GAME_ADAMNBIRDEGG_H

#include "toshi/TVector4.h"

class ADamnBird;
class AModelInstance;

// The egg that an ADamnBird comes out of (0x40 bytes). Code in
// game/ADamnBirdEgg.cpp.
class ADamnBirdEgg {
public:
    // m_eState
    enum {
        STATE_None = -1,
        STATE_Shake, // falls to its place
        STATE_Hatch,
        NUM_STATES
    };

    ADamnBirdEgg(ADamnBird *a_pBird);
    virtual ~ADamnBirdEgg();

    void Update(TFLOAT a_fDeltaTime);
    void SetState(TINT a_eState);
    // Where the bird comes out.
    void GetBirdPosition(TVector4 &a_rvOut);

    ADamnBird *m_pBird;       // 0x00
    AModelInstance *m_pModel; // 0x04
    TINT m_eState;            // 0x08
    TVector4 m_vVelocity;     // 0x10
    TVector4 m_vStart;        // 0x20
    TINT m_iBirdNode;         // 0x30
    TINT m_aiAnims[NUM_STATES]; // 0x34
};

#endif
