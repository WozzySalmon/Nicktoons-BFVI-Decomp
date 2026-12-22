#ifndef TOSHI_TSCHEDULETABLE_H
#define TOSHI_TSCHEDULETABLE_H

#include "toshi/TScheduleEntry.h"

// A class's schedules, numbered from m_iBase: SIZE of them (each object's
// size in the original shows how many).
template <TINT SIZE>
class TScheduleTable {
public:
    TINT m_iBase;
    TScheduleEntry m_aEntries[SIZE];

    TScheduleTable() : m_iBase(-1) {}

    TScheduleEntry *Get(TINT a_iId) { return &m_aEntries[a_iId - m_iBase]; }
};

#endif
