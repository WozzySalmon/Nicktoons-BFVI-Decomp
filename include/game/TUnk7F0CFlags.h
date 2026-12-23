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

inline TUnk7F0CFlags &TUnk7F0CFlagsAt(TUnk7F0CFlags *a_pFlags, TINT a_iIndex)
{
    return *(TUnk7F0CFlags *)(a_iIndex * sizeof(TUnk7F0CFlags) + (TUINT)a_pFlags);
}

#endif
