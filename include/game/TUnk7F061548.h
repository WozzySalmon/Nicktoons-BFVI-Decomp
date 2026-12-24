#ifndef GAME_TUNK7F061548_H
#define GAME_TUNK7F061548_H

#include "game/AInputHelper.h"
#include "game/TUnk7F06F588.h"
#include "game/TUnk7F0703CC.h"
#include "game/TUnk7F071B74.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// The medals in the trophy viewer (0x20D8 bytes). Code in
// game/Unk7F061548.cpp.
class TUnk7F061548 : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 4,
        NUM_COLUMNS = 5,
        NUM_MEDALS = NUM_ROWS * NUM_COLUMNS,

        NUM_PICKUP_MEDALS = 7,
        NUM_ITEM_MEDALS = 9,
        NUM_DEMOLITION_MEDALS = 4
    };

    TUnk7F061548(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~TUnk7F061548();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void CreateMedals();
    void UpdateText();
    // Shows the medals as they are, and which is selected.
    void UpdateLook();
    void PlayMoveSound();

    TString16 m_strText;                                             // 0x54
    TUnk7F071B74 m_oText;                                            // 0x60
    TUnk7F071B74 m_oName;                                            // 0x1D4
    TUnk7F0703CC m_aPickupMedals[NUM_PICKUP_MEDALS];         // 0x348
    TUnk7F0703CC m_aItemMedals[NUM_ITEM_MEDALS];             // 0xD3C
    TUnk7F0703CC m_aDemolitionMedals[NUM_DEMOLITION_MEDALS]; // 0x1A08
    TUINT8 m_abPickupMedals[NUM_PICKUP_MEDALS];                      // 0x1FB8: whether each is won
    T2Array<TBOOL, NUM_ITEM_MEDALS> m_abItemMedals;                                  // 0x1FC0
    TUINT8 m_abDemolitionMedals[NUM_DEMOLITION_MEDALS];              // 0x1FE4
    TFLOAT m_afAngles[NUM_MEDALS];                                           // 0x1FE8
    TUnk7F06F588 m_oTable;                                           // 0x2038
    TINT m_iColumn;                                                  // 0x20AC
    TINT m_iRow;                                                     // 0x20B0
    AInputHelper m_oInput;                                           // 0x20B4
    TFLOAT m_fTime;                                                  // 0x20D4: the angle of the selected one's pulse
};

#endif
