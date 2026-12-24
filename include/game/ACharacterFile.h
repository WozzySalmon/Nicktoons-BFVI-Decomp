#ifndef GAME_ACHARACTERFILE_H
#define GAME_ACHARACTERFILE_H

#include "toshi/Defines.h"

// The name of a file to load (8 bytes; it frees the name), and whether its
// loading has begun. Code in game/ACharacterFile.cpp.
class ACharacterFile {
public:
    ACharacterFile();
    ~ACharacterFile();

    TCHAR *m_szName;  // 0x0
    TBOOL m_bLoading; // 0x4
};

#endif
