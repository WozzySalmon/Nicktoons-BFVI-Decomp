#ifndef GAME_APROJECTILE_H
#define GAME_APROJECTILE_H

#include "toshi/TObject.h"

class ABaseEntity;

// The base of the projectiles (8 bytes). Code in game/AProjectile.cpp.
class AProjectile : public TObject {
    TDECLARE_CLASS();

public:
    AProjectile() TSTRIPPED;
    virtual ~AProjectile() {}

    // Fires it.
    virtual void Activate(ABaseEntity *a_pOwner) = 0;
    virtual void Tick(TFLOAT a_fDeltaTime) = 0; // OpenToshi's
    virtual void Deactivate(TBOOL a_bExplode) = 0;

    TBOOL IsActive() const TSTRIPPED;

    TUINT8 m_uiFlags; // 0x4: 1 = active
};

inline AProjectile::AProjectile() : m_uiFlags(0) {}
inline TBOOL AProjectile::IsActive() const { return m_uiFlags & 1; }

#endif
