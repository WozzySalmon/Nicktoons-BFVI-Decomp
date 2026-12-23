#ifndef GAME_AENEMYTYPEDATA_H
#define GAME_AENEMYTYPEDATA_H

#include "toshi/Defines.h"

// What the data file of every enemy type begins with. The enemies' own values
// come after it.
struct AEnemyTypeData {
    TUINT8 m_aUnk00[0x24];
    TFLOAT m_fLOSMemoryTime;    // 0x24: how long it remembers whom it saw
    TFLOAT m_fAttackedTimeOut;  // 0x28
    TFLOAT m_fBeenAttackedTime; // 0x2C
    TFLOAT m_fGotoAttackTimeLimit;  // 0x30
    TFLOAT m_fGotoAttackTimeUpdate; // 0x34
    TUINT8 m_aUnk38[0x8];
    TINT m_iSelectEnemyType;    // 0x40
    TINT m_iMaxMobSquadSize;    // 0x44
    TUINT8 m_aUnk48[0x4];
    TINT m_iMobBehaviourType;   // 0x4C
    TFLOAT m_afThreat[6];       // 0x50
    TINT m_iIdleType;           // 0x68
    TINT m_iAttackType;         // 0x6C
    TINT m_iAttackedType;       // 0x70
    TUINT8 m_aUnk74[0xC];
};

#endif
