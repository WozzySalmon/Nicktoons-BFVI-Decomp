#ifndef GAME_ATURFGRUNT_H
#define GAME_ATURFGRUNT_H

#include "game/AEnemyStandIn.h"

// A grunt enemy (abstract base of ATurfGruntMelee); its code is in
// game/Unk7F0DCEC8.cpp.
class ATurfGrunt : public AEnemy {
    TDECLARE_CLASS();

public:
    ATurfGrunt();
    virtual ~ATurfGrunt();

    virtual void Unk7F0DD190(TINT a_iUnk);
    virtual void Unk7F0DD0F4(TINT a_iUnk);
    virtual void Unk7F0DD050(TINT a_iUnk);
    virtual void Unk7F0DD0A8();
    virtual void Unk7F0DCF60(TINT a_iUnk, TBOOL a_bUnk);
    virtual TBOOL Unk7F0DD01C();
    virtual void Unk7F0DD1C4();
    virtual TBOOL Unk7F0DD1E8();
    virtual void Unk7F0DD208();
    virtual TBOOL Unk7F0DD2C4();

    TINT m_iUnk1F0;        // 0x1F0
    TUINT8 m_aUnk1F4[0xc]; // 0x1F4..0x1FF
};

#endif
