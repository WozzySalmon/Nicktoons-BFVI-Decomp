#ifndef GAME_TUNK7F06147C_H
#define GAME_TUNK7F06147C_H

#include "game/AFindPicture.h"
#include "game/AGUITable.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "toshi/TString16.h"

// Classes of which only the destructor is left in the game.

// Two elements that it deletes and a string (0x68 bytes). Code in
// game/Unk7F06147C.cpp.
class TUnk7F06147C : public T2GUIElement {
public:
    virtual ~TUnk7F06147C();

    T2GUIElement *m_pUnk54; // 0x54
    T2GUIElement *m_pUnk58; // 0x58
    TString16 m_strUnk5C;   // 0x5C
};

// A box with what a level has. Code in game/ALevelFindsBox.cpp.
class ALevelFindsBox : public AGUIFrame {
public:
    ALevelFindsBox();
    virtual ~ALevelFindsBox();

    AGUITable m_oTable;    // 0xD8
    AGUIText m_oText;     // 0x14C
    AFindTable m_oPlaces;   // 0x2C0
    TUnk7F06147C m_oUnk364;   // 0x364
};

#endif
