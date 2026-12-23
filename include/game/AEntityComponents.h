#ifndef GAME_AENTITYCOMPONENTS_H
#define GAME_AENTITYCOMPONENTS_H

#include "game/AEntityModelComponent.h"
#include "game/TUnk7F0C4B38.h"

class TModelAnimInterface;

// The other components of a visible entity. Code in game/Unk7F162148.cpp.

// Its animations (0x24 bytes): made from what lbl_80135120 finds for the
// entity's type.
class TUnk7F162148 : public TUnk7F0C4B38 {
public:
    TUnk7F162148(ABaseEntity *a_pEntity, void *a_pUnk) __asm__("fn_7F162148");
    virtual ~TUnk7F162148();

    // How long the animation of a state is.
    TFLOAT Unk7F162534(TINT a_iState) __asm__("fn_7F162534");

    TUINT8 m_aUnk0C[0x18];
};

// 0x10 bytes.
class TUnk7F162610 : public TUnk7F0C4B38 {
public:
    TUnk7F162610(ABaseEntity *a_pEntity) __asm__("fn_7F162610");
    virtual ~TUnk7F162610();

    TFLOAT Unk7F162694(TINT a_iState) __asm__("fn_7F162694");

    TUINT8 m_aUnk0C[0x4];
};

// 0x7C bytes: part of every visible entity.
class TUnk7F162774 : public TUnk7F0C4B38 {
public:
    TUnk7F162774(ABaseEntity *a_pEntity) __asm__("fn_7F162774");
    virtual ~TUnk7F162774();

    void Unk7F162890(const TCHAR *a_szModelName) __asm__("fn_7F162890");
    void Unk7F162A64(TFLOAT a_fDeltaTime) __asm__("fn_7F162A64");
    void Unk7F1632BC(TBOOL a_bVisible) __asm__("fn_7F1632BC");

    TUINT8 m_aUnk0C[0x70];
};

#endif
