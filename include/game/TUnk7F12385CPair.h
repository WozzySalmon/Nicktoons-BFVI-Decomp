#ifndef GAME_TUNK7F12385CPAIR_H
#define GAME_TUNK7F12385CPAIR_H

#include "toshi/Defines.h"

class TUnk7F12385CPair {
public:
    void *m_pUnk0;
    void *m_pUnk4;

    TBOOL IsValid() const
    {
        TBOOL bValid = TTRUE;
        if (m_pUnk0 == TNULL)
            bValid = TFALSE;
        return bValid;
    }
};

#endif
