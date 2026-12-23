#ifndef GAME_TUNK8013559C_H
#define GAME_TUNK8013559C_H

#include "toshi/T2SList.h"

class APropPlatform;
struct TUnk80135554Path;

// The platforms of the level by their path (4 bytes): those on the same path
// are kept going together when one of them is near. Code in
// game/Unk7F123C34.cpp.
class TUnk8013559C {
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
        Group(TUnk80135554Path *a_pPath) : m_pPath(a_pPath) {}

        TUnk80135554Path *m_pPath;  // 0x4
        T2SList<Entry> m_oPlatforms; // 0x8
    };

    TUnk8013559C();
    ~TUnk8013559C();

    void AddPlatform(APropPlatform *a_pPlatform, TUnk80135554Path *a_pPath);
    // Each frame.
    void Update();

    T2SList<Group> m_oGroups; // 0x0
};

extern TUnk8013559C *lbl_8013559C __asm__("lbl_8013559C");

#endif
