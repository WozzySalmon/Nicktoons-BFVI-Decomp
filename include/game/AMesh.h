#ifndef GAME_AMESH_H
#define GAME_AMESH_H

#include "toshi/TMesh.h"

class AUVAnimation;
class TMaterialLibrary;

// A mesh of the game's shaders with animated texture coordinates (0x18
// bytes). Code in game/AMesh.cpp.
class AMesh : public TMesh {
    TDECLARE_CLASS();

public:
    AMesh();
    virtual ~AMesh();

    TMaterialLibrary *m_pLibrary; // 0x10: the settings of its material
    AUVAnimation *m_pAnimation;   // 0x14: or TNULL
};

#endif
