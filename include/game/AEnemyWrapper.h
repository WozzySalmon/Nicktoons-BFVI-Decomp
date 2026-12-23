#ifndef GAME_AENEMYWRAPPER_H
#define GAME_AENEMYWRAPPER_H

#include "game/ABaseEntity.h"

class AEnemy;
struct TUnk80135554Path;

// A place in the level where an enemy comes from (0xB0 bytes; OpenToshi's
// name). Code in game/Unk7F0E7890.cpp.
class AEnemyWrapper : public ABaseEntity {
    TDECLARE_CLASS();

public:
    AEnemyWrapper() __asm__("fn_7F0E7900");
    virtual ~AEnemyWrapper();

    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F0E79B4");

    // Puts the enemy into the level, with what it drops. With a_pPath it
    // comes from the path's start.
    AEnemy *SpawnEnemy(TINT a_iPickupType, TINT a_iPickupCount, TUnk80135554Path *a_pPath) __asm__("fn_7F0E7A64");

    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iEnemyType;         // 0x90
    TBOOL m_bStartHidden;      // 0x94
    TINT m_iLink;              // 0x98: the ID of the entity it is linked to
    TUnk80135554Path *m_pPath; // 0x9C
    TINT m_iPathPoint;         // 0xA0
};

#endif
