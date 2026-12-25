// Unit 0x7F081E20-0x7F082750: the collision meshes of an instance
// (include/game/ACollisionModelInstance.h), as in Nicktoons Unite!.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "toshi/TModelSceneObject.h"
#include "game/ACollisionModelInstance.h"

// Mesh a_i, with the offset first in the address as the original has it.
#define MESH(a_i) (*(ACollisionModel **)((a_i) * 4 + (TUINT)m_pMeshes->GetMeshes()))

// Left out by the original linker: only their constants are in the file's
// .rodata, after the texture strings.
TSTRIPPED static TFLOAT ACollisionModelInstance_StrippedFloats0(TFLOAT a_fValue)
{
    return a_fValue * 0.01f;
}

TSTRIPPED static TFLOAT ACollisionModelInstance_StrippedFloats1(TFLOAT a_fValue1, TFLOAT a_fValue2, TFLOAT a_fValue3, TFLOAT a_fValue4, TFLOAT a_fValue5)
{
    TFLOAT fSum = (a_fValue1 + 1.0f) * a_fValue2 * 0.01f;
    if (a_fValue3 > 0.0f)
        fSum += a_fValue4 * 0.1f + a_fValue5 * 0.004f;
    return fSum;
}

TSTRIPPED static TFLOAT ACollisionModelInstance_StrippedFloats2(TFLOAT a_fValue)
{
    return a_fValue < 1.0f ? -1.0f : a_fValue;
}

void GetHitTriangle(const ACollisionRayHit *a_pHit, const TVector4 **a_ppVertices)
{
    a_pHit->m_pList->GetCollisionData(a_pHit->m_iMesh)->GetTriangle(a_pHit->m_iTriangle, a_ppVertices);
}

TVector4 GetHitNormal(const ACollisionRayHit *a_pHit)
{
    const TVector4 *apVertices[3];
    GetHitTriangle(a_pHit, apVertices);
    TVector4 vNormal;
    TMath::TriangleUnscaledNormalCounterClockwise(vNormal, apVertices);
    vNormal.Normalise();
    TMatrix44 oMatrix;
    TINT iBone = a_pHit->m_pList->GetCollisionData(a_pHit->m_iMesh)->m_iBoneID;
    a_pHit->m_pList->GetTransformForBone(iBone, oMatrix);
    TMatrix44::RotateVector(vNormal, oMatrix, vNormal);
    return vNormal;
}

ACollisionModelInstance::ACollisionModelInstance()
    : m_pMeshes(TNULL), m_pInstance(TNULL)
{
}

ACollisionModelInstance::~ACollisionModelInstance()
{
}

void ACollisionModelInstance::Create(ACollisionModelSet *a_pMeshes, TModelSceneObject *a_pInstance)
{
    m_pMeshes = a_pMeshes;
    m_pInstance = a_pInstance;
}

TModelCollisionData *ACollisionModelInstance::GetCollisionData(TINT a_iMesh)
{
    return MESH(a_iMesh)->GetCollisionData();
}

TBOOL ACollisionModelInstance::CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, ACollisionRayHits *a_pHits,
                               TUINT a_uiMask)
{
    TINT iFirst = m_pMeshes->m_iFirstMesh;
    TBOOL bResult = TFALSE;
    TINT iEnd = m_pMeshes->Size();
    for (TINT i = iFirst; i < iEnd; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideRay(this, a_rcOrigin, a_rcDirection, a_rfDistance, a_pHits, a_uiMask) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideRay(const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance, TUINT a_uiMask)
{
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++) {
        if (MESH(i)->CollideRay(this, a_rcOrigin, a_rcDirection, a_rfDistance, a_uiMask))
            return TTRUE;
    }
    return TFALSE;
}

TBOOL ACollisionModelInstance::CollideSphere(const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideSphere(this, a_rcSphere, a_rfDepth, a_rvNormal, a_uiMask, a_pFunctor) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideSweptAABB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection, TFLOAT &a_rfTime,
                               TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideSweptAABB(this, a_rcCenter, a_rcHalfSize, a_rcDirection, a_rfTime, a_rvNormal, a_fMaxStep, a_rfStep, a_uiMask, a_pFunctor) != 0);
    return bResult;
}

TBOOL ACollisionModelInstance::CollideSweptSphere(const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection, TFLOAT &a_rfTime,
                               TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++) {
        bResult = (bResult != 0) | (MESH(i)->CollideSweptSphere(this, a_rcCenter, a_fRadius, a_rcDirection, a_rfTime, a_rvNormal, a_fMaxStep, a_rfStep, a_uiMask, a_pFunctor) != 0);
        if (bResult)
            break;
    }
    return bResult;
}

void ACollisionModelInstance::GetTransformForBone(TINT a_iBone, TMatrix44 &a_rOutMatrix)
{
    if (a_iBone < 0)
        a_rOutMatrix = m_pInstance->m_TransformObject.GetLocalMatrix();
    else
        ComputeBoneMatrix(a_iBone, a_rOutMatrix);
}

TMatrix44 &ACollisionModelInstance::GetBoneMatrix(TINT a_iBone)
{
    if (a_iBone < 0)
        return m_pInstance->m_TransformObject.GetLocalMatrix();
    ComputeBoneMatrix(a_iBone, m_oBoneMatrix);
    return m_oBoneMatrix;
}

void ACollisionModelInstance::ComputeBoneMatrix(TINT a_iBone, TMatrix44 &a_rOutMatrix)
{
    TMatrix44 oBone;
    m_pInstance->m_pModelInstance->m_pSkeletonInstance->GetBoneTransformCurrent(a_iBone, oBone);
    a_rOutMatrix = m_pInstance->m_TransformObject.GetLocalMatrix();
    a_rOutMatrix.Multiply(oBone);
}

TBOOL ACollisionModelInstance::CollideAABB(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask, ACollisionFunctor *a_pFunctor)
{
    TBOOL bResult = TFALSE;
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        bResult = (bResult != 0) | (MESH(i)->CollideAABB(this, a_rcCenter, a_rcHalfSize, a_uiMask, a_pFunctor) != 0);
    return bResult;
}

void ACollisionModelInstance::CollideBox(const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, ACollisionHits *a_pHits, TUINT a_uiMask)
{
    TINT iCount = m_pMeshes->m_iNumMeshes;
    for (TINT i = 0; i < iCount; i++)
        MESH(i)->CollideBox(this, a_rcCenter, a_rcHalfSize, a_pHits, a_uiMask);
}
