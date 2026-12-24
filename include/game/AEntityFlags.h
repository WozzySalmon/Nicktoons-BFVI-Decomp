#ifndef GAME_AENTITYFLAGS_H
#define GAME_AENTITYFLAGS_H

#include "toshi/Defines.h"

class ABaseEntity;

// An entity's entry in the entity system's table of flags.
struct AEntityFlags {
    TUINT32 m_uFlags;
    ABaseEntity *m_pOwner;
    TINT m_iUnk08;
};

inline AEntityFlags &TUnk7F0CFlagsAt(AEntityFlags *a_pFlags, TINT a_iIndex)
{
    return *(AEntityFlags *)(a_iIndex * sizeof(AEntityFlags) + (TUINT)a_pFlags);
}

#endif
