#ifndef GAME_ACOLLISIONMODELSET_H
#define GAME_ACOLLISIONMODELSET_H

#include "toshi/Defines.h"
#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"


class ACollisionFunctor;
class TModel;
class TModelCollisionData;
class ACollisionModelInstance;
struct TUnk7F07B414Hits;

namespace Opcode {
class MeshInterface;
class Model;
}

// A triangle a ray hit (0x14 bytes).
struct TUnk7F081930Item {
    TUnk7F081930Item() : m_pList(TNULL), m_iMesh(-1), m_iTriangle(-1), m_fDistance(-1.0f), m_pOwner(TNULL) {}

    ACollisionModelInstance *m_pList; // 0x0
    TINT m_iMesh;          // 0x4
    TINT m_iTriangle;      // 0x8
    TFLOAT m_fDistance;    // 0xC
    void *m_pOwner;        // 0x10: the owner of the collision object
};

typedef T2Vector<TUnk7F081930Item, 256> TUnk7F081930Items;

// One collision mesh of a model (0x30 bytes; TUnk7F06741C in Nicktoons
// Unite!). Its tests take the list (ACollisionModelInstance) of the instance they are for.
// Code in game/Unk7F07DE98.cpp.
class ACollisionModel {
public:
    ACollisionModel();

    // The memory that Opcode's queries work in: one for all models.
    static void CreateStaticCache();
    static void DestroyStaticCache();

    TBOOL Create(TINT a_iMesh, TModel *a_pModel);
    void Reset();
    // A ray, with the list of what it hits (if any).
    TBOOL CollideRay(ACollisionModelInstance *a_pList, const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                      TUnk7F081930Items *a_pHits, TUINT a_uiMask);
    TBOOL CollideRay(ACollisionModelInstance *a_pList, const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                      TUINT a_uiMask);
    // A sphere (radius in w).
    TBOOL CollideSphere(ACollisionModelInstance *a_pList, const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask,
                      ACollisionFunctor *a_pFunctor);
    // A box, with the list of the triangles it touches.
    void CollideBox(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUnk7F07B414Hits *a_pHits,
                     TUINT a_uiMask);
    TBOOL Unk7F07FC6C(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask,
                      ACollisionFunctor *a_pFunctor) __asm__("fn_7F07FC6C");
    // A box moving along a_rcDirection: when it hits, the normal, and how far
    // it would have to step up (see GetTriangleStepHeight).
    TBOOL Unk7F080414(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                      TFLOAT &a_rfTime, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                      ACollisionFunctor *a_pFunctor) __asm__("fn_7F080414");
    // A moving sphere, with the same.
    TBOOL CollideSweptSphere(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                      TFLOAT &a_rfTime, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                      ACollisionFunctor *a_pFunctor);
    // The mesh's vertices and triangles.
    TModelCollisionData *GetCollisionData();

    // The middle and half the size of the box around the mesh, in the world.
    TVector4 Unk7F081620(ACollisionModelInstance *a_pList) __asm__("fn_7F081620");
    TVector4 Unk7F0816D4(ACollisionModelInstance *a_pList) __asm__("fn_7F0816D4");

    // A sphere around the mesh. OPCODE's points are aligned to 16, which gives
    // the class its size.
    TVector4 m_vCenter; // 0x0
    TFLOAT m_fRadius;                 // 0x10
    TModel *m_pModel;                 // 0x14
    TINT m_iMesh;                     // 0x18
    Opcode::Model *m_pTree;           // 0x1C
    Opcode::MeshInterface *m_pMesh;   // 0x20

    virtual ~ACollisionModel(); // the vtable pointer is at 0x24
};

// The collision meshes of a model (0x94 bytes; TUnk7F067434 in Unite).
class ACollisionModelSet : public T2Vector<ACollisionModel *, 32> {
public:
    ACollisionModelSet();
    virtual ~ACollisionModelSet();

    // Makes the meshes of a_pModel.
    TBOOL Create(TModel *a_pModel);
    ACollisionModel **GetMeshes() TSTRIPPED;

    TModel *m_pModel;   // 0x84
    TINT m_iNumMeshes;  // 0x88: the ones most tests look at
    TINT m_iFirstMesh;  // 0x8C: where the ray test starts
};

inline ACollisionModel **ACollisionModelSet::GetMeshes()
{
    return m_aItems;
}

#endif
