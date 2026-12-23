#ifndef GAME_ASAVAGECABBAGETENTACLE_H
#define GAME_ASAVAGECABBAGETENTACLE_H

#include "game/ABaseEntity.h"

class ASavageCabbage;
class TUnk7F10E30CEntry;

// A tentacle of the savage cabbage (0x2E0 bytes). Code in
// game/Unk7F0F8280.cpp.
class ASavageCabbageTentacle : public ABaseEntity {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Dead = 4
    };

    ASavageCabbageTentacle(ASavageCabbage *a_pOwner = TNULL) __asm__("fn_7F0F82A4");
    virtual ~ASavageCabbageTentacle();
    // Its first new virtual function: makes it, with a number of small
    // tentacles.
    virtual void CreateTentacle(TINT a_iNumSmall) __asm__("fn_7F0F8788");

    // Moves it with the cabbage's roots.
    void SetTransform(const TMatrix44 &a_rcMatrix) __asm__("Unk7F0F91A8__22ASavageCabbageTentacle");
    // Attacks a player after a_fDelay.
    void Attack(TUnk7F10E30CEntry *a_pPlayer, TFLOAT a_fDelay) __asm__("Unk7F0F92D8__22ASavageCabbageTentaclePvf");
    void Unk7F0F931C() __asm__("fn_7F0F931C");
    TBOOL Unk7F0FB8D0() const __asm__("Unk7F0FB8D0__C22ASavageCabbageTentacle");

    TUINT8 m_aUnk90[0x2E0 - 0x90];
};

#endif
