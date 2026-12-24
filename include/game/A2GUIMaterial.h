#ifndef GAME_A2GUIMATERIAL_H
#define GAME_A2GUIMATERIAL_H

#include "toshi/TMaterial.h"

// The material of the GUI's pictures (0x50 bytes). Code in
// game/A2GUIMaterial.cpp.
class A2GUIMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    A2GUIMaterial();
    virtual ~A2GUIMaterial();
    virtual void SetBlendMode(TINT a_eBlendMode) { m_eBlendMode = a_eBlendMode; }

    TINT m_eBlendMode; // 0x4C
};

#endif
