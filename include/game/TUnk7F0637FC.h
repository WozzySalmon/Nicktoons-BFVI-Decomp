#ifndef GAME_TUNK7F0637FC_H
#define GAME_TUNK7F0637FC_H

#include "game/TUnk7F06F588.h"
#include "game/TUnk7F0703CC.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TString8.h"

// The name of the picture of something found in the levels, and of the one
// that shows it isn't found. Code in game/Unk7F0637FC.cpp.
const TCHAR *GetFindPicture(TINT a_iFind);
const TCHAR *GetFindPictureNotFound(TINT a_iFind);

// The picture of such a thing (0x58 bytes). Code in game/Unk7F0637FC.cpp.
class TUnk7F0637FC : public TUnk7F18BD34 {
public:
    TUnk7F0637FC(TINT a_iFind, TINT a_iAnchor);
    virtual ~TUnk7F0637FC();

    TUnk7F0701C0 *m_pPicture; // 0x54
};

// A table of those of a level (0xA4 bytes). Code in game/Unk7F0637FC.cpp.
class TUnk7F064078 : public TUnk7F06F588 {
public:
    enum {
        LAYOUT_Row,
        LAYOUT_Column,
        LAYOUT_TwoRows
    };

    TUnk7F064078(const TCHAR *a_szLevel, TINT a_iLayout, TINT a_iFirst, TINT a_iCount, TFLOAT a_fRowGap, TFLOAT a_fColumnGap);
    virtual ~TUnk7F064078();

    // Makes the pictures.
    void Create();
    void AddFind(TINT a_iFind);

    TString8 m_strLevel;                      // 0x74
    TINT m_iLayout;                           // 0x80
    T2DynamicVector<TUnk7F18BD34 *> m_aFinds; // 0x84
    TINT m_iFirst;                            // 0x9C: of the level's
    TINT m_iCount;                            // 0xA0
};

#endif
