#ifndef GAME_AENEMYTYPEDATA_H
#define GAME_AENEMYTYPEDATA_H

#include "toshi/TVector4.h"

// What the data file of every enemy type begins with. The enemies' own values
// come after it.
struct AEnemyTypeData {
    const TCHAR *m_szName; // 0x0: the type's name, like "AInsectGuard"; not read
    const TCHAR *m_szModelName;     // 0x04
    TINT m_iMaxLife;                // 0x08
    const TVector4 *m_pvHalfSize;   // 0x0C
    TFLOAT m_fVisualRange;          // 0x10
    TFLOAT m_fWalkSpeed;            // 0x14
    TFLOAT m_fRunSpeed;             // 0x18
    TFLOAT m_fRecoilFactor;         // 0x1C
    TINT m_iMaxTasks;               // 0x20
    TFLOAT m_fLOSMemoryTime;    // 0x24: how long it remembers whom it saw
    TFLOAT m_fAttackedTimeOut;  // 0x28
    TFLOAT m_fBeenAttackedTime; // 0x2C
    TFLOAT m_fGotoAttackTimeLimit;  // 0x30
    TFLOAT m_fGotoAttackTimeUpdate; // 0x34
    TFLOAT m_fFaceEnemyTime;    // 0x38: not read; it is between the same members in ACrustyArmouredData
    TFLOAT m_fLeaderRange;          // 0x3C
    TINT m_iSelectEnemyType;    // 0x40
    TINT m_iMaxMobSquadSize;    // 0x44
    TFLOAT m_fWidthScale;           // 0x48
    TINT m_iMobBehaviourType;   // 0x4C
    TFLOAT m_afThreat[6];       // 0x50
    TINT m_iIdleType;           // 0x68
    TINT m_iAttackType;         // 0x6C
    TINT m_iAttackedType;       // 0x70
    TFLOAT m_fFidgetFreq;       // 0x74
    TINT m_iAttackDamage;       // 0x78
    TINT m_iAttackRecoil;       // 0x7C
};

#endif
