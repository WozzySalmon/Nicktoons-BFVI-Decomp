#ifndef GAME_APICKUPSOLID_H
#define GAME_APICKUPSOLID_H

#include "game/APickup.h"

// The parent of the pickups with a model (0x140 bytes).
class APickupSolid : public APickup {
    TDECLARE_CLASS();

public:
    APickupSolid(TINT a_iKind, TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F13C658");
    virtual ~APickupSolid() {}

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F13C758");
    virtual void Unk7F13C81C() __asm__("fn_7F13C81C");
    virtual TINT Unk7F13CAF8();
    virtual void Unk7F13C7E8(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity) __asm__("fn_7F13C7E8");
    virtual void Unk7F13C850() __asm__("fn_7F13C850");
    virtual void Unk7F13C6D4() __asm__("fn_7F13C6D4");
    virtual TFLOAT Unk7F13CB00();
    virtual TINT Unk7F13CB0C();
    virtual void Unk7F13CB14(TFLOAT a_fValue);

    void Unk7F13AD08(ABaseEntity *a_pEntity, const TVector4 &a_rcVelocity) { APickup::Unk7F13C7E8(a_pEntity, a_rcVelocity); }
    void Unk7F13AA98() { APickup::Unk7F13C81C(); }
    void Unk7F13C870() __asm__("fn_7F13C870");
    void Unk7F13CA20();
    void Unk7F13CA24();

    TFLOAT m_fUnk130; // 0x130
    TFLOAT m_fUnk134; // 0x134
    TFLOAT m_fUnk138; // 0x138
    TUINT8 m_uiUnk13C; // 0x13C
    TUINT8 m_aUnk13D[0x3];
};

#endif
