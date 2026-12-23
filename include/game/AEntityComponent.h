#ifndef GAME_AENTITYCOMPONENT_H
#define GAME_AENTITYCOMPONENT_H

#include "toshi/Defines.h"

class ABaseEntity;
struct AEntityIOPacket;

// A part of an entity: its model, animations, motor, behaviour... (OpenToshi's
// AEntityComponent2), 0xC bytes. Code in game/Unk7F0C4B38.cpp.
class AEntityComponent {
public:
    AEntityComponent(ABaseEntity *a_pOwner) __asm__("fn_7F0C4B38");
    virtual ~AEntityComponent();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("Tick__16AEntityComponent");
    virtual void ResetComponent() __asm__("ResetComponent__16AEntityComponent");
    virtual TUINT32 IsEnabled() const __asm__("fn_7F0C4B94");
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__16AEntityComponent");

    ABaseEntity *m_pOwner; // 0x0
    TUINT32 m_bEnabled;    // 0x4
    // 0x8: vtable
};

#endif
