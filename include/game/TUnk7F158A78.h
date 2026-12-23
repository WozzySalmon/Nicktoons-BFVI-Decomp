#ifndef GAME_TUNK7F158A78_H
#define GAME_TUNK7F158A78_H

#include "game/AGenericProjectile.h"

struct TUnk7F158A78Sub {
    TUINT8 m_aPad[0x5C];
    TUINT16 m_usFlags;
};

// A projectile with a model (0x2E0: its instance).
class TUnk7F158A78 : public AGenericProjectile {
public:
    TUnk7F158A78(TINT a_iUnk, const TCHAR *a_szModel) __asm__("fn_7F158A78");
    virtual ~TUnk7F158A78();

    virtual void Activate(ABaseEntity *a_pUnk) __asm__("fn_7F158BA4");
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F158CC4");
    virtual void OnHitWorld(TUnk7F15C448Result *a_pUnk) __asm__("fn_7F158E28");
    virtual void OnHitPlayer(TUnk7F15C448Result *a_pUnk) __asm__("fn_7F158E60");
    virtual void OnHitEntity(TUnk7F15C448Result *a_pUnk) __asm__("fn_7F158E94");

    // Takes it out of the game.
    void Unk7F158C30() __asm__("fn_7F158C30");
    void Unk7F158C90(TBOOL a_bEnable) __asm__("fn_7F158C90");

    TUnk7F158A78Sub *m_pUnk2E0; // 0x2E0
};

#endif
