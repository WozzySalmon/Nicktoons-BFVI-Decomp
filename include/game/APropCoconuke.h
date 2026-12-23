#ifndef GAME_APROPCOCONUKE_H
#define GAME_APROPCOCONUKE_H

#include "toshi/TVector4.h"
#include "game/AProp.h"
#include "game/AFXCompositionInstance.h"

class TUnk7F07A63C;
class TUnk7F11B5E0;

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

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL Unk7F0C2990() { return TTRUE; }
    virtual TFLOAT Unk7F0C29A0() { return m_fUnk68 + 0.3f; }

    void Unk7F138CD8();
    void Unk7F138DA4(const TVector4 &a_rcPosition);
    void Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime);
    void Unk7F138F9C(TBOOL a_bShow);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_eState;              // 0x140
    TBOOL m_bHasEffect;         // 0x144
    TBOOL m_bActive;            // 0x148
    TUINT8 m_aUnk14C[0x4];
    TVector4 m_vVelocity;       // 0x150
    TINT m_iDamage;             // 0x160
    TINT m_iRecoil;             // 0x164
    TFLOAT m_fDamageRadius;     // 0x168
    TUnk7F11B5E0 *m_pExplosion; // 0x16C
    TFLOAT m_fGroundY;          // 0x170
    TINT m_iSoundID;            // 0x174
    TUINT8 m_aUnk178[0x8];
    AFXCompositionInstance m_oEffect;     // 0x180
    TUnk7F07A63C *m_pUnk250;    // 0x250
    TUINT8 m_aUnk254[0xC];
};

#endif
