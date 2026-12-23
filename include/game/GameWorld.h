#ifndef GAME_GAMEWORLD_H
#define GAME_GAMEWORLD_H

// The parts of the game's world that the states update each frame.

#include "game/AProjectileManager.h"
#include "game/ALight.h"
#include "game/TUnk7F0CFlags.h"
#include "game/TUnk7F13B6EC.h"
#include "game/TUnk8013558C.h"
#include "toshi/T2DList.h"

class ABaseEntity;

// The entity system.
class TUnk7F0C54F4 {
public:
    void Unk7F0C52E8(ABaseEntity *a_pEntity) __asm__("fn_7F0C52E8");
    void Unk7F0C538C(ABaseEntity *a_pEntity) __asm__("fn_7F0C538C");
    void Unk7F0C54F4(TINT a_iUnk, TFLOAT a_fDelta) __asm__("fn_7F0C54F4");

    // Takes the next free entry of the table.
    TUnk7F0CFlags *NewFlags(ABaseEntity *a_pOwner)
    {
        TUnk7F0CFlags *pFlags = &m_pFlags[m_iFlagsCount++];
        pFlags->m_pOwner = a_pOwner;
        pFlags->m_iUnk08 = 1;
        return pFlags;
    }

    TINT m_iUnk00;                    // 0x0
    T2DList<ABaseEntity> m_oEntities; // 0x4
    TUINT8 m_aUnk0C[0x332B8 - 0xC];
    TUnk7F0CFlags *m_pFlags; // 0x332B8: the entities' flags
    TINT m_iFlagsCount;      // 0x332BC
};

class TUnk7F15560Prefix {
public:
    TUINT8 m_aUnk[0x354];
};

class TUnk80135560 : public TUnk7F15560Prefix {
public:
    void Unk7F0D7094(TINT a_iUnk) __asm__("fn_7F0D7094");
    virtual void Unk0();
    virtual void Unk1();
    virtual void Unk2(TFLOAT a_fDelta);
};

class TUnk7F090230 {
public:
    void Unk7F090230(TFLOAT a_fDelta) __asm__("fn_7F090230");
};

extern TUnk7F0C54F4 *lbl_8013552C __asm__("lbl_8013552C");
extern TUnk80135560 *lbl_80135560 __asm__("lbl_80135560");
extern TUnk7F090230 *lbl_8013530C __asm__("lbl_8013530C");
extern TUnk7F13B6EC *lbl_801355B0 __asm__("lbl_801355B0");
extern TUnk8013558C *lbl_8013558C __asm__("lbl_8013558C");

#endif
