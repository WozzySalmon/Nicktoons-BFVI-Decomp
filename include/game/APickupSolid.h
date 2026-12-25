#ifndef GAME_APICKUPSOLID_H
#define GAME_APICKUPSOLID_H

#include "game/APickup.h"

// The parent of the pickups with a model (0x140 bytes).
class APickupSolid : public APickup {
    TDECLARE_CLASS();

public:
    // m_uiPickupFlags
    enum {
        SOLIDFLAG_Dying = 0x2,
        SOLIDFLAG_Opaque = 0x4
    };

    APickupSolid(TINT a_iPickupType, TINT a_iShadow, TFLOAT a_fUnused);
    virtual ~APickupSolid() {}

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnCollected();
    virtual TINT GetAmount();
    virtual void Drop(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity);
    virtual void OnDropFinished();
    virtual void Show();
    virtual TFLOAT GetDyingTime();
    virtual TINT GetNumFlashes();
    virtual void SetAlpha(TFLOAT a_fAlpha);

    // It goes away after GetDyingTime, with GetNumFlashes flashes.
    void StartDying();
    void UpdateFlashes(TFLOAT a_fDeltaTime);
    void Unk7F13CA20();
    void Unk7F13CA24();

    TFLOAT m_fDyingTime;  // 0x130
    TFLOAT m_fDyingTimer; // 0x134
    TFLOAT m_fFlashTimer; // 0x138
    TUINT8 m_uiFlashes;   // 0x13C
    TUINT8 m_aUnk13D[0x3];
};

#endif
