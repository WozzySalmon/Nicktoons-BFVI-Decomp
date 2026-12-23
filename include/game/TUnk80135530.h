#ifndef GAME_TUNK80135530_H
#define GAME_TUNK80135530_H

#include "toshi/Defines.h"

class ABaseEntity;
class TUnkEffect;
class TVector4;

// An entity that a search found, and how far away it is.
struct TUnk7F0C4B38Result {
    ABaseEntity *m_pEntity;
    TFLOAT m_fDistance;
};

// The object at lbl_80135530: the level's entities.
class TUnk80135530 {
public:
    // The entities within a_fRadius of a_rcPosition.
    TUnk7F0C4B38Result *Unk7F0C6D70(const TVector4 &a_rcPosition, TUINT32 *a_puiCount, TFLOAT a_fRadius, void *a_pFilter,
                                    TINT a_iUnk1, TINT a_iMax, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0C6D70");
};

extern TUnk80135530 *lbl_80135530 __asm__("lbl_80135530");

#endif
