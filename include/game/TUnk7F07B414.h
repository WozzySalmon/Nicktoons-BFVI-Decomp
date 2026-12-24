#ifndef GAME_TUNK7F07B414_H
#define GAME_TUNK7F07B414_H

#include "toshi/TStack.h"
#include "toshi/TVector4.h"

// What a box touches (0x4C30 bytes): boxes, and triangles from the meshes.
struct TUnk7F07B414Hits {
    // fn_7F07BB60's switch has a case besides the two that are used (its number
    // is a guess) and a default that do the same as the triangle's.
    enum TYPE {
        TYPE_Triangle,
        TYPE_Box,
        TYPE_Unk2
    };

    struct Item {
        TVector4 m_vCenter;   // 0x0: a triangle's normal
        TVector4 m_vHalfSize; // 0x10: the first of its three corners in the world
        TVector4 m_vCorner2;  // 0x20: the others
        TVector4 m_vCorner3;  // 0x30
        const TVector4 *m_apVertices[3]; // 0x40: the corners in the mesh
        TUINT8 m_uiUnk4C;     // 0x4C: 1 if the corners in the mesh are the ones in the world
        TUINT8 m_aUnk4D[3];
        TUINT8 m_uiType;      // 0x50: a TYPE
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

class ACollisionFunctor;
class ACollisionObject;

// A box moving along a_rcDirection against the hits of a pool: the object it
// hits, with the distance (the range goes in) and the normal.
ACollisionObject *fn_7F07BB60(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                          TFLOAT &a_rfDistance, TUnk7F07B414 *a_pHits, ACollisionFunctor *a_pFunctor, TVector4 &a_rvNormal,
                          TFLOAT a_fUnk, TUINT &a_ruiUnk, TFLOAT &a_rfUnk) __asm__("fn_7F07BB60");

#endif
