// Unit 0x7F0E7804-0x7F0E7890: a schedule of the ADamnBird.
#include <new>
#include "toshi/TObject.h"
#include "game/ABaseEntity.h"

class TUnk7F0E7804 {
public:
    TINT Unk7F0E7870(TINT a_iIndex);
};

TINT fn_7F0D429C(void *a_pSelf, TINT a_iIndex) __asm__("fn_7F0D429C");

TINT TUnk7F0E7804::Unk7F0E7870(TINT a_iIndex)
{
    return fn_7F0D429C(this, a_iIndex);
}
