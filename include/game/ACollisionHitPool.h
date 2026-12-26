#ifndef GAME_ACOLLISIONHITPOOL_H
#define GAME_ACOLLISIONHITPOOL_H

#include "toshi/TStack.h"
#include "toshi/TVector4.h"

// What a box touches (0x4C30 bytes): boxes, and triangles from the meshes.
struct ACollisionHits {
    // CollideSweptAABBWithHits's switch has a case besides the two that are used (its number
    // is a guess) and a default that do the same as the triangle's.
    enum TYPE {
        TYPE_Triangle,
        TYPE_Box,
        TYPE_Unused2
    };

    struct Item {
        TVector4 m_vCenter;   // 0x0: a triangle's normal
        TVector4 m_vHalfSize; // 0x10: the first of its three corners in the world
        TVector4 m_vCorner2;  // 0x20: the others
        TVector4 m_vCorner3;  // 0x30
        const TVector4 *m_apVertices[3]; // 0x40: the corners in the mesh
        TUINT8 m_uiInWorld;     // 0x4C: 1 if the corners in the mesh are the ones in the world
        TUINT8 m_auiUnused4D[3]; // 0x4D: what is above may be a structure of its own, which ends at 0x50
        TUINT8 m_uiType;      // 0x50: a TYPE
    };

    ACollisionHits(TINT a_iObject) : m_iObject(a_iObject), m_iCount(0) {}
    void Clear()
    {
        m_iCount = 0;
        m_iObject = 0;
    }

    TINT m_iObject;      // 0x0
    TINT m_iCount;      // 0x4
    Item m_aItems[203]; // 0x10
};

// A pool of 32 hit lists (0x108 bytes).
// Code in game/ACollisionHitPool.cpp.
class ACollisionHitPool {
public:
    ACollisionHitPool() ;
    ~ACollisionHitPool();

    ACollisionHits *Allocate(TINT a_iObject);
    void Free(ACollisionHits *a_pHits);
    void FreeAll();
    void Destroy();

    TStack<ACollisionHits *, 32> m_oFree;  // 0x0
    TStack<ACollisionHits *, 32> m_oInUse; // 0x84
};

class ACollisionFunctor;
class ACollisionObject;

// A box moving along a_rcDirection against the hits of a pool: the object it
// hits, with the distance (the range goes in) and the normal.
ACollisionObject *CollideSweptAABBWithHits(const TVector4 &a_rcFrom, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                          TFLOAT &a_rfDistance, ACollisionHitPool *a_pHits, ACollisionFunctor *a_pFunctor, TVector4 &a_rvNormal,
                          TFLOAT a_fMaxStep, TUINT &a_ruiUnused, TFLOAT &a_rfStep);

#endif
