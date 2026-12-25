#ifndef GAME_ALEVELPICKUPSBOX_H
#define GAME_ALEVELPICKUPSBOX_H

#include "game/AMedalDisplay.h"
#include "game/APickupCount.h"

// A box with the pickups of a level (only its destructor is left in the
// game). Code in game/ALevelPickupsBox.cpp.
class ALevelPickupsBox : public AGUIFrame {
public:
    ALevelPickupsBox();
    virtual ~ALevelPickupsBox();

    AGUITable m_oTable;   // 0xD8
    AGUIText m_oText1;   // 0x14C
    APickupCountTable m_oCounts;  // 0x2C0
    AGUIText m_oText2;   // 0x350
    TString16 m_strUnused4C4;   // 0x4C4
    AMedalDisplay m_oMedal;  // 0x4D0
};

#endif
