#ifndef GAME_TUNK7F11B5E0_H
#define GAME_TUNK7F11B5E0_H

#include "toshi/TVector4.h"
#include "game/TUnk7F0C4B38.h"

// The explosion an entity owns (0x50 bytes): who set it off, and how it hurts
// what is near (code in game/Unk7F11B5E0.cpp).
class TUnk7F11B5E0 : public TUnk7F0C4B38 {
public:
    // m_iState
    enum {
        State_Idle = 0,
        State_Triggered = 1,
        State_Exploding = 2,
        State_Done = 3
    };

    TUnk7F11B5E0(void *a_pOwner, TFLOAT a_fRadius, TINT a_iDamage, TINT a_iRecoil) __asm__("fn_7F11B5E0");
    virtual ~TUnk7F11B5E0();
    virtual void Unk7F0C4B8C(TFLOAT a_fDeltaTime) __asm__("fn_7F11B9C4");
    virtual void Unk7F0C4B90() __asm__("fn_7F11B7A8");
    virtual void Unk7F0C4B9C(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("fn_7F11B7C4");

    TBOOL IsExploding() const { return m_iState == State_Exploding; }
    TBOOL IsBusy() const { return m_iState == State_Triggered || m_iState == State_Exploding; }

    TINT m_iState;          // 0xC
    void *m_pUnk10;         // 0x10
    TUINT8 m_aUnk14[0xC];
    TVector4 m_vUnk20;      // 0x20
    TUINT8 m_aUnk30[0x10];
    TFLOAT m_fUnk40;        // 0x40
    TINT m_iDamage;         // 0x44
    TINT m_iRecoil;         // 0x48
    TFLOAT m_fRadius;       // 0x4C
};

#endif
