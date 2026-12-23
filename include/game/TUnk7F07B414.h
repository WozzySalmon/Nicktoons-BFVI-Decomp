#ifndef GAME_TUNK7F07B414_H
#define GAME_TUNK7F07B414_H

#include "toshi/TStack.h"
#include "toshi/TVector4.h"

// What a box touches (0x4C30 bytes): boxes, and triangles from the meshes.
struct TUnk7F07B414Hits {
    struct Item {
        TVector4 m_vCenter;   // 0x0
        TVector4 m_vHalfSize; // 0x10
        TUINT8 m_aUnk20[0x30];
        TUINT8 m_uiType;      // 0x50: 1 for a box
        TUINT8 m_aUnk51[0xF];
    };

    TUnk7F07B414Hits(TINT a_iUnk) : m_iUnk00(a_iUnk), m_iCount(0) {}
    void Clear()
    {
        m_iCount = 0;
        m_iUnk00 = 0;
    }

    TINT m_iUnk00;      // 0x0
    TINT m_iCount;      // 0x4
    TUINT8 m_aUnk08[8];
    Item m_aItems[203]; // 0x10
};

// A pool of 32 hit lists (0x108 bytes; TUnk7F0628F4 in Nicktoons Unite!).
// Code in game/Unk7F07B414.cpp.
class TUnk7F07B414 {
public:
    TUnk7F07B414() __asm__("fn_7F07B414");
    ~TUnk7F07B414();

    TUnk7F07B414Hits *Unk7F07B508(TINT a_iUnk) __asm__("fn_7F07B508");
    void Unk7F07B590(TUnk7F07B414Hits *a_pHits) __asm__("fn_7F07B590");
    void Unk7F07B5E0() __asm__("fn_7F07B5E0");
    void Unk7F07B650() __asm__("fn_7F07B650");

    TStack<TUnk7F07B414Hits *, 32> m_oFree;  // 0x0
    TStack<TUnk7F07B414Hits *, 32> m_oInUse; // 0x84
};

#endif
