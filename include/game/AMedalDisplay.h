#ifndef GAME_AMEDALDISPLAY_H
#define GAME_AMEDALDISPLAY_H

#include "game/AFindPicture.h"
#include "game/AGUITable.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"
#include "toshi/TString16.h"

// Classes of which only the destructor is left in the game.

// Two elements that it deletes and a string (0x68 bytes). Code in
// game/AMedalDisplay.cpp.
class AMedalDisplay : public T2GUIElement {
public:
    virtual ~AMedalDisplay();

    T2GUIElement *m_pPicture; // 0x54
    T2GUIElement *m_pText; // 0x58
    TString16 m_strText;   // 0x5C
};

// A box with what a level has. Code in game/ALevelFindsBox.cpp.
class ALevelFindsBox : public AGUIFrame {
public:
    ALevelFindsBox();
    virtual ~ALevelFindsBox();

    AGUITable m_oTable;    // 0xD8
    AGUIText m_oText;     // 0x14C
    AFindTable m_oPlaces;   // 0x2C0
    AMedalDisplay m_oMedal;   // 0x364
};

#endif
