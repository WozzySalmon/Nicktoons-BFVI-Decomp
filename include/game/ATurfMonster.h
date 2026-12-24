#ifndef GAME_ATURFMONSTER_H
#define GAME_ATURFMONSTER_H

#include "game/APropPlatform.h"

// The data of the ATurfMonster.
struct ATurfMonsterData {
    TUINT8 m_aUnk00[0x4];
    const TVector4 *m_pvHalfSize; // 0x04
    TUINT8 m_aUnk08[0x4];
    TFLOAT m_fHitRadius;          // 0x0C
    TINT m_iDamage;               // 0x10
    TINT m_iRecoil;               // 0x14
};

// The big monster that the players stand on (0x250 bytes). Code in
// game/ATurfMonster.cpp.
class ATurfMonster : public APropPlatform {
    TDECLARE_CLASS();

public:
    ATurfMonster();
    virtual ~ATurfMonster();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void PostCreate();
    virtual void OnDataLoad();
    virtual void ProcessParams(AEntityParams *a_pProperties);

    // Hits what touches it, except what stands on top of it.
    void HitEntities();

    ATurfMonsterData *GetData() const TSTRIPPED;

    TINT m_iPlatformNode; // 0x240
};

inline ATurfMonsterData *ATurfMonster::GetData() const { return (ATurfMonsterData *)GetTypeData(); }

#endif
