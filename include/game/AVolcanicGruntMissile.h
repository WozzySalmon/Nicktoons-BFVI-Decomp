#ifndef GAME_AVOLCANICGRUNTMISSILE_H
#define GAME_AVOLCANICGRUNTMISSILE_H

#include "game/ASandGruntMissile.h"

struct AVolcanicGruntMissileData;

// A volcanic grunt that throws projectiles (0x230 bytes). Code in game/Unk7F0E0EC8.cpp.
class AVolcanicGruntMissile : public ASandGruntMissile {
    TDECLARE_CLASS();

public:
    AVolcanicGruntMissile();
    virtual ~AVolcanicGruntMissile();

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

    AVolcanicGruntMissileData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMissileData *AVolcanicGruntMissile::GetData() const { return (AVolcanicGruntMissileData *)GetTypeData(); }

#endif
