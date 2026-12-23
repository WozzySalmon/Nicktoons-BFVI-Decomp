#ifndef GAME_AVOLCANICGRUNTMELEE_H
#define GAME_AVOLCANICGRUNTMELEE_H

#include "game/ASandGruntMelee.h"

struct AVolcanicGruntMeleeData;

// A volcanic grunt that hits with its big fists (0x230 bytes). Code in game/Unk7F0E0678.cpp.
class AVolcanicGruntMelee : public ASandGruntMelee {
    TDECLARE_CLASS();

public:
    AVolcanicGruntMelee();
    virtual ~AVolcanicGruntMelee();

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
    virtual void HitMelee();

    AVolcanicGruntMeleeData *GetData() const TSTRIPPED;
};

inline AVolcanicGruntMeleeData *AVolcanicGruntMelee::GetData() const { return (AVolcanicGruntMeleeData *)GetTypeData(); }

#endif
