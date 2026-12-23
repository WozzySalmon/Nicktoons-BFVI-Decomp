#ifndef GAME_TUNK7F087668_H
#define GAME_TUNK7F087668_H

#include "toshi/Defines.h"

class TTRB;

// The names of the texts (0xC bytes). Code in game/Unk7F086C1C.cpp.
class TUnk7F087668 {
public:
    TUnk7F087668(const TCHAR *a_szPath);

    // The number of a text by its name.
    TINT GetStringID(const TCHAR *a_szName) __asm__("fn_7F087758");

    void *m_pUnk00;
    void *m_pLocaleStrings;
    TTRB *m_pTRB;
};

extern TUnk7F087668 *lbl_801352C0;

#endif
