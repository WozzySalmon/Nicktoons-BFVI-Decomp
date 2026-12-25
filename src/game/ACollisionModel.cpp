// Unit 0x7F07DE98-0x7F081E20: the collision meshes of a model
// (include/game/ACollisionModelSet.h) and the queries against them, which OPCODE
// does (game/ACollisionModel.cpp in Nicktoons Unite!).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACollisionFunctor.h"
#include "game/ACollisionHitPool.h"
#include "game/ACollisionModelSet.h"
#include "game/ACollisionModelInstance.h"
#include "opcode/Opcode.h"
#include "toshi/T2SortedVector.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TPlane.h"
#include "toshi/TTRB.h"
#include "toshi/TCollision.h"

extern "C" TINT sprintf(TCHAR *a_szBuffer, const TCHAR *a_szFormat, ...) __asm__("fn_80007FF0");
extern "C" TFLOAT __ieee754_sqrtf(TFLOAT a_fValue); // sqrtf
extern const TFLOAT g_fMaxFloat;
extern const TFLOAT g_fEpsilon;

// The names of the collision groups that set what touches them, and of the
// ones that say what the ground is made of.
const TCHAR *s_szCollisionChar = "collision_char";
const TCHAR *s_szCollisionWater = "collision_water";
const TCHAR *s_szCollisionGoo = "collision_goo";
const TCHAR *s_szCollisionPhase = "collision_phase";
const TCHAR *s_szCollisionDamage = "collision_damage";
const TCHAR *s_szCollisionKback = "collision_kback";
const TCHAR *s_szCollisionKbackdam = "collision_kbackdam";
const TCHAR *s_szCollisionNopathfind = "collision_nopathfind";
const TCHAR *s_szCollisionPathonly = "collision_pathonly";
const TCHAR *s_szCollisionCameraonly = "collision_cameraonly";
const TCHAR *s_szCollisionNoocclude = "collision_noocclude";
const TCHAR *s_szMaterialRock = "coll_rock";
const TCHAR *s_szMaterialSand = "coll_sand";
const TCHAR *s_szMaterialGoo = "coll_goo";
const TCHAR *s_szMaterialWater = "coll_water";
const TCHAR *s_szMaterialMetal = "coll_metal";
const TCHAR *s_szMaterialGrass = "coll_grass";
const TCHAR *s_szMaterialWood = "coll_wood";

// Nothing in the game reads or writes these four.
TINT g_iUnusedCollision0 = -1;
TINT g_iUnusedCollision1 = -1;
TINT g_iUnusedCollision2 = 0;
TINT g_iUnusedCollision3 = 0;

// The colliders that all the queries share, and what they found (0x370
// bytes).
class AOpcodeCache {
public:
    AOpcodeCache();
    ~AOpcodeCache();

    Opcode::RayCollider m_oRayCollider;       // 0x0
    Opcode::CollisionFaces m_oFaces;          // 0xB0
    TUINT m_uiRayCache;                       // 0xC0
    Opcode::SphereCollider m_oSphereCollider __attribute__((aligned(16))); // 0xD0
    Opcode::SphereCache m_oSphereCache;       // 0x140
    Opcode::AABBCollider m_oBoxCollider; // 0x180
    Opcode::AABBCache m_oBoxCache;            // 0x240
    Opcode::LSSCollider m_oCapsuleCollider; // 0x290
    Opcode::LSSCache m_oCapsuleCache;         // 0x310
};

AOpcodeCache *g_pOpcodeCache = TNULL;

// The larger of the two numbers.
static inline TFLOAT Larger(const TFLOAT &a_rf1, const TFLOAT &a_rf2)
{
    TFLOAT fLarger = a_rf1;
    if (fLarger < a_rf2)
        fLarger = a_rf2;
    return fLarger;
}

// A triangle that a sphere or box touches: its collision group, its plane's
// normal and its three corners.
struct ATriangleHit {
    ATriangleHit() {}

    TINT m_iGroup;                                   // 0x0
    TVector4 m_vNormal; // 0x10
    TFLOAT m_fFacing;                                 // 0x20
    const TVector4 *m_apVertices[3];                 // 0x24
};

// Sorts them by m_fUnk20.
struct ATriangleHitSort {
    TINT operator()(const ATriangleHit &a_rcRecord1, const ATriangleHit &a_rcRecord2) const
    {
        if (a_rcRecord2.m_fFacing < a_rcRecord1.m_fFacing)
            return 1;
        if (a_rcRecord2.m_fFacing > a_rcRecord1.m_fFacing)
            return -1;
        return 0;
    }
};

typedef T2Vector<ATriangleHit, 100> ATriangleHitVector;
typedef T2SortedVector<ATriangleHit, ATriangleHitVector, ATriangleHitSort> ATriangleHits;

