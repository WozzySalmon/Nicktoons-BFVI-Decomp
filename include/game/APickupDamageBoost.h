#ifndef GAME_APICKUPDAMAGEBOOST_H
#define GAME_APICKUPDAMAGEBOOST_H

#include "game/AFXCompositionInstance.h"
#include "game/APickupSolid.h"

// Makes a player hit harder for a while (0x210 bytes). Code in
// game/APickupDamageBoost.cpp.
class APickupDamageBoost : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupDamageBoost();
    virtual ~APickupDamageBoost();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void SetVisible(TBOOL a_bValue);
    virtual void Hide();
    virtual TINT GetAmount();
    // How long it takes to wear off, and how much it is.
    virtual TINT GetFadeTime();
    virtual TFLOAT GetFactor();
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetDyingTime();
    virtual TINT GetNumFlashes();

    AFXCompositionInstance m_oEffect; // 0x140
};

#endif
