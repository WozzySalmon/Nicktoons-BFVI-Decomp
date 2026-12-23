#ifndef GAME_APROPSTAMPER2_H
#define GAME_APROPSTAMPER2_H

#include "game/AProp.h"
#include "toshi/TVector4.h"

// A stamper: it moves to one side and back again, and hurts what it hits (0x1D0
// bytes). Code in game/Unk7F131AFC.cpp.
class APropStamper2 : public AProp {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_Stamp,
        STATE_Hold,
        STATE_Return,
        STATE_Wait,
        STATE_Stopped
    };

    APropStamper2() __asm__("fn_7F131B6C");
    virtual ~APropStamper2();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F132134");
    virtual void OnLODChanging(TINT a_iLOD) __asm__("fn_7F132E40");
    virtual void PostCreate() __asm__("fn_7F131E9C");
    virtual void ProcessParams(AEntityParams *a_pParams);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1325E8");

private:
    void HitEntities() __asm__("fn_7F132640");
    void UpdateSound() __asm__("fn_7F132E98");
    void PlaySound(TINT a_iSound) __asm__("fn_7F132EE8");
    void SetSoundEnabled(TBOOL a_bEnabled) __asm__("fn_7F132F74");
    void StopSound() __asm__("fn_7F132FB8");
    void Unk7F133000() __asm__("fn_7F133000");

public:
    TINT m_iState;          // 0x140
    TBOOL m_bVertical;      // 0x144
    TFLOAT m_fTimer;        // 0x148: of its state
    TFLOAT m_fInitDelay;    // 0x14C: -1: it waits for a packet
    TFLOAT m_fGapDelay;     // 0x150
    TINT m_iDamage;         // 0x154
    TINT m_iRecoil;         // 0x158
    TBOOL m_bStampOnce;     // 0x15C
    TBOOL m_bHasStamped;    // 0x160: never set
    TFLOAT m_fUnk164;       // 0x164
    TVector4 m_vStart;      // 0x170
    TVector4 m_vEnd;        // 0x180
    TFLOAT m_fStampTime;    // 0x190
    TFLOAT m_fReturnTime;   // 0x194
    TFLOAT m_fHoldDelay;    // 0x198
    TFLOAT m_fDistance;     // 0x19C
    TVector4 m_vMove;       // 0x1A0: in this frame
    TBOOL m_bCauseDamage;   // 0x1B0
    TBOOL m_bSoundEnabled;  // 0x1B4
    TBOOL m_bStampDown;     // 0x1B8
    TBOOL m_bUseCollision;  // 0x1BC
    TBOOL m_bTwoWayKnock;   // 0x1C0: it also hurts on its way back
    TINT m_iSound;          // 0x1C4: the one that plays, or -1
    TINT m_iSoundIn;        // 0x1C8
    TINT m_iSoundOut;       // 0x1CC
};

#endif
