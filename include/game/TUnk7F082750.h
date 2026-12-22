#ifndef GAME_TUNK7F082750_H
#define GAME_TUNK7F082750_H

#include "toshi/Defines.h"

class TObject;
class TUnk7F081F48;

class TUnk7F082750 {
public:
    TUnk7F082750(TObject *a_pOwner, TINT a_iUnk, TINT a_iFlags) __asm__("fn_7F082750");
    void Unk7F085BA8(TFLOAT a_fValue) __asm__("Unk7F085BA8__12TUnk7F082750f");

    TUINT8 m_aUnk00[0x80];
    TUINT32 m_uiFlags80;
    TUnk7F081F48 *m_pUnk84;
    TUINT8 m_aUnk88[0x04];
    TINT m_iUnk8C;
    TUINT8 m_aUnk90[0x40];
};

#endif
