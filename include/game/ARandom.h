#ifndef GAME_ARANDOM_H
#define GAME_ARANDOM_H

#include "toshi/TObject.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"

class ARandom : public TObject, public TSingleton<ARandom> {
public:
    TRandom m_oRandom;
};

#endif
