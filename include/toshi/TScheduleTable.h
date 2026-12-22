#ifndef TOSHI_TSCHEDULETABLE_H
#define TOSHI_TSCHEDULETABLE_H

#include "toshi/TScheduleEntry.h"

class TScheduleTable {
public:
    TINT m_iBase;
    TScheduleEntry m_aEntries[10];

    TScheduleTable() : m_iBase(-1) {}

    TScheduleEntry *Get(TINT a_iId) { return &m_aEntries[a_iId - m_iBase]; }
};

#endif
