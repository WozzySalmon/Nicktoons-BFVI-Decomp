#ifndef GAME_APROPTRIGGER_H
#define GAME_APROPTRIGGER_H

#include "game/AInvisibleEntity.h"
#include "game/TUnk7F0CB7D4.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TObject.h"

struct AEntityIOPacket;

// These are in game/Unk7F1208D4.cpp.
template <> void T2DynamicVector<const TClass *>::Clear();
template <> TBOOL T2DynamicVector<const TClass *>::IsEmpty() const;
template <> TINT T2DynamicVector<const TClass *>::Size() const;

// An invisible box that sends a packet to the entities linked to it when
// something touches it (0x130 bytes). Named after OpenToshi's.
class APropTrigger : public AInvisibleEntity, public TUnk7F0CB7D4 {
    TDECLARE_CLASS();

public:
    APropTrigger() __asm__("fn_7F128B40");
    virtual ~APropTrigger();

    virtual void Unk7F0C210C(TFLOAT a_fDelta);
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F128C84");
    virtual void Unk7F0C27F4() __asm__("fn_7F128DB4");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1290CC");
    virtual TINT Unk7F0CBD18() __asm__("fn_7F129420");
    virtual TBOOL CanObjectTrigger(TObject *a_pObject) __asm__("fn_7F129278");
    // Tells the linked entities, and marks the path points.
    virtual void Trigger() __asm__("fn_7F128DD8");
    // The opposite.
    virtual void Untrigger() __asm__("fn_7F128EF8");

    // The packet that it sends, by the number in the level's data.
    void SetMessageID(TINT a_iMessageID) __asm__("fn_7F128D6C");
    void Trigger(TINT a_iMessage) __asm__("fn_7F128E28");
    void ToggleWaypoints() __asm__("fn_7F128E68");
    void StartDelay(TFLOAT a_fDelay) __asm__("fn_7F129084");
    void StartDelay(TINT a_iMessage, TFLOAT a_fDelay) __asm__("fn_7F1290A8");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    // A point of a path that it marks.
    struct Waypoint {
        TINT m_iPath;
        TINT m_iPoint;
        TBOOL m_bToggled;
    };

    TBOOL m_bDelayed;                          // 0xB0
    TBOOL m_bTriggered;                        // 0xB4
    TBOOL m_bTriggerOnce;                      // 0xB8
    TFLOAT m_fDelay;                           // 0xBC
    TFLOAT m_fTimer;                           // 0xC0
    T2DynamicVector<const TClass *> m_oClasses; // 0xC4: what can set it off; empty: anything
    ABaseEntity *m_pTriggeredBy;               // 0xDC
    Waypoint m_aWaypoints[5];                  // 0xE0
    TINT m_iNumWaypoints;                      // 0x11C
    TINT m_iMessage;                           // 0x120
    TINT m_iDelayedMessage;                    // 0x124
};

inline TINT APropTrigger::Unk7F0CBD18() { return m_iMessage; }

#endif
