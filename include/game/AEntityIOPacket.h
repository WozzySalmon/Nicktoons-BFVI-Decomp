#ifndef GAME_AENTITYIOPACKET_H
#define GAME_AENTITYIOPACKET_H

#include "toshi/Defines.h"

// What entities tell each other: a kind of message and its data.
struct AEntityIOPacket {
    enum Message {
        MESSAGE_Trigger = 1,       // from a trigger, a lever or a switch
        MESSAGE_Use = 2,           // a player uses it
        MESSAGE_Touched = 3,       // something touches it (AEntityTouch)
        MESSAGE_Touch = 4,         // it touches something (AEntityTouch)
        MESSAGE_PlayerAttack = 5,  // AAttackMessage
        MESSAGE_EnemyAttack = 6,   // AAttackMessage
        MESSAGE_PropAttack = 7,  // of a projectile, a shell or an explosion (AAttackMessage)
        MESSAGE_EventStarted = 8,  // its event of the level (AGameEventManager)
        MESSAGE_EventDone = 9,
        MESSAGE_Reset = 10,        // its event isn't done, or a round starts again
        MESSAGE_TurnOff = 11,
        MESSAGE_Open = 12,
        MESSAGE_Close = 13,
        MESSAGE_Kill = 14,
        MESSAGE_Bounce = 15,       // from a mat
        MESSAGE_TurnOn = 16,
        MESSAGE_WalkZone = 17,     // where it can't run
        MESSAGE_NoJumpZone = 18,
        MESSAGE_PullLever = 19,    // with where to stand
        MESSAGE_Catapult = 20,     // APropCatapult::UseData
        MESSAGE_Collect = 21,      // a pickup (APickup::CollectData)
        MESSAGE_EnemyTimedOut = 22,
        MESSAGE_PickedUp = 23,     // a shell
        MESSAGE_Throw = 24,        // APickupableComponent::ThrowData
        MESSAGE_Drop = 25,         // APickupableComponent::ThrowData
        MESSAGE_Wind = 26,
        MESSAGE_Quicksand = 27,
        MESSAGE_StartTurret = 28,  // Bob becomes a turret (ATurretBobStart)
        MESSAGE_ThrowTurret = 29,
        MESSAGE_EndTurret = 30,
        MESSAGE_Unbalance = 31,    // a platform that makes players wave their arms
        MESSAGE_TrapAttack = 32,   // ASimpleAttackMessage
        MESSAGE_Hint = 33,         // a hint for the AI
        MESSAGE_FoundDecoration = 34
    };

    AEntityIOPacket() {}
    AEntityIOPacket(TINT a_iMessage) { m_iMessage = a_iMessage; }
    // An initialiser list: with assignments the loops that send packets move
    // the kind out in the wrong order (ASavageCabbageTentacle).
    AEntityIOPacket(TINT a_iMessage, void *a_pData) : m_iMessage(a_iMessage), m_pData(a_pData) {}

    // The packets without data, by their kind (game/AEntityPackets.cpp).
    static AEntityIOPacket ms_oTrigger;
    static AEntityIOPacket ms_oUse;
    static AEntityIOPacket ms_oTouched;
    static AEntityIOPacket ms_oPropAttack;
    static AEntityIOPacket ms_oTurnOff;
    static AEntityIOPacket ms_oOpen;
    static AEntityIOPacket ms_oClose;
    static AEntityIOPacket ms_oKill;

    TINT m_iMessage;
    void *m_pData;
};

#endif
