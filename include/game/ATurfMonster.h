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
// game/Unk7F0DDD48.cpp.
class ATurfMonster : public APropPlatform {
    TDECLARE_CLASS();

public:
    ATurfMonster();
    virtual ~ATurfMonster();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime);
    virtual void Unk7F0C27F0(TINT a_iLOD);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);

    // Hits what touches it, except what stands on top of it.
    void HitEntities();

    ATurfMonsterData *GetData() const TSTRIPPED;

    TINT m_iPlatformNode; // 0x240
};

inline ATurfMonsterData *ATurfMonster::GetData() const { return (ATurfMonsterData *)GetTypeData(); }

#endif
