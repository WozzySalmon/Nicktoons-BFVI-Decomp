#ifndef GAME_APLATFORMMANAGER_H
#define GAME_APLATFORMMANAGER_H

#include "toshi/T2SList.h"

class APropPlatform;
struct AWaypointDataPath;

// The platforms of the level by their path (4 bytes): those on the same path
// are kept going together when one of them is near. Code in
// game/APropPlatform.cpp.
class APlatformManager {
public:
    // A platform (0x8 bytes).
    class Entry : public T2SList<Entry>::Node {
    public:
        Entry(APropPlatform *a_pPlatform) : m_pPlatform(a_pPlatform) {}

        APropPlatform *m_pPlatform; // 0x4
    };

    // The platforms on a path (0xC bytes).
    class Group : public T2SList<Group>::Node {
    public:
        Group(AWaypointDataPath *a_pPath) : m_pPath(a_pPath) {}

        AWaypointDataPath *m_pPath;  // 0x4
        T2SList<Entry> m_oPlatforms; // 0x8
    };

    APlatformManager();
    ~APlatformManager();

    void AddPlatform(APropPlatform *a_pPlatform, AWaypointDataPath *a_pPath);
    // Each frame.
    void Update();

    T2SList<Group> m_oGroups; // 0x0
};

extern APlatformManager *lbl_8013559C __asm__("lbl_8013559C");

#endif
