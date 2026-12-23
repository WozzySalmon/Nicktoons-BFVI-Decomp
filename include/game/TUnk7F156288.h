#ifndef GAME_TUNK7F156288_H
#define GAME_TUNK7F156288_H

#include "game/AJobQueue.h"

// The game's job queue, with 64 jobs of its own (0x2420 bytes). Code in
// game/Unk7F15616C.cpp.
class TUnk7F156288 : public AJobQueue {
public:
    TUnk7F156288() __asm__("fn_7F156288");

    TUINT8 m_aUnk20[0x2400]; // 0x20: the jobs, 0x90 bytes each
};

#endif
