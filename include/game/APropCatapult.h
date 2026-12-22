#ifndef GAME_APROPCATAPULT_H
#define GAME_APROPCATAPULT_H

#include "toshi/Defines.h"
#include "toshi/TObject.h"

struct APropCatapultHolder;

class APropCatapult {
    TDECLARE_CLASS();

public:
    APropCatapult() __asm__("fn_7F11C8F8");

    TUINT8 m_aUnk00[0x78];
    APropCatapultHolder *m_pUnk78;
    TUINT8 m_aUnk7C[0x36c - 0x7c];

    TBOOL Unk7F11E844();
    TFLOAT Unk7F11E84C();
    TFLOAT Unk7F11E85C();
    TFLOAT Unk7F11E86C();
    TFLOAT Unk7F11E87C();
    TFLOAT Unk7F11E88C();
    TFLOAT Unk7F11E89C();
    TFLOAT Unk7F11E8AC();
    const TCHAR *Unk7F11E8DC();
};

#endif
