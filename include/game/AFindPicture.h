#ifndef GAME_AFINDPICTURE_H
#define GAME_AFINDPICTURE_H

#include "game/AGUITable.h"
#include "game/AGUIPicture.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString8.h"

// What is found in the levels: the number of its event ("ITEM-001"), named after its
// picture.
enum {
    FIND_Pearl = 1,
    FIND_MeatCrate = 2,
    FIND_BobHead = 4,
    FIND_SignDanger = 6,
    FIND_Trixie = 7,
    FIND_Surfboard = 9,
    FIND_StatueTiki = 11,
    FIND_Pumpkin = 12,
    FIND_Spatula = 13,
    FIND_Antenna = 14,
    FIND_DannyHead = 16,
    FIND_SignShhh = 18,
    FIND_DaRules = 19,
    FIND_Karate = 21,
    FIND_StatueEaster = 23,
    FIND_Cat = 24,
    FIND_ShipsWheel = 25,
    FIND_SolarPanel = 26,
    FIND_TimmyHead = 28,
    FIND_SignNoSponge = 30,
    FIND_9Ball = 31,
    FIND_TexanFlag = 33,
    FIND_StatueAsia = 35,
    FIND_SamuraiBanner = 36,
    FIND_Ukelele = 37,
    FIND_Satellite = 38,
    FIND_JimmyHead = 40,
    FIND_SignArtist = 42,
    FIND_FishBowl = 43,
    FIND_Rocketship = 45,
    FIND_StatueMenhir = 47,
    FIND_RecycleBin = 48
};

// The name of the picture of something found in the levels, and of the one
// that shows it isn't found. Code in game/AFindTable.cpp.
const TCHAR *GetFindPicture(TINT a_iFind);
const TCHAR *GetFindPictureNotFound(TINT a_iFind);

// The picture of such a thing (0x58 bytes). Code in game/AFindTable.cpp.
class AFindPicture : public T2GUIElement {
public:
    AFindPicture(TINT a_iFind, TINT a_iAnchor);
    virtual ~AFindPicture();

    AGUIPolygon *m_pPicture; // 0x54
};

// A table of those of a level (0xA4 bytes). Code in game/AFindTable.cpp.
class AFindTable : public AGUITable {
public:
    enum {
        LAYOUT_Row,
        LAYOUT_Column,
        LAYOUT_TwoRows
    };

    AFindTable(const TCHAR *a_szLevel, TINT a_iLayout, TINT a_iFirst, TINT a_iCount, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~AFindTable();

    // Makes the pictures.
    void Create();
    void AddFind(TINT a_iFind);

    TString8 m_strLevel;                      // 0x74
    TINT m_iLayout;                           // 0x80
    T2DynamicVector<T2GUIElement *> m_aFinds; // 0x84
    TINT m_iFirst;                            // 0x9C: of the level's
    TINT m_iCount;                            // 0xA0
};

#endif
