#ifndef GAME_AOOZETURFGRUNT_H
#define GAME_AOOZETURFGRUNT_H

#include "game/ATurfGruntMelee.h"

struct AOozeTurfGruntData;

// A turf grunt that hits the ground, which makes a line of ooze eruptions
// (0x210 bytes). Code in game/Unk7F0E84A0.cpp.
class AOozeTurfGrunt : public ATurfGruntMelee {
    TDECLARE_CLASS();

public:
    virtual ~AOozeTurfGrunt() {}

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
    virtual void Attack();

    AOozeTurfGruntData *GetData() const TSTRIPPED;
};

inline AOozeTurfGruntData *AOozeTurfGrunt::GetData() const { return (AOozeTurfGruntData *)GetTypeData(); }

#endif
