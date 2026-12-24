#ifndef GAME_APLAYERTRAIL_H
#define GAME_APLAYERTRAIL_H

#include "toshi/T2SList.h"
#include "toshi/TVector4.h"

class APlayer;

// Where a player has been for the last 10 seconds, to tell which way it goes
// (0x40 bytes). Code in game/APlayerTrail.cpp.
class APlayerTrail {
public:
    enum { NUM_SAMPLES = 20 };

    struct Sample : public T2SList<Sample>::Node {
        TVector4 m_vPosition; // 0x10
        TFLOAT m_fTime;       // 0x20
    };

    APlayerTrail();
    ~APlayerTrail();

    void Update(TFLOAT a_fDeltaTime);

    APlayer *m_pOwner; // 0x0
    TFLOAT m_fTimer;             // 0x4: until the next sample
    TVector4 m_vAverage;         // 0x10: the average step
    TVector4 m_vDirection;       // 0x20: the last one that was long enough
    T2SList<Sample> m_oSamples;  // 0x30: the newest first
};

#endif