// Half the size of the box around the box a_rcHalfSize turned by a_rcMatrix.
void RotateHalfSize(TVector4 &a_rvOut, const TVector4 &a_rcHalfSize, const TMatrix44 &a_rcMatrix);
void RotateHalfSize(TVector4 &a_rvOut, const TVector4 &a_rcHalfSize, const TMatrix44 &a_rcMatrix)
{
    TVector4 avAxes[3];
    avAxes[0].Set(a_rcHalfSize.x, 0.0f, 0.0f, 1.0f);
    avAxes[1].Set(0.0f, a_rcHalfSize.y, 0.0f, 1.0f);
    avAxes[2].Set(0.0f, 0.0f, a_rcHalfSize.z, 1.0f);
    TVector4 avTurned[3];
    TMatrix44::RotateVectorBatched(avTurned, a_rcMatrix, avAxes, 3);
    avTurned[0].Abs4();
    avTurned[1].Abs4();
    avTurned[2].Abs4();
    a_rvOut.x = Larger(avTurned[0].x, Larger(avTurned[1].x, avTurned[2].x));
    a_rvOut.y = Larger(avTurned[0].y, Larger(avTurned[1].y, avTurned[2].y));
    a_rvOut.z = Larger(avTurned[0].z, Larger(avTurned[1].z, avTurned[2].z));
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped0() TSTRIPPED;
static TFLOAT UnkStripped0()
{
    return 1.414f;
}

AOpcodeCache::AOpcodeCache()
{
    m_uiRayCache = (TUINT)-1;
}

AOpcodeCache::~AOpcodeCache()
{
}

ACollisionModel::ACollisionModel()
{
    m_pModel = TNULL;
    m_pTree = new Opcode::Model();
    m_pMesh = new Opcode::MeshInterface();
}

ACollisionModel::~ACollisionModel()
{
    Reset();
    delete m_pMesh;
    delete m_pTree;
}

void ACollisionModel::CreateStaticCache()
{
    g_pOpcodeCache = new AOpcodeCache();
    g_pOpcodeCache->m_oBoxCache.TouchedPrimitives.SetSize(0x400);
    g_pOpcodeCache->m_oBoxCache.TouchedPrimitives.SetGrowthFactor(0.0f);
    g_pOpcodeCache->m_oSphereCache.TouchedPrimitives.SetSize(0x400);
    g_pOpcodeCache->m_oSphereCache.TouchedPrimitives.SetGrowthFactor(0.0f);
    g_pOpcodeCache->m_oCapsuleCache.TouchedPrimitives.SetSize(0x400);
    g_pOpcodeCache->m_oCapsuleCache.TouchedPrimitives.SetGrowthFactor(0.0f);
    // Makes room for this many faces.
    for (TINT i = 0; i < 0x400; i++) {
        Opcode::CollisionFace oFace;
        g_pOpcodeCache->m_oFaces.AddFace(oFace);
    }
    g_pOpcodeCache->m_oBoxCollider.mFlags &= ~3;
}

void ACollisionModel::DestroyStaticCache()
{
    if (g_pOpcodeCache)
        delete g_pOpcodeCache;
    g_pOpcodeCache = TNULL;
}

TBOOL ACollisionModel::Create(TINT a_iMesh, TModel *a_pModel)
{
    m_iMesh = a_iMesh;
    m_pModel = a_pModel;
    TBOOL bValid = TFALSE;
    TModelCollisionData *pCollision = &a_pModel->m_pCollisionMeshes[a_iMesh];
    if ((TINT)pCollision->m_uiNumVertices > 0 && (TINT)pCollision->m_uiNumIndices > 0)
        bValid = TTRUE;
    if (!bValid)
        return TFALSE;

    TBOOL bBuilt = TFALSE;
    m_vCenter.Set(0.0f, 0.0f, 0.0f, 1.0f);
    m_fRadius = g_fMaxFloat;
    TINT iNumTris = (TINT)pCollision->m_uiNumIndices / 3;
    m_pMesh->mNbTris = iNumTris;
    TINT iNumVerts = pCollision->m_uiNumVertices;
    m_pMesh->mNbVerts = iNumVerts;
    m_pMesh->SetPointers(pCollision->m_pIndices, pCollision->m_pVertices);

    // The file can have the tree.
    TCHAR szName[0x40];
    sprintf(szName, "CollisionTree_%d", a_iMesh);
    void *pTree = a_pModel->m_pTRB->GetSymbolAddress(TModel::TranslateSymbolName(szName));
    if (pTree) {
        TINT iNumTris = (TINT)pCollision->m_uiNumIndices / 3;
        m_pMesh->mNbTris = iNumTris;
        TINT iNumVerts = pCollision->m_uiNumVertices;
        m_pMesh->mNbVerts = iNumVerts;
        m_pMesh->SetPointers(pCollision->m_pIndices, pCollision->m_pVertices);
        Opcode::OPCODECREATE oCreate;
        oCreate.mIMesh = m_pMesh;
        oCreate.mNoLeaf = TTRUE;
        oCreate.mQuantized = TFALSE;
        oCreate.mKeepOriginal = TFALSE;
        oCreate.mCanRemap = TFALSE;
        bBuilt = m_pTree->Load(oCreate, pTree);
        const Opcode::CollisionAABB *pBox = ((Opcode::CollisionAABB **)pTree)[1];
        TVector4 vExtents(pBox->mExtents.x, pBox->mExtents.y, pBox->mExtents.z);
        m_fRadius = __ieee754_sqrtf(vExtents.x * vExtents.x + vExtents.y * vExtents.y + vExtents.z * vExtents.z);
        m_vCenter.Set(pBox->mCenter.x, pBox->mCenter.y, pBox->mCenter.z, 1.0f);
    } else {
        TINT iNumTris = (TINT)pCollision->m_uiNumIndices / 3;
        m_pMesh->mNbTris = iNumTris;
        TINT iNumVerts = pCollision->m_uiNumVertices;
        m_pMesh->mNbVerts = iNumVerts;
        m_pMesh->SetPointers(pCollision->m_pIndices, pCollision->m_pVertices);
        Opcode::OPCODECREATE oCreate;
        oCreate.mIMesh = m_pMesh;
        oCreate.mNoLeaf = TTRUE;
        oCreate.mQuantized = TFALSE;
        oCreate.mKeepOriginal = TFALSE;
        oCreate.mCanRemap = TFALSE;
        bBuilt = m_pTree->Build(oCreate);
        const Opcode::CollisionAABB &rBox = m_pTree->GetRootBox();
        m_vCenter = TVector4(rBox.mCenter.x, rBox.mCenter.y, rBox.mCenter.z);
        TVector4 vExtents(rBox.mExtents.x, rBox.mExtents.y, rBox.mExtents.z);
        m_fRadius = __ieee754_sqrtf(vExtents.x * vExtents.x + vExtents.y * vExtents.y + vExtents.z * vExtents.z);
    }

    if (bBuilt) {
        for (TINT i = 0; i < pCollision->m_vecCollGroups.Size(); i++) {
            TModelCollisionData::CollGroup *pGroup = &pCollision->m_vecCollGroups.Data()[i];
            pGroup->uiGroupMask |= 0x27;
            if (pGroup->strName == s_szCollisionChar) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~2;
            } else if (pGroup->strName == s_szCollisionWater) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
            } else if (pGroup->strName == s_szCollisionGoo) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
            } else if (pGroup->strName == s_szCollisionPhase) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~2;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
            } else if (pGroup->strName == s_szCollisionDamage) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
            } else if (pGroup->strName == s_szCollisionKback) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
            } else if (pGroup->strName == s_szCollisionKbackdam) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
            } else if (pGroup->strName == s_szCollisionNopathfind) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
            } else if (pGroup->strName == s_szCollisionPathonly) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 8;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~2;
            } else if (pGroup->strName == s_szCollisionCameraonly) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~4;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~1;
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~2;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x10;
            } else if (pGroup->strName == s_szCollisionNoocclude) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0x20;
            } else if (pGroup->strName == s_szMaterialRock) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x200;
            } else if (pGroup->strName == s_szMaterialSand) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x400;
            } else if (pGroup->strName == s_szMaterialGoo) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x800;
            } else if (pGroup->strName == s_szMaterialWater) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x1000;
            } else if (pGroup->strName == s_szMaterialMetal) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x2000;
            } else if (pGroup->strName == s_szMaterialGrass) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x4000;
            } else if (pGroup->strName == s_szMaterialWood) {
                pCollision->m_vecCollGroups[i].uiGroupMask &= ~0xFE00;
                pCollision->m_vecCollGroups[i].uiGroupMask |= 0x8000;
            }
        }
    }
    return bBuilt;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped1() TSTRIPPED;
