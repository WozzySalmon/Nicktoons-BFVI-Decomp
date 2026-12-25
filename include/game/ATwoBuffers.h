#ifndef GAME_ATWOBUFFERS_H
#define GAME_ATWOBUFFERS_H

#include "toshi/Defines.h"

// A holder of two buffers that its virtual destructor frees (0x24 bytes:
// the vtable pointer follows the data, at 0x20). Named after its
// destructor; the destructor and the vtable are in game/AJoinManager.cpp,
// the constructor is elsewhere.
class ATwoBuffers {
public:
    virtual ~ATwoBuffers();

    TUINT8 m_aUnk00[0x18];
    void *m_pBuffer1; // 0x18
    void *m_pBuffer2; // 0x1C
};

#endif
