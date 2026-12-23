#ifndef GAME_TUNK80135530_H
#define GAME_TUNK80135530_H

#include "toshi/Defines.h"

class ABaseEntity;
class TUnk7F082750;
class TVector4;

// An entity that a search found, and how far away it is.
struct TUnk7F0C4B38Result {
    ABaseEntity *m_pEntity;
    TFLOAT m_fDistance;
};

inline TUnk7F0C4B38Result &TUnk7F0C4B38ResultAt(TUnk7F0C4B38Result *a_pResults, TUINT32 a_uiIndex)
{
    return *(TUnk7F0C4B38Result *)(a_uiIndex * sizeof(TUnk7F0C4B38Result) + (TUINT)a_pResults);
}

// The object at lbl_80135530: the level's entities.
class TUnk80135530 {
public:
    void Unk7F0C6964(ABaseEntity *a_pEntity) __asm__("fn_7F0C6964");
    void Unk7F0C6A88(ABaseEntity *a_pEntity, TINT a_iUnk) __asm__("fn_7F0C6A88");
    // The entities within a_fRadius of a_rcPosition.
    TUnk7F0C4B38Result *Unk7F0C6D70(const TVector4 &a_rcPosition, TFLOAT a_fRadius, TUINT32 *a_puiCount, void *a_pFilter,
                                    TINT a_iUnk1, TINT a_iMax, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0C6D70");
};

extern TUnk80135530 *lbl_80135530 __asm__("lbl_80135530");

#endif
