#ifndef GAME_AENEMYSCHEDULESTANDIN_H
#define GAME_AENEMYSCHEDULESTANDIN_H

#include "game/TUnkRootData.h"

class ASandGrunt;
class TScheduleEntry;

// A stand-in for game/AEnemySchedule.h, for the enemies whose schedules still
// have placeholder virtual functions. Use the real one in new code.
class AEnemySchedule : public TUnkRootData {
public:
    ASandGrunt *Unk7F0D41BC() const __asm__("fn_7F0D41BC");
    TFLOAT Unk7F0D41C4() const __asm__("fn_7F0D41C4");
    TScheduleEntry *Unk7F0D429C(TINT a_iId) __asm__("fn_7F0D429C");
    void Unk7F161A28() __asm__("CancelPathBuildJob__11AAISchedule");
    AEnemySchedule() __asm__("__14AEnemyScheduleP11ABaseEntity");
    virtual ~AEnemySchedule();
};

#endif
