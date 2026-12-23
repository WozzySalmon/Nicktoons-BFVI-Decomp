#ifndef GAME_TUNK7F0CFLAGS_H
#define GAME_TUNK7F0CFLAGS_H

#include "toshi/Defines.h"

class ABaseEntity;

// An entity's entry in the entity system's table of flags.
struct TUnk7F0CFlags {
    TUINT32 m_uFlags;
    ABaseEntity *m_pOwner;
    TINT m_iUnk08;
};

#endif