static TFLOAT UnkStripped1()
{
    return 0.0f;
}

void ACollisionModel::Reset()
{
    m_pModel = TNULL;
}

TBOOL ACollisionModel::CollideRay(ACollisionModelInstance *a_pList, const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                ACollisionRayHits *a_pHits, TUINT a_uiMask)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    const TMatrix44 &rMatrix = a_pList->GetBoneMatrix(pMesh->m_iBoneID);
    {
        TVector4 vCenter = m_vCenter;
        rMatrix.TransformVector(vCenter);
        TFLOAT fNear;
        TFLOAT fFar;
        if (!TMath::RayVsCircle3D(a_rcOrigin, a_rcDirection, vCenter, m_fRadius, fNear, fFar) || fNear > a_rfDistance)
            return TFALSE;
    }

    TBOOL bFound;
    Ice::Ray oRay;
    oRay.mOrig = a_rcOrigin;
    oRay.mDir = a_rcDirection;
    g_pOpcodeCache->m_oRayCollider.mClosestHit = TFALSE;
    g_pOpcodeCache->m_oRayCollider.mCulling = TFALSE;
    g_pOpcodeCache->m_oRayCollider.mMaxDist = a_rfDistance;
    g_pOpcodeCache->m_oRayCollider.mStabbedFaces = &g_pOpcodeCache->m_oFaces;
    bFound = TTRUE;
    g_pOpcodeCache->m_oRayCollider.Collide(oRay, *m_pTree, &rMatrix, &g_pOpcodeCache->m_uiRayCache);
    if (!g_pOpcodeCache->m_oRayCollider.GetContactStatus())
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
        TINT iNumHits = g_pOpcodeCache->m_oFaces.GetNbFaces();
        TFLOAT fBest = a_rfDistance;
        TINT iBest = -1;
        TINT i;
        for (i = 0; i < iNumHits; i++) {
            const Opcode::CollisionFace *pFace = &g_pOpcodeCache->m_oFaces.GetFaces()[i];
            if (pFace->mDistance < fBest) {
                TINT iGroup = pCollision->GetGroup(pFace->mFaceID);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                TBOOL bMatch = (rGroup.uiGroupMask & a_uiMask) != 0;
                if (bMatch) {
                    fBest = pFace->mDistance;
                    iBest = pFace->mFaceID;
                }
            }
        }
        if (iBest != -1) {
            if (a_pHits) {
                for (TINT j = 0; j < a_pHits->Size(); j++) {
                    if (a_pHits->m_aItems[j].m_fDistance > fBest)
                        a_pHits->Erase(a_pHits->GetIterator(j));
                }
            }
        } else {
            bFound = TFALSE;
        }
        if (a_pHits) {
            for (i = 0; i < iNumHits; i++) {
                const Opcode::CollisionFace *pFace = &g_pOpcodeCache->m_oFaces.GetFaces()[i];
                TFLOAT fDistance = pFace->mDistance;
                TINT iGroup = pCollision->GetGroup(pFace->mFaceID);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                if (rGroup.uiGroupMask & a_uiMask) {
                    ACollisionRayHit *pItem = a_pHits->PushBack();
                    pItem->m_pList = a_pList;
                    pItem->m_iMesh = m_iMesh;
                    pItem->m_iTriangle = pFace->mFaceID;
                    pItem->m_fDistance = fDistance;
                }
            }
            if (bFound) {
                ACollisionRayHit *pItem = a_pHits->PushBack();
                pItem->m_pList = a_pList;
                pItem->m_iMesh = m_iMesh;
                pItem->m_iTriangle = iBest;
                pItem->m_fDistance = fBest;
            }
        }
        if (bFound)
            a_rfDistance = fBest;
    }
    return bFound;
}

TBOOL ACollisionModel::CollideRay(ACollisionModelInstance *a_pList, const TVector4 &a_rcOrigin, const TVector4 &a_rcDirection, TFLOAT &a_rfDistance,
                                TUINT a_uiMask)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    const TMatrix44 &rMatrix = a_pList->GetBoneMatrix(pMesh->m_iBoneID);
    TVector4 vCenter = m_vCenter;
    rMatrix.TransformVector(vCenter);
    TFLOAT fNear;
    TFLOAT fFar;
    if (!TMath::RayVsCircle3D(a_rcOrigin, a_rcDirection, vCenter, m_fRadius, fNear, fFar) || fNear > a_rfDistance)
        return TFALSE;

    TBOOL bFound;
    Ice::Ray oRay;
    oRay.mOrig = a_rcOrigin;
    oRay.mDir = a_rcDirection;
    g_pOpcodeCache->m_oRayCollider.mClosestHit = TTRUE;
    g_pOpcodeCache->m_oRayCollider.mCulling = TFALSE;
    g_pOpcodeCache->m_oRayCollider.mMaxDist = a_rfDistance;
    g_pOpcodeCache->m_oRayCollider.mStabbedFaces = &g_pOpcodeCache->m_oFaces;
    bFound = TTRUE;
    g_pOpcodeCache->m_oRayCollider.Collide(oRay, *m_pTree, &rMatrix, &g_pOpcodeCache->m_uiRayCache);
    if (!g_pOpcodeCache->m_oRayCollider.GetContactStatus())
        bFound = TFALSE;
    if (bFound) {
        TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
        TINT iNumHits = g_pOpcodeCache->m_oFaces.GetNbFaces();
        TFLOAT fBest = a_rfDistance;
        TINT iBest = -1;
        for (TINT i = 0; i < iNumHits; i++) {
            const Opcode::CollisionFace *pFace = &g_pOpcodeCache->m_oFaces.GetFaces()[i];
            if (pFace->mDistance < fBest) {
                TINT iGroup = pCollision->GetGroup(pFace->mFaceID);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                TBOOL bMatch = (rGroup.uiGroupMask & a_uiMask) != 0;
                if (bMatch) {
                    fBest = pFace->mDistance;
                    iBest = pFace->mFaceID;
                }
            }
        }
        if (iBest == -1)
            bFound = TFALSE;
        if (bFound)
            a_rfDistance = fBest;
    }
    return bFound;
}

