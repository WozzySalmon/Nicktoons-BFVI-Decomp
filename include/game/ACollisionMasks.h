#ifndef GAME_ACOLLISIONMASKS_H
#define GAME_ACOLLISIONMASKS_H

// Who runs into what: an entity's m_iCollisionMask says what it is, and a collision
// object's m_iGroups for which of them it is solid. The first five names are the
// game's own (game/ACollisionMasks.cpp), the others ours.
enum COLLISIONMASK {
    CollisionMask_Allies = 0x1, // characters that the game plays
    CollisionMask_Enemies = 0x2,
    CollisionMask_Phased = 0x10, // dying enemies, wild boars
    CollisionMask_Shield = 0x20,
    CollisionMask_Players = 0x100,

    CollisionMask_Fallen = 0x40, // dead enemies' objects and dropped shells
    CollisionMask_Unused = 0x80,
    CollisionMask_Props = 0x200, // and bosses
    // What most things are solid for.
    CollisionMask_Solid = ~(CollisionMask_Phased | CollisionMask_Shield | CollisionMask_Unused)
};

#endif
