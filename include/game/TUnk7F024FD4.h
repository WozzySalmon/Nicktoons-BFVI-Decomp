#ifndef GAME_TUNK7F024FD4_H
#define GAME_TUNK7F024FD4_H

#include "toshi/Defines.h"

class AModelInstance;

// Something of a model instance with a list (0xC bytes). Code in
// game/Unk7F024474.cpp.
class TUnk7F024FD4 {
public:
    // A singly linked list.
    struct List {
        TBOOL IsEmpty() const { return m_pNext == (void *)this; }

        void *m_pNext;
    };

    TUnk7F024FD4(AModelInstance *a_pModel) __asm__("fn_7F024FD4");

    void Unk7F0250EC() __asm__("fn_7F0250EC");

    AModelInstance *m_pModel; // 0x0
    List m_oList;             // 0x4
    virtual ~TUnk7F024FD4();
};

#endif
