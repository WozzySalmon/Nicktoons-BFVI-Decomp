#ifndef GAME_TUNK7F0DDC88BASE_H
#define GAME_TUNK7F0DDC88BASE_H

#include "game/TUnkRootData.h"

class ASandGrunt;
class TScheduleEntry;

class TUnk7F0DDC88Base : public TUnkRootData {
public:
    ASandGrunt *Unk7F0D41BC() const __asm__("fn_7F0D41BC");
    TFLOAT Unk7F0D41C4() const __asm__("fn_7F0D41C4");
    TScheduleEntry *Unk7F0D429C(TINT a_iId) __asm__("fn_7F0D429C");
    void Unk7F161A28() __asm__("CancelPathBuildJob__11AAISchedule");
    TUnk7F0DDC88Base();
    virtual ~TUnk7F0DDC88Base();
};

#endif
