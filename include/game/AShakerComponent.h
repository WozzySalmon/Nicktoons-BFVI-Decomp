#ifndef GAME_ASHAKERCOMPONENT_H
#define GAME_ASHAKERCOMPONENT_H

#include "game/AEntityComponent.h"

// Shakes its entity when it is hit (OpenToshi's), 0x44 bytes. Code in
// game/Unk7F11B5E0.cpp.
class AShakerComponent : public AEntityComponent {
public:
    struct Swing {
        TINT m_iDirection;
        TFLOAT m_fAngle;
    };

    AShakerComponent(ABaseEntity *a_pEntity) __asm__("fn_7F11C058");
    virtual ~AShakerComponent();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F11C548"); // OpenToshi's Tick
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F11C204");

    // Ends the swing and the bounce.
    void Stop();

    // Whether the swings and the bounces are over.
    TBOOL HasFinished() const TSTRIPPED;

    TINT m_iSwing;        // 0x0C: the current swing, -1: none
    TFLOAT m_fAngle;      // 0x10
    TBOOL m_bSwingBack;   // 0x14
    Swing m_aSwings[3];   // 0x18
    TFLOAT m_fBounce;     // 0x30
    TFLOAT m_fBounceSize; // 0x34
    TFLOAT m_fBounceBaseY; // 0x38
    TINT m_iBounce;       // 0x3C: the current bounce, -1: none
    TBOOL m_bBounceDown;  // 0x40
};

inline TBOOL AShakerComponent::HasFinished() const { return m_iSwing > 2 && m_iBounce >= 3; }

#endif
