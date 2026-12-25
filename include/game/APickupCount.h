#ifndef GAME_APICKUPCOUNT_H
#define GAME_APICKUPCOUNT_H

#include "game/AGUITable.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString16.h"

// The name of the picture of a kind of pickup, and of the large one (1). Code
// in game/APickupCount.cpp.
const TCHAR *GetPickupPicture(TINT a_iType, TINT a_iLarge);

// How many pickups of a kind somebody has: a picture and a number (0x68
// bytes). Code in game/APickupCount.cpp.
class APickupCount : public T2GUIElement {
public:
    enum {
        COUNT_Total,
        COUNT_Player1,
        COUNT_Player2
    };

    APickupCount(TINT a_iType, TINT a_iCount, TINT a_iLarge);
    virtual ~APickupCount();

    AGUIPolygon *m_pPicture; // 0x54
    AGUIText *m_pText;    // 0x58
    TString16 m_strCount;     // 0x5C
};

// Like it, but only its destructor is left in the game. Code in
// game/APickupCount.cpp.
class APickupCountOfTotal : public T2GUIElement {
public:
    virtual ~APickupCountOfTotal();

    AGUIPolygon *m_pPicture; // 0x54
    AGUIText *m_pText;    // 0x58
    TString16 m_strCount;     // 0x5C
};

// A table of those (0x90 bytes). Code in game/APickupCount.cpp.
class APickupCountTable : public AGUITable {
public:
    APickupCountTable(TINT a_iNumRows, TINT a_iNumColumns, TINT a_iLarge, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~APickupCountTable();

    void AddCount(TINT a_iType, TINT a_iCount);

    T2DynamicVector<T2GUIElement *> m_aCounts; // 0x74
    TINT m_iLarge;                             // 0x8C
};

#endif
