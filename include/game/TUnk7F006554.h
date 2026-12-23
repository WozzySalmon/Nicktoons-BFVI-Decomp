#ifndef GAME_TUNK7F006554_H
#define GAME_TUNK7F006554_H

#include "toshi/Defines.h"

// The name of a file to load (8 bytes; it frees the name), and whether its
// loading has begun. Code in game/Unk7F006554.cpp.
class TUnk7F006554 {
public:
    TUnk7F006554();
    ~TUnk7F006554();

    TCHAR *m_szName;  // 0x0
    TBOOL m_bLoading; // 0x4
};

#endif
