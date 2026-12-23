#ifndef GAME_APROJECTILE_H
#define GAME_APROJECTILE_H

#include "toshi/TObject.h"

// The base of the projectiles (8 bytes). Code in game/Unk7F15DC9C.cpp.
class AProjectile : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AProjectile() {}

    virtual void Unk7F15CD84(TObject *a_pUnk) = 0;
    virtual void Unk7F15CF50(TFLOAT a_fDeltaTime) = 0; // OpenToshi's Tick
    virtual void Unk7F15D2D4(TINT a_iUnk) = 0;

    TBOOL IsActive() const { return m_uiFlags & 1; }

    TUINT8 m_uiFlags; // 0x4: 1 = active
};

#endif
