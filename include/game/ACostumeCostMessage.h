#ifndef GAME_ACOSTUMECOSTMESSAGE_H
#define GAME_ACOSTUMECOSTMESSAGE_H

#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "game/AGUIFrame.h"

// The message that a costume can be bought: how many pickups are left, and of
// which (0xA90 bytes). Code in game/ACostumeCostMessage.cpp.
class ACostumeCostMessage : public AGUIFrame {
public:
    enum {
        ROW_First,
        ROW_Second,
        ROW_Both, // has the two in it
        NUM_ROWS
    };

    enum {
        NUM_TEXTS = 4,
        NUM_ICONS = 2
    };

    ACostumeCostMessage();
    virtual ~ACostumeCostMessage();
    virtual void SetAlpha(TFLOAT a_fAlpha);

    void Show(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy);
    void SetValues(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy);
    // Adds an element at the end of a row.
    void AddToRow(TINT a_iRow, T2GUIElement *a_pElement, TBOOL a_bFirst, TFLOAT a_fGap);
    void UpdateLayout();

    T2GUIElement m_aRows[NUM_ROWS];         // 0xD8
    AGUIText m_aTexts[NUM_TEXTS];       // 0x1D4
    AGUIPicture m_aIcons[NUM_ICONS]; // 0x7A4
    TWCHAR m_awCount[10];                   // 0xA7C
};

#endif
