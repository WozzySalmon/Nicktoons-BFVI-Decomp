#ifndef GAME_TUNK7F031BE0_H
#define GAME_TUNK7F031BE0_H

#include "toshi/Defines.h"

// A holder of two buffers that its virtual destructor frees (0x24 bytes:
// the vtable pointer follows the data, at 0x20). Named after its
// destructor; the destructor and the vtable are in game/Unk7F02EB14.cpp,
// the constructor is elsewhere.
class TUnk7F031BE0 {
public:
    virtual ~TUnk7F031BE0();

    TUINT8 m_aUnk00[0x18];
    void *m_pUnk18; // 0x18
    void *m_pUnk1C; // 0x1C
};

#endif