TBOOL ACollisionModel::CollideSphere(ACollisionModelInstance *a_pList, const TVector4 &a_rcSphere, TFLOAT &a_rfDepth, TVector4 &a_rvNormal, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->GetTransformForBone(pMesh->m_iBoneID, oMatrix);
    TVector4 vCenter = m_vCenter;
    oMatrix.TransformVector(vCenter);
    if (TVector4::DistanceSq(vCenter, a_rcSphere) > (m_fRadius + a_rcSphere.w) * (m_fRadius + a_rcSphere.w))
        return TFALSE;

    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TVector4 vSphere = a_rcSphere;
    vSphere.w = 1.0f;
    TMatrix44::TransformVector(vCenter, oInverse, vSphere);
    Ice::Sphere oSphere;
    oSphere.mCenter = vCenter;
    oSphere.mRadius = a_rcSphere.w;
    g_pOpcodeCache->m_oSphereCollider.mFlags &= ~0x13;
    g_pOpcodeCache->m_oSphereCollider.Collide(g_pOpcodeCache->m_oSphereCache, oSphere, *m_pTree, TNULL, TNULL);
    if (!g_pOpcodeCache->m_oSphereCollider.GetContactStatus())
        return TFALSE;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    TINT iCount = g_pOpcodeCache->m_oSphereCollider.GetNbTouchedPrimitives();
    const TUINT *pFaces = g_pOpcodeCache->m_oSphereCollider.GetTouchedPrimitives();
    if (iCount > 100)
        iCount = 100;

    // DEADLOCAL: 16 bytes of the original's frame, before vWorld, that no
    // instruction touches (Nicktoons Unite!'s version has them too). The type and
    // name are guesses, after the two vectors fn_7F080D24 has at this place.
    TVector4 vPlaneNormal;
    TVector4 vWorld;
    ATriangleHits oHits;
    ATriangleHit oHit;
    TPlane oPlane;
    for (TINT i = 0; i < iCount; i++) {
        TINT iFace = pFaces[i];
        pCollision->GetTriangle(iFace, oHit.m_apVertices);
        oHit.m_iGroup = pCollision->GetGroup(iFace);
        TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
        if (rGroup.uiGroupMask & a_uiMask) {
            oPlane.Set(oHit.m_apVertices[0]->AsVector3(), oHit.m_apVertices[1]->AsVector3(), oHit.m_apVertices[2]->AsVector3());
            if (oPlane.GetDistance(vCenter) < -oSphere.mRadius)
                continue;
            oHit.m_vNormal = oPlane.GetNormal();
            if (a_pFunctor) {
                TMatrix44::RotateVector(vWorld, oMatrix, oHit.m_vNormal);
                if (a_pFunctor->PreFilterSpherePoly(vWorld))
                    continue;
            }
            oHit.m_fFacing = 1.0f;
            oHits.Push(oHit);
        }
    }

    TINT iHits = 0;
    iCount = oHits.Size();
    TINT iGroup = -1;
    TVector4 vSum = TVector4::VEC_ZERO;
    TFLOAT fDepth = 0.0f;
    TPlane oPlane2;
    for (TINT j = 0; j < iCount; j++) {
        ATriangleHit &rHit = oHits.m_aItems[j];
        oPlane2.Set(rHit.m_apVertices[0]->AsVector3(), rHit.m_apVertices[1]->AsVector3(), rHit.m_apVertices[2]->AsVector3());
        TFLOAT fDistance = TMath::Abs(oPlane2.GetDistance(vCenter));
        if (fDistance >= oSphere.mRadius)
            continue;
        TVector4 vNormal;
        vNormal.Set(oPlane2.GetNormal());
        fDepth += fDistance;
        iHits++;
        vSum.Add(vNormal);
        iGroup = rHit.m_iGroup;
    }

    if (iHits > 0) {
        TFLOAT fScale = 1.0f / iHits;
        TVector4 vAverage = vSum * fScale;
        a_rvNormal = vAverage;
        a_rfDepth = fDepth * fScale;
        a_rvNormal.Normalise();
        oMatrix.RotateVector(a_rvNormal);
        if (a_pFunctor) {
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
            a_pFunctor->HitGroup(rGroup.strName, rGroup.uiGroupMask);
        }
    }
    return iHits > 0;
}

void ACollisionModel::CollideBox(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, ACollisionHits *a_pHits,
                               TUINT a_uiMask)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    const TMatrix44 &rMatrix = a_pList->GetBoneMatrix(pMesh->m_iBoneID);
    TBOOL bTurned = TFALSE;
    TBOOL bMoved = rMatrix.GetTranslation().MagnitudeSq() > g_fEpsilon;
    if (rMatrix.m_f11 < 0.99f || rMatrix.m_f22 < 0.99f || rMatrix.m_f33 < 0.99f)
        bTurned = TTRUE;
    TVector4 vCenter;
    TVector4 vHalfSize;
    TMatrix44 oInverse;
    if (bTurned || bMoved)
        oInverse.InvertOrthogonal(rMatrix);
    if (bMoved)
        TMatrix44::TransformVector(vCenter, oInverse, a_rcCenter);
    else
        vCenter = a_rcCenter;
    if (bTurned)
        RotateHalfSize(vHalfSize, a_rcHalfSize, oInverse);
    else
        vHalfSize = a_rcHalfSize;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    Opcode::CollisionAABB oBox;
    oBox.mCenter = vCenter;
    oBox.mExtents = vHalfSize;
    g_pOpcodeCache->m_oBoxCollider.Collide(g_pOpcodeCache->m_oBoxCache, oBox, *m_pTree);
    if (g_pOpcodeCache->m_oBoxCollider.GetContactStatus()) {
        TINT iNumFaces = g_pOpcodeCache->m_oBoxCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = g_pOpcodeCache->m_oBoxCollider.GetTouchedPrimitives();
        TINT iNumHits = a_pHits->m_iCount;
        ACollisionHits::Item *pItem = &a_pHits->m_aItems[iNumHits];
        for (TINT i = 0; i < iNumFaces; i++) {
            TINT iFace = pFaces[i];
            TINT iGroup = pCollision->GetGroup(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
            if (rGroup.uiGroupMask & a_uiMask) {
                pItem->m_uiType = ACollisionHits::TYPE_Triangle;
                pCollision->GetTriangle(iFace, pItem->m_apVertices);
                TMath::TriangleUnscaledNormalCounterClockwise(pItem->m_vCenter, pItem->m_apVertices);
                pItem->m_vCenter.Normalise();
                if (bTurned || bMoved) {
                    TMatrix44::TransformVectorBatched(&pItem->m_vHalfSize, rMatrix, pItem->m_apVertices, 3);
                    TMatrix44::RotateVector2(pItem->m_vCenter, rMatrix, pItem->m_vCenter);
                    pItem->m_uiInWorld = 0;
                } else {
                    pItem->m_uiInWorld = 1;
                }
                pItem++;
                iNumHits++;
            }
        }
        a_pHits->m_iCount = iNumHits;
    }
}

