#ifndef GAME_AENTITYFLAGS_H
#define GAME_AENTITYFLAGS_H

#include "toshi/Defines.h"

class ABaseEntity;

// An entity's entry in the entity system's table of flags.
struct AEntityFlags {
    enum Flags {
        FLAG_Created = 0x1,
        FLAG_Hashed = 0x2,        // in the entity hash, so that searches find it
        FLAG_Visible = 0x4,
        FLAG_AI = 0x8,            // an enemy or a character that the game plays
        FLAG_Player = 0x10,
        FLAG_Enemy = 0x20,
        FLAG_Boss = 0x40,         // the Great Carapace
        FLAG_EnemyWrapper = 0x80,
        FLAG_AlwaysUpdate = 0x100, // also far away, at a low level of detail
        // The level of detail, from how far away it is. At the low one it isn't updated.
        LOD_Low = 0x200,
        LOD_Medium = 0x400,
        LOD_High = 0x800,
        LOD_Mask = 0xE00,
        FLAG_LODDone = 0x1000,    // this frame's level of detail is known
        FLAG_NotInOctree = 0x2000,
        FLAG_Asleep = 0x4000,     // its Tick isn't called
        FLAG_Moved = 0x8000,
        FLAG_FX = 0x10000,
        FLAG_Pickup = 0x20000,
        FLAG_HasModel = 0x40000,
        FLAG_Platform = 0x80000,
        FLAG_BounceMat = 0x100000,
        FLAG_Water = 0x200000
    };

    TUINT32 m_uFlags;
    ABaseEntity *m_pOwner;
    TINT m_iUsed;
};

inline AEntityFlags &GetEntityFlags(AEntityFlags *a_pFlags, TINT a_iIndex)
{
    return *(AEntityFlags *)(a_iIndex * sizeof(AEntityFlags) + (TUINT)a_pFlags);
}

#endif
