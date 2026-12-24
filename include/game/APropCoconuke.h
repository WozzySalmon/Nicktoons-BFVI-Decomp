#ifndef GAME_APROPCOCONUKE_H
#define GAME_APROPCOCONUKE_H

#include "toshi/TVector4.h"
#include "game/AProp.h"
#include "game/AFXCompositionInstance.h"

class TUnk7F07A048;
class APickupableComponent;

// A coconut that explodes; an APropCoconukeTree throws it.
class APropCoconuke : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState
    enum {
        State_Idle = 0,
        State_Triggered = 1,
        State_Exploding = 2,
        State_Falling = 3
    };

    APropCoconuke();
    virtual ~APropCoconuke();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL IsInteractable() { return TTRUE; }
    virtual TFLOAT GetInteractionRadius() { return m_fUnk68 + 0.3f; }

    void Unk7F138CD8();
    void Unk7F138DA4(const TVector4 &a_rcPosition);
    void Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime);
    void Unk7F138F9C(TBOOL a_bShow);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_eState;              // 0x140
    TBOOL m_bHasEffect;         // 0x144
    TBOOL m_bActive;            // 0x148
    TVector4 m_vVelocity;       // 0x150
    TINT m_iDamage;             // 0x160
    TINT m_iRecoil;             // 0x164
    TFLOAT m_fDamageRadius;     // 0x168
    APickupableComponent *m_pPickupable; // 0x16C
    TFLOAT m_fGroundY;          // 0x170
    TINT m_iSoundID;            // 0x174
    AFXCompositionInstance m_oEffect;     // 0x180
    TUnk7F07A048 *m_pUnk250;    // 0x250
};

#endif