TBOOL ACollisionModel::CollideAABB(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    TVector4 vCenter;
    TVector4 vHalfSize;
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->GetTransformForBone(pMesh->m_iBoneID, oMatrix);
    TMatrix44 oInverse = oMatrix;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vCenter, oInverse, a_rcCenter);
    if (pMesh->m_iBoneID >= 0)
        RotateHalfSize(vHalfSize, a_rcHalfSize, oInverse);
    else
        vHalfSize = a_rcHalfSize;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    Opcode::CollisionAABB oBox;
    oBox.mCenter = vCenter;
    oBox.mExtents = vHalfSize;
    g_pOpcodeCache->m_oBoxCollider.Collide(g_pOpcodeCache->m_oBoxCache, oBox, *m_pTree);
    if (g_pOpcodeCache->m_oBoxCollider.GetContactStatus()) {
        TINT iNumHits = 0;
        TINT iNumFaces = g_pOpcodeCache->m_oBoxCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = g_pOpcodeCache->m_oBoxCollider.GetTouchedPrimitives();
        TVector4 vWorld;
        ATriangleHit oRecord;
        for (TINT i = 0; i < iNumFaces; i++) {
            TINT iFace = pFaces[i];
            pCollision->GetTriangle(iFace, oRecord.m_apVertices);
            TMath::TriangleUnscaledNormalCounterClockwise(oRecord.m_vNormal, oRecord.m_apVertices);
            if (a_pFunctor) {
                TMatrix44::RotateVector(vWorld, oMatrix, oRecord.m_vNormal);
                vWorld.Normalise();
                if (a_pFunctor->PreFilterAABBPoly(vWorld))
                    continue;
            }
            TINT iGroup = pCollision->GetGroup(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
            if (rGroup.uiGroupMask & a_uiMask)
                iNumHits++;
        }
        return iNumHits > 0;
    }
    return TFALSE;
}

// How far down the line from a_rcStart to a_rcEnd the point beside a_rcPoint
// is (TFALSE if it isn't on the line).
TBOOL GetClosestPointOnSegment(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TVector4 &a_rvOut) __asm__("fn_7F07FF74");
TBOOL GetClosestPointOnSegment(const TVector4 &a_rcPoint, const TVector4 &a_rcStart, const TVector4 &a_rcEnd, TVector4 &a_rvOut)
{
    TVector4 vToPoint = a_rcPoint - a_rcStart;
    TVector4 vLine = a_rcEnd - a_rcStart;
    TFLOAT fAlong = TVector4::DotProduct3(vLine, vToPoint);
    if (fAlong < 0.0f)
        return TFALSE;
    TFLOAT fLength = vLine.Magnitude();
    fAlong /= fLength;
    if (fAlong <= fLength) {
        vLine.Divide(fLength);
        TVector4 vOnLine = a_rcStart + vLine * fAlong;
        a_rvOut = vOnLine;
        return TTRUE;
    }
    return TFALSE;
}

// The slope between two points.
TFLOAT GetSlope(const TVector4 &a_rcPoint1, const TVector4 &a_rcPoint2) __asm__("fn_7F08014C");
TFLOAT GetSlope(const TVector4 &a_rcPoint1, const TVector4 &a_rcPoint2)
{
    TFLOAT fHeight = a_rcPoint1.y - a_rcPoint2.y;
    TFLOAT fDistance = TVector4::DistanceXZ(a_rcPoint1, a_rcPoint2);
    if (fDistance >= TMath::Abs(fHeight))
        return fHeight / fDistance;
    else
        return 0.0f;
}

// How far a box, whose bottom is at a_rcBottom, has to go up to step onto the
// triangle, or -1 when that is more than a_fMaxStep. (y points down.)
void GetTriangleStepHeight(const TVector4 *const *a_ppVertices, const TVector4 &a_rcBottom, TFLOAT a_fMaxStep, TFLOAT &a_rfStep,
                 const TVector4 &a_rcHalfSize);
