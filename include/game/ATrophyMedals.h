#ifndef GAME_ATROPHYMEDALS_H
#define GAME_ATROPHYMEDALS_H

#include "game/AInputHelper.h"
#include "game/AGUITable.h"
#include "game/AGUIPicture.h"
#include "game/AGUIText.h"
#include "toshi/T2Array.h"
#include "toshi/TString16.h"

// The medals in the trophy viewer (0x20D8 bytes). Code in
// game/ATrophyMedals.cpp.
class ATrophyMedals : public T2GUIElement {
public:
    enum {
        NUM_ROWS = 4,
        NUM_COLUMNS = 5,
        NUM_MEDALS = NUM_ROWS * NUM_COLUMNS,

        NUM_PICKUP_MEDALS = 7,
        NUM_ITEM_MEDALS = 9,
        NUM_DEMOLITION_MEDALS = 4
    };

    ATrophyMedals(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~ATrophyMedals();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void CreateMedals();
    void UpdateText();
    // Shows the medals as they are, and which is selected.
    void UpdateLook();
    void PlayMoveSound();

    TString16 m_strText;                                             // 0x54
    AGUIText m_oText;                                            // 0x60
    AGUIText m_oName;                                            // 0x1D4
    AGUIPicture m_aPickupMedals[NUM_PICKUP_MEDALS];         // 0x348
    AGUIPicture m_aItemMedals[NUM_ITEM_MEDALS];             // 0xD3C
    AGUIPicture m_aDemolitionMedals[NUM_DEMOLITION_MEDALS]; // 0x1A08
    TUINT8 m_abPickupMedals[NUM_PICKUP_MEDALS];                      // 0x1FB8: whether each is won
    T2Array<TBOOL, NUM_ITEM_MEDALS> m_abItemMedals;                                  // 0x1FC0
    TUINT8 m_abDemolitionMedals[NUM_DEMOLITION_MEDALS];              // 0x1FE4
    TFLOAT m_afAngles[NUM_MEDALS];                                           // 0x1FE8
    AGUITable m_oTable;                                           // 0x2038
    TINT m_iColumn;                                                  // 0x20AC
    TINT m_iRow;                                                     // 0x20B0
    AInputHelper m_oInput;                                           // 0x20B4
    TFLOAT m_fTime;                                                  // 0x20D4: the angle of the selected one's pulse
};

#endif
