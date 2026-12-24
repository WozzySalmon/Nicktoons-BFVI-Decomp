#ifndef GAME_AVOLCANICGRUNTMISSILE_H
#define GAME_AVOLCANICGRUNTMISSILE_H

#include "game/ASandGruntMissile.h"

struct AVolcanicGruntMissileData;

// A volcanic grunt that throws projectiles (0x230 bytes). Code in game/AVolcanicGruntMissile.cpp.
class AVolcanicGruntMissile : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    AVolcanicGruntMissile();
    virtual ~AVolcanicGruntMissile();

    virtual void Create();
    virtual void OnDataLoad();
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

    AVolcanicGruntMissileData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMissileData *AVolcanicGruntMissile::GetData() const { return (AVolcanicGruntMissileData *)GetTypeData(); }

#endif