void GetTriangleStepHeight(const TVector4 *const *a_ppVertices, const TVector4 &a_rcBottom, TFLOAT a_fMaxStep, TFLOAT &a_rfStep,
                 const TVector4 &a_rcHalfSize)
{
    TFLOAT fStep = 0.0f;
    TFLOAT fSlope1 = 0.0f;
    TFLOAT fSlope2 = 0.0f;
    TINT iTop = 0;
    TFLOAT fTop = a_ppVertices[0]->y;
    TBOOL bOnEdge1 = TFALSE;
    TBOOL bOnEdge2 = TFALSE;
    if (a_ppVertices[1]->y < fTop) {
        fTop = a_ppVertices[1]->y;
        iTop = 1;
    }
    if (a_ppVertices[2]->y < fTop) {
        fTop = a_ppVertices[2]->y;
        iTop = 2;
    }

    // The places beside the box on the two edges from the top corner.
    TVector4 vEdge1;
    TVector4 vEdge2;
    switch (iTop) {
    case 0:
        bOnEdge1 = GetClosestPointOnSegment(a_rcBottom, *a_ppVertices[0], *a_ppVertices[1], vEdge1);
        bOnEdge2 = GetClosestPointOnSegment(a_rcBottom, *a_ppVertices[0], *a_ppVertices[2], vEdge2);
        if (bOnEdge1)
            fSlope1 = GetSlope(*a_ppVertices[0], *a_ppVertices[1]);
        if (bOnEdge2)
            fSlope2 = GetSlope(*a_ppVertices[0], *a_ppVertices[2]);
        break;
    case 1:
        bOnEdge1 = GetClosestPointOnSegment(a_rcBottom, *a_ppVertices[1], *a_ppVertices[0], vEdge1);
        bOnEdge2 = GetClosestPointOnSegment(a_rcBottom, *a_ppVertices[1], *a_ppVertices[2], vEdge2);
        if (bOnEdge1)
            fSlope1 = GetSlope(*a_ppVertices[1], *a_ppVertices[0]);
        if (bOnEdge2)
            fSlope2 = GetSlope(*a_ppVertices[1], *a_ppVertices[2]);
        break;
    case 2:
        bOnEdge1 = GetClosestPointOnSegment(a_rcBottom, *a_ppVertices[2], *a_ppVertices[0], vEdge1);
        bOnEdge2 = GetClosestPointOnSegment(a_rcBottom, *a_ppVertices[2], *a_ppVertices[1], vEdge2);
        if (bOnEdge1)
            fSlope1 = GetSlope(*a_ppVertices[2], *a_ppVertices[0]);
        if (bOnEdge2)
            fSlope2 = GetSlope(*a_ppVertices[2], *a_ppVertices[1]);
        break;
    }

    if (!bOnEdge1 || !bOnEdge2) {
        a_rfStep = -1.0f;
    } else {
        TFLOAT fLength = a_rcHalfSize.MagnitudeXZ();
        TFLOAT fHeight = vEdge1.y;
        TFLOAT fRise = fLength * fSlope1;
        if (vEdge2.y < fHeight) {
            fRise = fLength * fSlope2;
            fHeight = vEdge2.y;
        }
        if (fHeight < fTop)
            fHeight = fTop;
        fStep = a_rcBottom.y - fHeight;
        if (fStep <= a_fMaxStep && fRise <= a_fMaxStep - fStep) {
            a_rfStep = fStep - fRise + 0.05f;
        } else {
            a_rfStep = -1.0f;
        }
    }
}

TBOOL ACollisionModel::CollideSweptAABB(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, const TVector4 &a_rcHalfSize, const TVector4 &a_rcDirection,
                                TFLOAT &a_rfTime, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    TBOOL bTurned = TFALSE;
    const TMatrix44 &rMatrix = a_pList->GetBoneMatrix(pMesh->m_iBoneID);
    TBOOL bMoved = rMatrix.GetTranslation().MagnitudeSq() > g_fEpsilon;
    if (rMatrix.m_f11 < 0.99f || rMatrix.m_f22 < 0.99f || rMatrix.m_f33 < 0.99f)
        bTurned = TTRUE;
    a_rfStep = -1.0f;
    TMatrix44 oInverse;
    TVector4 vCenter;
    TVector4 vHalfSize;
    TVector4 vDirection;
    if (bTurned || bMoved)
        oInverse.InvertOrthogonal(rMatrix);
    if (bTurned)
        TMatrix44::RotateVector(vDirection, oInverse, a_rcDirection);
    else
        vDirection = a_rcDirection;
    if (bMoved)
        TMatrix44::TransformVector(vCenter, oInverse, a_rcCenter);
    else
        vCenter = a_rcCenter;
    if (bTurned)
        RotateHalfSize(vHalfSize, a_rcHalfSize, oInverse);
    else
        vHalfSize = a_rcHalfSize;

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    Opcode::CollisionAABB oBox;
    TVector4 vSweptCenter;
    TVector4 vSweptHalfSize;
    TCollision::AABBSweptArea(vCenter, vHalfSize, vDirection, a_rfTime, vSweptCenter, vSweptHalfSize);
    oBox.mCenter = vSweptCenter;
    oBox.mExtents = vSweptHalfSize;
    g_pOpcodeCache->m_oBoxCollider.Collide(g_pOpcodeCache->m_oBoxCache, oBox, *m_pTree);
    if (g_pOpcodeCache->m_oBoxCollider.GetContactStatus()) {
        ATriangleHits oHits;
        ATriangleHits &rHits = oHits;
        TINT iNumFaces = g_pOpcodeCache->m_oBoxCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = g_pOpcodeCache->m_oBoxCollider.GetTouchedPrimitives();
        TVector4 vWorld;
        {
            ATriangleHit aRecords[100];
            TVector4 vSide1;
            TVector4 vSide2;
            for (TINT i = 0; i < iNumFaces; i++) {
                TINT iFace = pFaces[i];
                aRecords[i].m_iGroup = pCollision->GetGroup(iFace);
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[aRecords[i].m_iGroup];
                if (!(rGroup.uiGroupMask & a_uiMask)) {
                    aRecords[i].m_iGroup = -1;
                    continue;
                }
                pCollision->GetTriangle(iFace, aRecords[i].m_apVertices);
                vSide1.Substract(*aRecords[i].m_apVertices[1], *aRecords[i].m_apVertices[0]);
                vSide2.Substract(*aRecords[i].m_apVertices[2], *aRecords[i].m_apVertices[0]);
                aRecords[i].m_vNormal.CrossProduct(vSide1, vSide2);
                aRecords[i].m_vNormal.Normalise();
                aRecords[i].m_fFacing = TVector4::DotProduct3(aRecords[i].m_vNormal, vDirection);
            }
            for (TINT j = 0; j < iNumFaces; j++) {
                if (aRecords[j].m_iGroup < 0 || aRecords[j].m_fFacing >= 0.0f)
                    continue;
                if (a_pFunctor) {
                    TVector4 avCorners[3];
                    if (bMoved) {
                        TMatrix44::TransformVectorBatched(avCorners, rMatrix, aRecords[j].m_apVertices, 3);
                    } else {
                        avCorners[0] = *aRecords[j].m_apVertices[0];
                        avCorners[1] = *aRecords[j].m_apVertices[1];
                        avCorners[2] = *aRecords[j].m_apVertices[2];
                    }
                    if (bTurned) {
                        TMatrix44::RotateVector(vWorld, rMatrix, aRecords[j].m_vNormal);
                        if (a_pFunctor->PreFilterSweptAABBPoly(vWorld, avCorners))
                            continue;
                    } else {
                        if (a_pFunctor->PreFilterSweptAABBPoly(aRecords[j].m_vNormal, avCorners))
                            continue;
                    }
                }
                rHits.Push(aRecords[j]);
            }
        }

        iNumFaces = rHits.Size();
        if (iNumFaces <= 0)
            return TFALSE;
        ATriangleHit *pBest = TNULL;
        TBOOL bHit = TFALSE;
        for (TINT j = 0; j < iNumFaces; j++) {
            ATriangleHit &rRecord = rHits.m_aItems[j];
            TFLOAT fOldTime = a_rfTime;
            if (TCollision::AABBSweptvsTriangle(vCenter, vHalfSize, vDirection, rRecord.m_apVertices, a_rfTime) && a_rfTime < fOldTime) {
                bHit = TTRUE;
                pBest = &rRecord;
                if (a_rfTime < 0.0f) {
                    a_rfTime = 0.0f;
                    break;
                }
            }
        }
        if (bHit) {
            if (bTurned)
                TMatrix44::RotateVector(a_rvNormal, rMatrix, pBest->m_vNormal);
            else
                a_rvNormal = pBest->m_vNormal;
            TVector4 vBottom = vCenter;
            vBottom.y += vHalfSize.y;
            if (a_fMaxStep > 0.0f)
                GetTriangleStepHeight(pBest->m_apVertices, vBottom, a_fMaxStep, a_rfStep, vHalfSize);
            else
                a_rfStep = -1.0f;
            if (a_pFunctor) {
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[pBest->m_iGroup];
                a_pFunctor->HitGroup(rGroup.strName, rGroup.uiGroupMask);
                TVector4 avCorners[3];
                if (bMoved) {
                    TMatrix44::TransformVectorBatched(avCorners, rMatrix, pBest->m_apVertices, 3);
                } else {
                    avCorners[0] = *pBest->m_apVertices[0];
                    avCorners[1] = *pBest->m_apVertices[1];
                    avCorners[2] = *pBest->m_apVertices[2];
                }
                a_pFunctor->AABBSweptHitPoly(avCorners, a_rfTime);
            }
            return TTRUE;
        }
    }
    return TFALSE;
}

