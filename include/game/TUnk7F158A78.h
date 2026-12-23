#ifndef GAME_TUNK7F158A78_H
#define GAME_TUNK7F158A78_H

#include "game/AGenericProjectile.h"

class AModelInstance;

// A projectile with a model (0x2F0 bytes). Code in game/Unk7F158A78.cpp.
class TUnk7F158A78 : public AGenericProjectile {
public:
    TUnk7F158A78(TINT a_iType, const TCHAR *a_szModel);
    virtual ~TUnk7F158A78();

    virtual void Activate(ABaseEntity *a_pOwner);
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnHitWorld(TUnk7F15C448Result *a_pHit);
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pHit);
    virtual void OnHitEntity(TUnk7F15C448Result *a_pHit);

    // Takes it out of the game.
    void Stop();
    void SetModelVisible(TBOOL a_bVisible);
    // Puts the model where the projectile is.
    void UpdateModel();

    AModelInstance *m_pModel; // 0x2E0: or TNULL
    TINT m_iSequence;         // 0x2E4: "anim_loop"
};

#endif
