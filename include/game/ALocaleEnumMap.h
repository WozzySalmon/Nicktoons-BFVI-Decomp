#ifndef GAME_ALOCALEENUMMAP_H
#define GAME_ALOCALEENUMMAP_H

#include "toshi/Defines.h"

class TTRB;

// The names of the texts ("data/locale/enumMap.trb", 0xC bytes; Unite's
// TUnk80195F28), in the order of the locale files' texts. Code in
// game/ALocaleEnumMap.cpp.
class ALocaleEnumMap {
public:
    struct Names {
        TINT m_iCount;           // 0x0
        const TCHAR **m_ppNames; // 0x4
    };

    ALocaleEnumMap(const TCHAR *a_szPath);
    ~ALocaleEnumMap();

    // The number of a text by its name, or -1.
    TINT GetStringID(const TCHAR *a_szName);

    static ALocaleEnumMap *ms_pSingleton __asm__("lbl_801352C0");

    void *m_pUnk00;  // 0x0
    Names *m_pNames; // 0x4
    TTRB *m_pTRB;    // 0x8
};

#endif
