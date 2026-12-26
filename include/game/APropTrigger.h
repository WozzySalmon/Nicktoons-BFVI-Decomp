#ifndef GAME_APROPTRIGGER_H
#define GAME_APROPTRIGGER_H

#include "game/AInvisibleEntity.h"
#include "game/ATriggerUtil.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TObject.h"

struct AEntityIOPacket;

// An invisible box that sends a packet to the entities linked to it when
// something touches it (0x130 bytes). Named after OpenToshi's.
class APropTrigger : public AInvisibleEntity, public ATriggerUtil {
    TDECLARE_CLASS();

public:
    // SetMessageID
    enum {
        MESSAGEID_Trigger,
        MESSAGEID_TurnOff,
        MESSAGEID_TurnOn
    };

    APropTrigger();
    virtual ~APropTrigger();

    virtual void Tick(TFLOAT a_fDelta);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT GetMessageToSend();
    virtual TBOOL CanObjectTrigger(TObject *a_pObject);
    // Tells the linked entities, and marks the path points.
    virtual void Trigger();
    // The opposite.
    virtual void Untrigger();

    // The packet that it sends, by the number in the level's data.
    void SetMessageID(TINT a_iMessageID);
    void Trigger(TINT a_iMessage);
    void ToggleWaypoints();
    void StartDelay(TFLOAT a_fDelay);
    void StartDelay(TINT a_iMessage, TFLOAT a_fDelay);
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

inline TINT APropTrigger::GetMessageToSend() { return m_iMessage; }

#endif
