#ifndef GAME_AOOZESANDGRUNT_H
#define GAME_AOOZESANDGRUNT_H

#include "game/ASandGruntMissile.h"

struct AOozeSandGruntData;

// A sand grunt that throws ooze (0x230 bytes). Code in game/Unk7F0E7CCC.cpp.
class AOozeSandGrunt : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    virtual ~AOozeSandGrunt() {}

    virtual void Unk7F0C211C();
    virtual void Unk7F0C27F8();
    virtual const TCHAR *GetModelName();
    virtual TFLOAT GetVisualRange();
    virtual TFLOAT GetWalkSpeed();
    virtual TFLOAT GetRunSpeed();
    virtual TINT GetMaxLife();
    virtual void CreateBehaviour();
    virtual void CreateSchedule();
    virtual TFLOAT GetRecoilFactor();
    virtual TINT GetSquad();
    virtual TINT GetMaxTasks();
    virtual TFLOAT GetLeaderRange();
    virtual TFLOAT GetWidthScale();
    virtual TINT GetProjectileType();
    virtual void SetupProjectile();

    AOozeSandGruntData *GetData() const TSTRIPPED;
};

inline AOozeSandGruntData *AOozeSandGrunt::GetData() const { return (AOozeSandGruntData *)GetTypeData(); }

#endif
