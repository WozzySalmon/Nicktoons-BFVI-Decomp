#ifndef GAME_ARANDOM_H
#define GAME_ARANDOM_H

#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"

// The game's random numbers (0x9C bytes). Code in game/ARandom.cpp.
class ARandom : public TObject, public TSingleton<ARandom> {
    TDECLARE_CLASS();

public:
    ARandom();
    virtual ~ARandom();

    TRandom m_oRandom; // 0x8
};

#endif
