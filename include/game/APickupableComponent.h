#ifndef GAME_APICKUPABLECOMPONENT_H
#define GAME_APICKUPABLECOMPONENT_H

#include "game/AEntityComponent.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector4.h"

class TTRB;

// Makes a prop something that can be picked up and thrown (OpenToshi's; 0x50
// bytes): it then flies and spins until it hits something, and hurts what is
// near. Code in game/Unk7F11B5E0.cpp.
class APickupableComponent : public AEntityComponent {
public:
    // m_iState
    enum STATE {
        STATE_Idle,
        STATE_PickedUp,
        STATE_Thrown,
        STATE_Dropped
    };

    // The global data (data/entities/GlobalData/APickupableComponentData.trb).
    struct Data {
        TFLOAT m_fUnk00;
        TFLOAT m_fGravity;    // 0x4
        TFLOAT m_fThrowSpeed; // 0x8
        TFLOAT m_fThrowAngle; // 0xC: the throw goes up by it
        TFLOAT m_fSpinSpeed;  // 0x10
    };

    // The data of the packets 24 and 25.
    struct ThrowData {
        ThrowData(TBOOL a_bThrow, const TVector4 &a_rcDirection) : m_bThrow(a_bThrow), m_vDirection(a_rcDirection) {}

        TBOOL m_bThrow;      // 0x0: or it is dropped
        TVector4 m_vDirection; // 0x10
    };

    APickupableComponent(ABaseEntity *a_pOwner, TINT a_iDamage, TINT a_iRecoil, TFLOAT a_fRadius) __asm__("fn_7F11B5E0");
    virtual ~APickupableComponent();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F11B9C4");
    virtual void ResetComponent() __asm__("fn_7F11B7A8");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F11B7C4");

    static void LoadData() __asm__("fn_7F11B6B0");
    static void UnloadData() __asm__("fn_7F11B76C");

    TBOOL IsThrown() const TSTRIPPED;
    TBOOL IsInUse() const TSTRIPPED;

private:
    void UpdatePosition(TFLOAT a_fDeltaTime) __asm__("fn_7F11BA60");
    void UpdateOrientation(TFLOAT a_fDeltaTime) __asm__("fn_7F11BD1C");
    void DamageNearbyEntities(TVector4 a_vDirection) __asm__("fn_7F11BDE0");

    static TTRB *sm_pTRB __asm__("lbl_80136978");
    static Data *sm_pData __asm__("lbl_8013697C");

public:
    TINT m_iState;              // 0xC
    ABaseEntity *m_pThrower;    // 0x10: who picked it up
    TVector4 m_vVelocity;       // 0x20
    TQuaternion m_qOrientation; // 0x30
    TFLOAT m_fThrownTime;       // 0x40
    TINT m_iDamage;             // 0x44
    TINT m_iRecoil;             // 0x48
    TFLOAT m_fDamageRadius;     // 0x4C: 0 for no damage
};

inline TBOOL APickupableComponent::IsThrown() const { return m_iState == STATE_Thrown; }
inline TBOOL APickupableComponent::IsInUse() const { return m_iState == STATE_PickedUp || m_iState == STATE_Thrown; }

#endif
