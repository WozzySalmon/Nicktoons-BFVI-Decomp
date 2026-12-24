#ifndef GAME_AVOLCANICGRUNTMELEE_H
#define GAME_AVOLCANICGRUNTMELEE_H

#include "game/ASandGruntMelee.h"

struct AVolcanicGruntMeleeData;

// A volcanic grunt that hits with its big fists (0x230 bytes). Code in game/AVolcanicGruntMelee.cpp.
class AVolcanicGruntMelee : public ASandGruntMelee {
    TDECLARE_CLASS();

public:
    AVolcanicGruntMelee();
    virtual ~AVolcanicGruntMelee();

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
    virtual void HitMelee();

    AVolcanicGruntMeleeData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMeleeData *AVolcanicGruntMelee::GetData() const { return (AVolcanicGruntMeleeData *)GetTypeData(); }

#endif
