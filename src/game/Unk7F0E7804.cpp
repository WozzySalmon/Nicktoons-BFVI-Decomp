// Unit 0x7F0E7804-0x7F0E7890: ADamnBird's schedules, only AEnemySchedule's.
#include <new>
#include "game/AEnemySchedule.h"

class TUnk7F0E7804 : public AEnemySchedule {
public:
    TUnk7F0E7804(ABaseEntity *a_pEntity) __asm__("fn_7F0E7804");
    virtual ~TUnk7F0E7804();
    virtual TScheduleEntry *TranslateSchedule(TINT a_eSchedule) __asm__("Unk7F0E7870__12TUnk7F0E7804i");
};

TUnk7F0E7804::TUnk7F0E7804(ABaseEntity *a_pEntity)
    : AEnemySchedule(a_pEntity)
{
}

TUnk7F0E7804::~TUnk7F0E7804() {}

TScheduleEntry *TUnk7F0E7804::TranslateSchedule(TINT a_eSchedule) { return AEnemySchedule::TranslateSchedule(a_eSchedule); }

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT TUnk7F0E7804_Stripped()
{
    return -1.0f;
}
