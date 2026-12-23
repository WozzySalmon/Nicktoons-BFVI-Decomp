#ifndef GAME_APROJECTILETURRETMISSILE_H
#define GAME_APROJECTILETURRETMISSILE_H

#include "game/AGenericProjectile.h"
#include "toshi/TObject.h"

class AModelInstance;

class AProjectileTurretMissile : public AGenericProjectile {
    TDECLARE_CLASS();

public:
    void Unk7F15B7CC();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
    AProjectileTurretMissile(TINT a_iUnk, const TCHAR *a_szName, TFLOAT a_fUnk) __asm__("fn_7F15B530");
    virtual ~AProjectileTurretMissile();
    virtual void Unk03(void *a_pUnk);
    virtual void Unk04(TFLOAT a_fDeltaTime);
    virtual void Unk06(void *a_pUnk);
    virtual void Unk07(void *a_pUnk);
    virtual void Unk08(void *a_pUnk);
    virtual void Unk09(void *a_pUnk);
    virtual TINT Unk10() { return 6; }
    virtual void Unk11();


    AModelInstance *m_pUnk2E0;
    TINT m_iUnk2E4;
    TFLOAT m_fUnk2E8;
    TUINT8 m_aUnk2EC[4];
};

#endif
