#ifndef GAME_TUNK7F062698_H
#define GAME_TUNK7F062698_H

#include "game/TUnk7F06F588.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString16.h"

// The name of the picture of a kind of pickup, and of the large one (1). Code
// in game/Unk7F062698.cpp.
const TCHAR *GetPickupPicture(TINT a_iType, TINT a_iLarge);

// How many pickups of a kind somebody has: a picture and a number (0x68
// bytes). Code in game/Unk7F062698.cpp.
class TUnk7F062698 : public TUnk7F18BD34 {
public:
    enum {
        COUNT_Total,
        COUNT_Player1,
        COUNT_Player2
    };

    TUnk7F062698(TINT a_iType, TINT a_iCount, TINT a_iLarge);
    virtual ~TUnk7F062698();

    TUnk7F0701C0 *m_pPicture; // 0x54
    TUnk7F071B74 *m_pText;    // 0x58
    TString16 m_strCount;     // 0x5C
};

// Like it, but only its destructor is left in the game. Code in
// game/Unk7F062698.cpp.
class TUnk7F062B04 : public TUnk7F18BD34 {
public:
    virtual ~TUnk7F062B04();

    TUnk7F0701C0 *m_pPicture; // 0x54
    TUnk7F071B74 *m_pText;    // 0x58
    TString16 m_strCount;     // 0x5C
};

// A table of those (0x90 bytes). Code in game/Unk7F062698.cpp.
class TUnk7F062BD0 : public TUnk7F06F588 {
public:
    TUnk7F062BD0(TINT a_iNumRows, TINT a_iNumColumns, TINT a_iLarge, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~TUnk7F062BD0();

    void AddCount(TINT a_iType, TINT a_iCount);

    T2DynamicVector<TUnk7F18BD34 *> m_aCounts; // 0x74
    TINT m_iLarge;                             // 0x8C
};

#endif
