#ifndef GAME_ASHAKERCOMPONENT_H
#define GAME_ASHAKERCOMPONENT_H

#include "game/AEntityComponent.h"
#include "toshi/TVector4.h"

class TTRB;

// Shakes its entity when it is hit (OpenToshi's), 0x44 bytes. Code in
// game/Unk7F11C058.cpp.
class AShakerComponent : public AEntityComponent {
public:
    enum {
        NUM_SWINGS = 3,
        NUM_BOUNCES = 3
    };

    // The global data (data/entities/GlobalData/AShakerComponentData.trb).
    struct Data {
        TUINT8 m_aUnk00[0x4];
        TFLOAT m_fSwingSpeed;  // 0x4
        TFLOAT m_fSwingAngle;  // 0x8: of the first swing, in degrees
        TFLOAT m_fSwingDamp;   // 0xC: the next one is this much of it
        TFLOAT m_fBounceSize;  // 0x10
        TFLOAT m_fBounceSpeed; // 0x14
    };

    struct Swing {
        TINT m_iDirection;
        TFLOAT m_fAngle;
    };

    AShakerComponent(ABaseEntity *a_pEntity) __asm__("fn_7F11C058");
    virtual ~AShakerComponent();
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F11C548"); // OpenToshi's Tick
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F11C204");

    static void LoadData() __asm__("fn_7F11C0FC");
    static void UnloadData() __asm__("fn_7F11C1B8");

    // Ends the swing and the bounce.
    void Stop();

    // Whether the swings and the bounces are over.
    TBOOL HasFinished() const TSTRIPPED;

private:
    // Whether it still shakes.
    TBOOL IsShaking() const TSTRIPPED;
    // Which axis the direction is closest to: 0 +X, 1 -X, 2 -Z, 3 +Z.
    TINT GetDirection(TVector4 a_vDirection) __asm__("fn_7F11C494");

    static TTRB *sm_pTRB __asm__("lbl_80136980");
    static Data *sm_pData __asm__("lbl_80136984");

public:
    TINT m_iSwing;        // 0x0C: the current swing, -1: none
    TFLOAT m_fAngle;      // 0x10
    TBOOL m_bSwingBack;   // 0x14
    Swing m_aSwings[NUM_SWINGS];   // 0x18
    TFLOAT m_fBounce;     // 0x30
    TFLOAT m_fBounceSize; // 0x34
    TFLOAT m_fBounceBaseY; // 0x38
    TINT m_iBounce;       // 0x3C: the current bounce, -1: none
    TBOOL m_bBounceDown;  // 0x40
};

inline TBOOL AShakerComponent::HasFinished() const { return m_iSwing > 2 && m_iBounce >= 3; }

#endif