// A triangle the moving sphere touches: its collision group, its plane, the
// sphere's distance from the plane and its three corners.
struct ASweptTriangleHit {
    ASweptTriangleHit() {}
    ASweptTriangleHit &operator=(const ASweptTriangleHit &a_rcOther)
    {
        m_iGroup = a_rcOther.m_iGroup;
        m_oPlane = a_rcOther.m_oPlane;
        m_fDistance = a_rcOther.m_fDistance;
        for (TINT i = 0; i < 3; i++)
            m_apVertices[i] = a_rcOther.m_apVertices[i];
        return *this;
    }

    TINT m_iGroup;                                  // 0x0
    TPlane m_oPlane;   // 0x10
    TFLOAT m_fDistance;                             // 0x20
    const TVector4 *m_apVertices[3];                // 0x24
};

// Sorts them by the distance.
struct ASweptTriangleHitSort {
    TINT operator()(const ASweptTriangleHit &a_rcRecord1, const ASweptTriangleHit &a_rcRecord2) const
    {
        TFLOAT fDifference = a_rcRecord1.m_fDistance - a_rcRecord2.m_fDistance;
        if (fDifference > 0.0f)
            return 1;
        if (fDifference < 0.0f)
            return -1;
        return 0;
    }
};

typedef T2Vector<ASweptTriangleHit, 100> ASweptTriangleHitVector;
typedef T2SortedVector<ASweptTriangleHit, ASweptTriangleHitVector, ASweptTriangleHitSort> ASweptTriangleHits;

