#ifndef GAME_APICKUPSPEEDBOOST_H
#define GAME_APICKUPSPEEDBOOST_H

#include "game/AFXCompositionInstance.h"
#include "game/APickupSolid.h"

// Makes a player faster for a while (0x210 bytes). Code in
// game/APickupSpeedBoost.cpp.
class APickupSpeedBoost : public APickupSolid {
    TDECLARE_CLASS();

public:
    APickupSpeedBoost();
    virtual ~APickupSpeedBoost();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iUnk);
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
