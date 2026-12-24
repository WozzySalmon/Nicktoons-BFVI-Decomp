#ifndef GAME_ACOLLISIONMODELINSTANCE_H
#define GAME_ACOLLISIONMODELINSTANCE_H

#include "toshi/T2DList.h"
#include "toshi/TMatrix44.h"
#include "game/ACollisionModelSet.h"

class TModelSceneObject;

// The collision meshes of one model instance in the world (0x50 bytes;
// TUnk7F067DE0 in Nicktoons Unite!). Code in game/ACollisionModelInstance.cpp.
class ACollisionModelInstance : public T2DList<ACollisionModelInstance>::Node {
public:
    ACollisionModelInstance();
    ~ACollisionModelInstance();

    void Create(ACollisionModelSet *a_pMeshes, TModelSceneObject *a_pInstance);
    TModelCollisionData *GetCollisionData(TINT a_iMesh);

    // These pass their arguments on to every mesh (ACollisionModel).
    TBOOL CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, ACollisionRayHits *a_pHits,
                      TUINT a_uiMask);
    TBOOL CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TUINT a_uiMask);
    TBOOL CollideSphere(const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask, ACollisionFunctor *a_pFunctor);
    TBOOL CollideSweptAABB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT &a_rfTime,
                      TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask, ACollisionFunctor *a_pFunctor);
    TBOOL CollideSweptSphere(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection, TFLOAT &a_rfTime,
                      TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask, ACollisionFunctor *a_pFunctor);
    TBOOL CollideAABB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask, ACollisionFunctor *a_pFunctor);
    void CollideBox(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, ACollisionHits *a_pHits, TUINT a_uiMask);

    // The matrix of a bone in the world, or the instance's own for a bone below 0.
    void GetTransformForBone(TINT a_iBone, TMatrix44 &a_rOutMatrix);
    TMatrix44 &GetBoneMatrix(TINT a_iBone);
    void ComputeBoneMatrix(TINT a_iBone, TMatrix44 &a_rOutMatrix);

    ACollisionModelSet *m_pMeshes;   // 0x8
    TModelSceneObject *m_pInstance; // 0xC
    TMatrix44 m_oBoneMatrix;   // 0x10: GetBoneMatrix's result
};

// The three vertices of the triangle a hit names.
void GetHitTriangle(const ACollisionRayHit *a_pHit, const TVector4 **a_ppVertices);
// The normal of the triangle a hit names, in the world.
TVector4 GetHitNormal(const ACollisionRayHit *a_pHit);

#endif
