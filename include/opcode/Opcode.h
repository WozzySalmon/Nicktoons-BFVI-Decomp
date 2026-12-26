#ifndef OPCODE_OPCODE_H
#define OPCODE_OPCODE_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The parts of OPCODE (Pierre Terdiman's collision library, 1.3) that the
// game uses, with OPCODE's names. The library itself (lib/opcode,
// 0x7F0B0C54-0x7F0BE9A4) is out of scope and stays the original's code. In
// this game its points are 16 bytes: Toshi's TVector4.

namespace Ice {

// A growing array of words.
class Container {
public:
    Container() __asm__("fn_7F0B0C54");
    ~Container();

    TBOOL SetSize(TUINT a_uiCount) __asm__("fn_7F0B0EAC");
    TBOOL Resize(TUINT a_uiNeeded) __asm__("fn_7F0B0D54");

    Container &Add(TUINT a_uiEntry)
    {
        if (mCurNbEntries == mMaxNbEntries)
            Resize(1);
        mEntries[mCurNbEntries++] = a_uiEntry;
        return *this;
    }
    Container &Add(TFLOAT a_fEntry)
    {
        if (mCurNbEntries == mMaxNbEntries)
            Resize(1);
        mEntries[mCurNbEntries++] = (TUINT &)a_fEntry;
        return *this;
    }
    TUINT GetNbEntries() const { return mCurNbEntries; }
    TUINT *GetEntries() const { return mEntries; }
    void SetGrowthFactor(TFLOAT a_fGrowthFactor) { mGrowthFactor = a_fGrowthFactor; }

    TUINT mMaxNbEntries;  // 0x0
    TUINT mCurNbEntries;  // 0x4
    TUINT *mEntries;      // 0x8
    TFLOAT mGrowthFactor; // 0xC
};

// Point::Set and Point::Zero.
inline void SetPoint(TVector4 &a_rPoint, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    a_rPoint.x = a_fX;
    a_rPoint.y = a_fY;
    a_rPoint.z = a_fZ;
    a_rPoint.w = 1.0f;
}

inline void ZeroPoint(TVector4 &a_rPoint)
{
    a_rPoint.x = a_rPoint.y = a_rPoint.z = 0.0f;
    a_rPoint.w = 1.0f;
}

struct Ray {
    TVector4 mOrig; // 0x0
    TVector4 mDir;  // 0x10
};

struct LSS {
    TVector4 mP0;   // 0x0
    TVector4 mP1;   // 0x10
    TFLOAT mRadius; // 0x20
} __attribute__((aligned(16)));

struct Sphere {
    TVector4 mCenter; // 0x0
    TFLOAT mRadius;   // 0x10
} __attribute__((aligned(16)));

} // namespace Ice

namespace Opcode {

struct CollisionAABB {
    TVector4 mCenter;  // 0x0
    TVector4 mExtents; // 0x10
};

struct AABBCollisionNode {
    CollisionAABB mAABB; // 0x0
    TUINT mData;         // 0x20
};

class AABBOptimizedTree {
public:
    void *m_pVTable;           // 0x0
    AABBCollisionNode *mNodes; // 0x4
};

// The triangles of a mesh.
class MeshInterface {
public:
    MeshInterface() __asm__("fn_7F0B8164");
    ~MeshInterface();

    void SetNbTriangles(TUINT a_uiCount) { mNbTris = a_uiCount; }
    void SetNbVertices(TUINT a_uiCount) { mNbVerts = a_uiCount; }
    TBOOL SetPointers(const void *a_pTris, const TVector4 *a_pVerts) __asm__("fn_7F0B8284");

    TUINT mNbTris;          // 0x0
    TUINT mNbVerts;         // 0x4
    const void *mTris;      // 0x8
    const TVector4 *mVerts; // 0xC
};

struct BuildSettings {
    TUINT mLimit; // 0x0
    TUINT mRules; // 0x4
};

// How Model::Build makes the tree.
struct OPCODECREATE {
    OPCODECREATE() __asm__("fn_7F0B3978");

    MeshInterface *mIMesh;   // 0x0
    BuildSettings mSettings; // 0x4
    TBOOL mNoLeaf;           // 0xC
    TBOOL mQuantized;        // 0x10
    TBOOL mKeepOriginal;     // 0x14
    TBOOL mCanRemap;         // 0x18
};

// A mesh's tree of boxes (0x18 bytes).
class Model {
public:
    Model() __asm__("fn_7F0B82B0");

    const CollisionAABB &GetRootBox() const { return mTree->mNodes->mAABB; }

    const MeshInterface *mIMesh; // 0x0
    TUINT mModelCode;            // 0x4
    void *mSource;               // 0x8
    AABBOptimizedTree *mTree;    // 0xC
    void *mHull;                 // 0x10

    virtual ~Model();
    virtual TBOOL Build(const OPCODECREATE &a_rcCreate);
    virtual TUINT GetUsedBytes() const;
    virtual TBOOL Refit();
    // Not in OPCODE: takes a tree that was made before (the name is a guess).
    virtual TBOOL Load(const OPCODECREATE &a_rcCreate, void *a_pTree);
};

struct CollisionFace {
    CollisionFace() {}

