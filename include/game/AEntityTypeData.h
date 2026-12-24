#ifndef GAME_AENTITYTYPEDATA_H
#define GAME_AENTITYTYPEDATA_H

#include "toshi/TString8.h"

class TClass;
class TTRB;

// A loaded entity type (0x18 bytes): the entity system keeps one for each
// kind of entity in the level.
struct AEntityTypeData {
    TTRB *m_pTRB;           // 0x0: its data file
    const TClass *m_pClass; // 0x4
    TString8 m_strName;     // 0x8
    // The file's data; each class has its own layout.
    void *m_pUnk14;         // 0x14
};

#endif
