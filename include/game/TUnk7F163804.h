#ifndef GAME_TUNK7F163804_H
#define GAME_TUNK7F163804_H

#include "toshi/TVector4.h"

class ABaseEntity;

// What the sand monster breathes at the players in its second attack (0xAF0
// bytes). Code in game/Unk7F162148.cpp, not written yet.
class TUnk7F163804 {
public:
    TUnk7F163804(ABaseEntity *a_pOwner) __asm__("fn_7F163804");

    void Unk7F1639E0() __asm__("fn_7F1639E0"); // its start
    void Unk7F1639F8() __asm__("fn_7F1639F8"); // its end
    void Unk7F163B80() __asm__("fn_7F163B80"); // stops it at once
    void Unk7F163BA0(TFLOAT a_fDeltaTime) __asm__("fn_7F163BA0");
    // The one of what it holds to attack from a_rcPosition, or TNULL.
    ABaseEntity *Unk7F164048(const TVector4 &a_rcPosition) __asm__("fn_7F164048");
    TBOOL Unk7F1640E8() __asm__("fn_7F1640E8");
    TBOOL Unk7F164524() __asm__("fn_7F164524");

    virtual ~TUnk7F163804();

    TVector4 m_avUnk[0xAE];
};

#endif
