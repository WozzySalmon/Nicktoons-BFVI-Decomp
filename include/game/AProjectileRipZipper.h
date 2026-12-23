#ifndef GAME_APROJECTILERIPZIPPER_H
#define GAME_APROJECTILERIPZIPPER_H

#include "game/AGenericProjectile.h"

// What an APropRipZipper fires.
class AProjectileRipZipper : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    AProjectileRipZipper();
    virtual ~AProjectileRipZipper();

    virtual void Unk04(TFLOAT a_fDeltaTime);
    virtual void Unk06(void *a_pUnk);
    virtual void Unk07(void *a_pUnk);
    virtual void Unk08(void *a_pUnk);
    virtual void Unk09(void *a_pUnk);

    void Unk7F159668(TObject *a_pOwner, TFLOAT a_fUnk);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

#endif
