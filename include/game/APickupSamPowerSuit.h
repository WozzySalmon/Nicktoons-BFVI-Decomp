#ifndef GAME_APICKUPSAMPOWERSUIT_H
#define GAME_APICKUPSAMPOWERSUIT_H

#include "game/APickupSolid.h"

// Puts Sam into her peeler suit for a while (ASamPeelerSuit). Code in
// game/APickupSamPowerSuit.cpp.
class APickupSamPowerSuit : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupSamPowerSuit();

    virtual APlayerEntity *FindPlayer(TFLOAT a_fRange);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
    virtual TINT GetAmount();
    // How much harder she hits.
    virtual TFLOAT GetFactor();
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetDyingTime();
    virtual TINT GetNumFlashes();
};

#endif