    TUINT mFaceID;    // 0x0
    TFLOAT mDistance; // 0x4
    TFLOAT mU;        // 0x8
    TFLOAT mV;        // 0xC
};

class CollisionFaces : private Ice::Container {
public:
    TUINT GetNbFaces() const { return GetNbEntries() >> 2; }
    const CollisionFace *GetFaces() const { return (const CollisionFace *)GetEntries(); }
    void AddFace(const CollisionFace &a_rcFace) { Add(a_rcFace.mFaceID).Add(a_rcFace.mDistance).Add(a_rcFace.mU).Add(a_rcFace.mV); }
};

enum CollisionFlag {
    OPC_FIRST_CONTACT = (1 << 0),
    OPC_TEMPORAL_COHERENCE = (1 << 1),
    OPC_CONTACT = (1 << 2),
    OPC_TEMPORAL_HIT = (1 << 3),
    OPC_NO_PRIMITIVE_TESTS = (1 << 4),
};

class Collider {
public:
    TUINT GetContactStatus() const { return mFlags & OPC_CONTACT; }

    TUINT mFlags;               // 0x0
    const Model *mCurrentModel; // 0x4
    const MeshInterface *mIMesh; // 0x8
};

class RayCollider : public Collider {
public:
    RayCollider() __asm__("fn_7F0B909C");
    ~RayCollider();

    TBOOL Collide(const Ice::Ray &a_rcRay, const Model &a_rcModel, const TMatrix44 *a_pWorld, TUINT *a_pCache) __asm__("fn_7F0B91D4");

    void *m_pVTable;            // 0xC
    TVector4 mOrigin;           // 0x10
    TVector4 mDir;              // 0x20: normalised
    TVector4 mFDir;             // 0x30: the same, without signs
    TVector4 mData;             // 0x40
    TVector4 mData2;            // 0x50
    CollisionFace mStabbedFace; // 0x60: the one that is hit now
    CollisionFaces *mStabbedFaces; // 0x70
    TUINT mNbRayBVTests;        // 0x74
    TUINT mNbRayPrimTests;      // 0x78
    TUINT mNbIntersections;     // 0x7C
    TVector4 mCenterCoeff;      // 0x80
    TVector4 mExtentsCoeff;     // 0x90
    TFLOAT mMaxDist;    // 0xA0
    TBOOL mClosestHit;  // 0xA4
    TBOOL mCulling;     // 0xA8
} __attribute__((aligned(16)));

// The base of the colliders that find every triangle in a volume.
class VolumeCollider : public Collider {
public:
    TUINT GetNbTouchedPrimitives() const { return mTouchedPrimitives ? mTouchedPrimitives->GetNbEntries() : 0; }
    const TUINT *GetTouchedPrimitives() const { return mTouchedPrimitives ? mTouchedPrimitives->GetEntries() : TNULL; }

    void *m_pVTable;                    // 0xC
    Ice::Container *mTouchedPrimitives; // 0x10
    TVector4 mCenterCoeff __attribute__((aligned(16))); // 0x20
    TVector4 mExtentsCoeff;             // 0x30
    TUINT mNbVolumeBVTests;             // 0x40
    TUINT mNbVolumePrimTests;           // 0x44
};

struct VolumeCache {
    VolumeCache() : Model(TNULL) {}

    Ice::Container TouchedPrimitives; // 0x0
    const void *Model;                // 0x10
};

struct SphereCache : public VolumeCache {
    SphereCache()
    {
        Ice::SetPoint(Center, 0.0f, 0.0f, 0.0f);
        FatRadius2 = 0.0f;
        FatCoeff = 1.1f;
    }

    TVector4 Center __attribute__((aligned(16))); // 0x20
    TFLOAT FatRadius2; // 0x30
    TFLOAT FatCoeff;   // 0x34
};

struct AABBCache : public VolumeCache {
    AABBCache()
    {
        FatCoeff = 1.1f;
        Ice::ZeroPoint(FatBox.mCenter);
        Ice::ZeroPoint(FatBox.mExtents);
    }

    CollisionAABB FatBox __attribute__((aligned(16))); // 0x20
    TFLOAT FatCoeff; // 0x40
};

struct LSSCache : public VolumeCache {
    LSSCache()
    {
        Previous.mP0 = TVector4(0.0f, 0.0f, 0.0f);
        Previous.mP1 = TVector4(0.0f, 0.0f, 0.0f);
        Previous.mRadius = 0.0f;
        FatCoeff = 1.1f;
    }

    Ice::LSS Previous __attribute__((aligned(16))); // 0x20
    TFLOAT FatCoeff; // 0x50
};

class SphereCollider : public VolumeCollider {
public:
    SphereCollider() __asm__("fn_7F0BBDA4");
    ~SphereCollider();

    TBOOL Collide(SphereCache &a_rCache, const Ice::Sphere &a_rcSphere, const Model &a_rcModel, const TMatrix44 *a_pWorldSphere,
                  const TMatrix44 *a_pWorldModel) __asm__("fn_7F0BBE38");

    TVector4 mCenter; // 0x50
    TFLOAT mRadius2;  // 0x60: squared
};

class AABBCollider : public VolumeCollider {
public:
    AABBCollider() __asm__("fn_7F0B0F38");
    ~AABBCollider();

    TBOOL Collide(AABBCache &a_rCache, const CollisionAABB &a_rcBox, const Model &a_rcModel) __asm__("fn_7F0B0FCC");

    CollisionAABB mBox;     // 0x50
    TVector4 mMin;          // 0x70
    TVector4 mMax;          // 0x80
    TVector4 mLeafVerts[3]; // 0x90: the triangle that is tested
};

class LSSCollider : public VolumeCollider {
public:
    LSSCollider() __asm__("fn_7F0B7048");
    ~LSSCollider();

    TBOOL Collide(LSSCache &a_rCache, const Ice::LSS &a_rcCapsule, const Model &a_rcModel, const TMatrix44 *a_pWorldCapsule,
                  const TMatrix44 *a_pWorldModel) __asm__("fn_7F0B70B4");

    TVector4 mSeg[2]; // 0x50: its two ends
    TFLOAT mRadius2;  // 0x70: squared
};

} // namespace Opcode

#endif
