// The names of the collision masks, in the file between game/ACollisionHitSweep and
// game/ACollisionManager2. The functions that used them were left out by the linker.
#include <new>
#include "toshi/Defines.h"
#include "game/ACollisionMasks.h"

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT ACollisionMasks_Stripped();
static TFLOAT ACollisionMasks_Stripped()
{
    return 0.5f;
}

struct ACollisionMaskName {
    const TCHAR *m_szName;
    TINT m_iMask; // COLLISIONMASK
};

extern const ACollisionMaskName g_aCollisionMaskNames[] = {
    { "CollisionMask_Allies", CollisionMask_Allies },
    { "CollisionMask_Enemies", CollisionMask_Enemies },
    { "CollisionMask_Phased", CollisionMask_Phased },
    { "CollisionMask_Shield", CollisionMask_Shield },
    { "CollisionMask_Players", CollisionMask_Players }
};
