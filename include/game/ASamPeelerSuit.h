#ifndef GAME_ASAMPEELERSUIT_H
#define GAME_ASAMPEELERSUIT_H

#include "game/ASam.h"

// Sam in her peeler suit (0x510 bytes). Code in game/Unk7F11A78C.cpp.
class ASamPeelerSuit : public ASam {
public:
    ASam *m_pSam; // 0x500
};

#endif
