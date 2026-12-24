#ifndef GAME_TUNK7F062ED0_H
#define GAME_TUNK7F062ED0_H

#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "game/TUnk7F07347C.h"

// The message that a costume can be bought: how many pickups are left, and of
// which (0xA90 bytes). Code in game/Unk7F062ED0.cpp.
class TUnk7F062ED0 : public TUnk7F07347C {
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

    TUnk7F062ED0();
    virtual ~TUnk7F062ED0();
    virtual void SetAlpha(TFLOAT a_fAlpha);

    void Show(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy);
    void SetValues(TINT a_iCount, TINT a_iPickup, TINT a_iTrophy);
    // Adds an element at the end of a row.
    void AddToRow(TINT a_iRow, T2GUIElement *a_pElement, TBOOL a_bFirst, TFLOAT a_fGap);
    void UpdateLayout();

    T2GUIElement m_aRows[NUM_ROWS];         // 0xD8
    TUnk7F071B74 m_aTexts[NUM_TEXTS];       // 0x1D4
    TUnk7F0703CC m_aIcons[NUM_ICONS]; // 0x7A4
    TWCHAR m_awCount[10];                   // 0xA7C
};

#endif