TBOOL ACollisionModel::CollideSweptSphere(ACollisionModelInstance *a_pList, const TVector4 &a_rcCenter, TFLOAT a_fRadius, const TVector4 &a_rcDirection,
                                TFLOAT &a_rfTime, TVector4 &a_rvNormal, TFLOAT a_fMaxStep, TFLOAT &a_rfStep, TUINT a_uiMask,
                                ACollisionFunctor *a_pFunctor)
{
    a_rfStep = -1.0f;
    TVector4 vStart;
    TVector4 vDirection;
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->GetTransformForBone(pMesh->m_iBoneID, oMatrix);
    TMatrix44 oInverse = oMatrix;
    TBOOL bHit = TFALSE;
    TINT iGroup = -1;
    oInverse.InvertOrthogonal();
    TMatrix44::TransformVector(vStart, oInverse, a_rcCenter);
    TMatrix44::RotateVector(vDirection, oInverse, a_rcDirection);

    TModelCollisionData *pCollision = &m_pModel->m_pCollisionMeshes[m_iMesh];
    g_pOpcodeCache->m_oCapsuleCollider.mFlags &= ~3;
    Ice::LSS oCapsule;
    const TVector4 &rcStart = vStart;
    const TVector4 &rcDirection = vDirection;
    oCapsule.mP0 = rcStart;
    oCapsule.mP1 = rcStart + rcDirection * a_rfTime;
    oCapsule.mRadius = a_fRadius;
    g_pOpcodeCache->m_oCapsuleCollider.Collide(g_pOpcodeCache->m_oCapsuleCache, oCapsule, *m_pTree, TNULL, TNULL);

    ASweptTriangleHits oHits;
    if (g_pOpcodeCache->m_oCapsuleCollider.GetContactStatus()) {
        TVector4 vNormal(0.0f, 0.0f, 0.0f, 1.0f);
        TVector4 vWorld;
        TVector4 vPlaneNormal;
        TFLOAT fStep = -1.0f;
        TINT iCount = g_pOpcodeCache->m_oCapsuleCollider.GetNbTouchedPrimitives();
        const TUINT *pFaces = g_pOpcodeCache->m_oCapsuleCollider.GetTouchedPrimitives();
        if (iCount > 100)
            iCount = 100;

        ASweptTriangleHit oHit;
        TPlane oPlane;
        for (TINT i = 0; i < iCount; i++) {
            TINT iFace = pFaces[i];
            pCollision->GetTriangle(iFace, oHit.m_apVertices);
            oPlane.Set(oHit.m_apVertices[0]->AsVector3(), oHit.m_apVertices[1]->AsVector3(), oHit.m_apVertices[2]->AsVector3());
            oHit.m_oPlane = oPlane;
            oHit.m_iGroup = pCollision->GetGroup(iFace);
            TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[oHit.m_iGroup];
            if (!(rGroup.uiGroupMask & a_uiMask))
                continue;
            if (a_pFunctor) {
                vPlaneNormal = oHit.m_oPlane.m_Normal;
                TMatrix44::RotateVector(vWorld, oMatrix, vPlaneNormal);
                vWorld.Normalise();
                if (a_pFunctor->PreFilterSweptSpherePoly(vWorld))
                    continue;
            }
            if (oHit.m_oPlane.AsVector4().DotProduct3(rcDirection) >= 0.0f)
                continue;
            oHit.m_fDistance = TVector3::DotProduct(rcStart.AsVector3(), oHit.m_oPlane.m_Normal) - oHit.m_oPlane.m_fDistance;
            oHits.Push(oHit);
        }

        TFLOAT fTime = a_rfTime;
        TFLOAT fNearest = g_fMaxFloat;
        TFLOAT fClosest = fNearest;
        iCount = oHits.Size();
        TFLOAT fBottom = rcStart.y + a_fRadius;
        for (TINT j = 0; j < iCount; j++) {
            ASweptTriangleHit &rHit = oHits.m_aItems[j];
            TVector4 vFrom;
            vFrom = rcStart;
            TVector4 vHitNormal;
            TVector4 vAlong;
            vAlong = rcDirection;
            vHitNormal = rHit.m_oPlane.m_Normal;
            TFLOAT fOldTime = a_rfTime;
            if (!TMath::SweptSphereVsTriangle(rcStart, a_fRadius, rcDirection, rHit.m_apVertices, fTime, rHit.m_oPlane,
                                              vHitNormal))
                continue;
            a_rfTime = fTime;
            fTime += 1.0f;
            if (fTime > a_rfTime)
                fTime = a_rfTime;
            if (a_rfTime >= fOldTime)
                continue;
            if (fNearest < a_rfTime)
                continue;

            vNormal.Add(vHitNormal);
            TVector4 vPoint = rcStart + rcDirection * a_rfTime;
            TFLOAT fDistance = rHit.m_oPlane.GetDistance(vPoint);
            if (fClosest > fDistance)
                fClosest = fDistance;
            if (fNearest < a_rfTime)
                continue;

            fNearest = a_rfTime;
            bHit = TTRUE;
            iGroup = rHit.m_iGroup;
            if (a_fMaxStep > 0.0f) {
                const TVector4 *pVertex3 = rHit.m_apVertices[2];
                const TVector4 *pVertex2 = rHit.m_apVertices[1];
                TFLOAT fTop = rHit.m_apVertices[0]->y;
                if (fTop > pVertex2->y)
                    fTop = pVertex2->y;
                if (fTop > pVertex3->y)
                    fTop = pVertex3->y;
                TFLOAT fHeight = fBottom - fTop;
                fStep = fHeight > a_fMaxStep ? -1.0f : fHeight;
            }
        }

        if (bHit) {
            a_rvNormal = vNormal;
            a_rvNormal.Normalise();
            TMatrix44::RotateVector(a_rvNormal, oMatrix, a_rvNormal);
            a_rfStep = fStep;
            if (a_pFunctor) {
                TModelCollisionData::CollGroup &rGroup = pCollision->m_vecCollGroups.Data()[iGroup];
                a_pFunctor->HitGroup(rGroup.strName, rGroup.uiGroupMask);
            }
        }
    }
    return bHit;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped2() TSTRIPPED;
static TFLOAT UnkStripped2()
{
    return 0.0f;
}

TModelCollisionData *ACollisionModel::GetCollisionData()
{
    return &m_pModel->m_pCollisionMeshes[m_iMesh];
}

TVector4 ACollisionModel::GetWorldCenter(ACollisionModelInstance *a_pList)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->GetTransformForBone(pMesh->m_iBoneID, oMatrix);
    const Opcode::CollisionAABB &rBox = m_pTree->GetRootBox();
    TVector4 vCenter(rBox.mCenter.x, rBox.mCenter.y, rBox.mCenter.z);
    TMatrix44::TransformVector(vCenter, oMatrix, vCenter);
    return vCenter;
}

TVector4 ACollisionModel::GetWorldHalfSize(ACollisionModelInstance *a_pList)
{
    TMatrix44 oMatrix;
    TModelCollisionData *pMesh = &m_pModel->m_pCollisionMeshes[m_iMesh];
    a_pList->GetTransformForBone(pMesh->m_iBoneID, oMatrix);
    const Opcode::CollisionAABB &rBox = m_pTree->GetRootBox();
    TVector4 vHalfSize(rBox.mExtents.x, rBox.mExtents.y, rBox.mExtents.z);
    TVector4 vTurned;
    RotateHalfSize(vTurned, vHalfSize, oMatrix);
    return vTurned;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped3() TSTRIPPED;
static TFLOAT UnkStripped3()
{
    return -1.0f;
}

ACollisionModelSet::ACollisionModelSet() : m_pModel(TNULL), m_iNumMeshes(0), m_iFirstMesh(0)
{
}

ACollisionModelSet::~ACollisionModelSet()
{
    TINT iCount = Size();
    for (TINT i = 0; i < iCount; i++)
        delete m_aItems[i];
    Clear();
}

TBOOL ACollisionModelSet::Create(TModel *a_pModel)
{
    m_pModel = a_pModel;
    TBOOL bResult = TTRUE;
    TINT iCount = a_pModel->m_iNumCollisionMeshes;
    for (TINT i = 0; i < iCount; i++) {
        ACollisionModel *pMesh = new ACollisionModel();
        TBOOL bLoaded = pMesh->Create(i, a_pModel);
        bResult = (bResult != 0) & (bLoaded != 0);
        PushBack(pMesh);
    }
    if (iCount > 1) {
        m_iNumMeshes = iCount;
        m_iFirstMesh = 0;
    } else {
        m_iNumMeshes = 1;
        m_iFirstMesh = 0;
    }
    return bResult;
}

