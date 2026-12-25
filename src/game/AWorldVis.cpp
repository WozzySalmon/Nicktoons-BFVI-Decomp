// Unit 0x7F1820B0-0x7F183024: draws a terrain model's parts through its
// portals (OpenBarnyard's World/AWorld.cpp and World/AWorldVIS.cpp).
#include <new>
#include "game/AWorldVis.h"
#include "toshi/Helpers.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"

#define FLOAT_MAX 3.4028235e38f

Frustum::Frustum() : iActivePlaneCount(0) {}

void Frustum::Transform(const Frustum &a_rFrustum, const TMatrix44 &a_rMatrix)
{
    for (TINT i = 0; i < 6; i++) {
        FrustumPlane &rPlane = aFrustumPlanes[i];
        const FrustumPlane &rcPlane = a_rFrustum.aFrustumPlanes[i];
        TMatrix44::TransformPlaneOrthogonal(rPlane.oPlane, a_rMatrix, rcPlane.oPlane);
        rPlane.uiClipFlag = rcPlane.uiClipFlag;
    }
}

void Frustum::InitReduce()
{
    iActivePlaneCount = 6;
    for (TINT i = 0; i < iActivePlaneCount; i++)
        apActivePlanes[i] = &aFrustumPlanes[i].oPlane;
}

FrustumIntersectSphereResult Frustum::IntersectSphereReduce(const TSphere &a_rSphere)
{
    for (TINT i = 0; i < iActivePlaneCount;) {
        TPlane *pPlane = apActivePlanes[i];
        TFLOAT fDistance = TVector4::DotProduct3(*(const TVector4 *)&a_rSphere, pPlane->AsVector4()) - pPlane->m_fDistance;
        if (fDistance > a_rSphere.m_fRadius)
            return FISR_NOT_VISIBLE;
        if (-fDistance < a_rSphere.m_fRadius) {
            i++;
        } else {
            iActivePlaneCount--;
            TPlane *pTemp = apActivePlanes[iActivePlaneCount];
            apActivePlanes[iActivePlaneCount] = apActivePlanes[i];
            apActivePlanes[i] = pTemp;
        }
    }
    if (iActivePlaneCount == 0)
        return FISR_ALL_VISIBLE;
    return FISR_PARTIALLY_VISIBLE;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its constant
// is left.
static TSTRIPPED TFLOAT AWorld_Stripped()
{
    return 0.0f;
}

// The box and the matrix aren't used.
void CreatePortalFrustum(Frustum &a_rFrustum, const CullBox &a_rcCullBox, const TMatrix44 &a_rcMatrix)
{
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    a_rFrustum.aFrustumPlanes[0].oPlane = pContext->m_aFrustumPlanes[0];
    a_rFrustum.aFrustumPlanes[1].oPlane = pContext->m_aFrustumPlanes[1];
    a_rFrustum.aFrustumPlanes[2].oPlane = pContext->m_aFrustumPlanes[2];
    a_rFrustum.aFrustumPlanes[3].oPlane = pContext->m_aFrustumPlanes[3];
    a_rFrustum.aFrustumPlanes[4].oPlane = pContext->m_aFrustumPlanes[4];
    a_rFrustum.aFrustumPlanes[5].oPlane = pContext->m_aFrustumPlanes[5];
    a_rFrustum.aFrustumPlanes[0].SetClipFlag(1);
    a_rFrustum.aFrustumPlanes[1].SetClipFlag(2);
    a_rFrustum.aFrustumPlanes[2].SetClipFlag(4);
    a_rFrustum.aFrustumPlanes[3].SetClipFlag(8);
    a_rFrustum.aFrustumPlanes[4].SetClipFlag(16);
    a_rFrustum.aFrustumPlanes[5].SetClipFlag(32);
}

AWorldVis::StackValue *AWorldVis::s_pStack = TNULL;

AWorldVis::AWorldVis() : m_pWorld(TNULL)
{
    m_pCellNodes = TNULL;
    m_iNumBuiltCells = 0;
    m_iNumCellSettings = 0;
    m_fnRender = TNULL;
}

AWorldVis::~AWorldVis()
{
    Destroy();
}

void AWorldVis::Create(World *a_pWorld)
{
    m_pWorld = a_pWorld;
    m_pCellNodes = new CellNode[m_pWorld->m_iNumCells];
    Reset();
}

void AWorldVis::Destroy()
{
    Reset();
    if (m_pCellNodes) {
        delete[] m_pCellNodes;
        m_pCellNodes = TNULL;
    }
}

void AWorldVis::Reset()
{
    for (TINT i = 0; i < m_iNumBuiltCells; i++)
        m_pWorld->m_ppCells[m_pCellNodes[i].iCellIndex]->pNode = TNULL;
    m_iNumBuiltCells = 0;
    m_iNumCellSettings = 0;
}

void AWorldVis::Build(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection, TINT a_iCell)
{
    CullBox oBox;
    TMatrix44 oViewModel = a_rcModelView;
    oViewModel.InvertOrthogonal();
    m_ViewModelPos = oViewModel.GetTranslation3();
    oBox.m_vMin.Set(0.0f, 0.0f);
    oBox.m_vMax.Set((TFLOAT)TRenderInterface::GetSingleton()->GetCurrentDisplayParams()->m_iWidth,
                    (TFLOAT)TRenderInterface::GetSingleton()->GetCurrentDisplayParams()->m_iHeight);
    Build(a_rcModelView, a_rcProjection, a_iCell, oBox);
}

// A portal's corner on the screen.
struct ScreenPoint {
    ScreenPoint() {}

    TFLOAT x;
    TFLOAT y;
    TFLOAT z;
    TFLOAT w;
};

void AWorldVis::Build(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection, TINT a_iCell,
                      const CullBox &a_rcCullBox)
{
    static ScreenPoint s_avPoints[8];

    Cell *pCell = m_pWorld->m_ppCells[a_iCell];
    if (pCell->uiFlags & Cell::FLAGS_BUILDING)
        return;
    pCell->uiFlags |= Cell::FLAGS_BUILDING;

    const TRenderContext::VIEWPORTPARAMS &rcViewport = TRenderInterface::GetSingleton()->GetCurrentContext()->GetViewportParams();
    TFLOAT fWidth = rcViewport.fWidth;
    TFLOAT fHeight = rcViewport.fHeight;
    CellNode *pNode = pCell->pNode;
    if (!pNode) {
        pNode = &m_pCellNodes[m_iNumBuiltCells++];
        pCell->pNode = pNode;
        pNode->iCellIndex = a_iCell;
        pNode->pCellSettings = TNULL;
    }
    CellSettings *pSettings = &m_aCellSettings[m_iNumCellSettings++];
    pSettings->pNext = pNode->pCellSettings;
    pNode->pCellSettings = pSettings;
    pSettings->oCullBox = a_rcCullBox;

    TVector3 vView;
    TVector4 vProjected;
    TVector2 vMin;
    TVector2 vMax;
    TBOOL bAllBehind = TTRUE; // not set again for the next portal
    TBOOL bSkip = TFALSE; // never set
    for (TINT i = 0; i < pCell->m_iNumPortals; i++) {
        CellPortal *pPortal = pCell->m_ppPortals[i];
        TVector3 vToPortal = m_ViewModelPos - pPortal->m_pVertices[0];
        if (TVector3::DotProduct(vToPortal, pPortal->m_vNormal) < 0.0f)
            continue;
        vMin.Set(FLOAT_MAX, FLOAT_MAX);
        vMax.Set(-FLOAT_MAX, -FLOAT_MAX);
        for (TINT j = 0; j < pPortal->m_iNumVertices; j++) {
            ScreenPoint &rPoint = s_avPoints[j];
            TMatrix44::TransformVector(vView, a_rcModelView, pPortal->m_pVertices[j]);
            if (vView.z < 0.1f)
                vView.z = 0.1f;
            else
                bAllBehind = TFALSE;
            TMatrix44::TransformVector(vProjected, a_rcProjection, TVector4(vView.x, vView.y, vView.z, 1.0f));
            TFLOAT fX = vProjected.x / vProjected.w * 0.5f;
            s_avPoints[j].x = fX * fWidth + fWidth * 0.5f;
            s_avPoints[j].y = vProjected.y / vProjected.w * -(fHeight * 0.5f) + fHeight * 0.5f;
            s_avPoints[j].z = 0.0f;
            vMin.x = TMath::Min(vMin.x, rPoint.x);
            vMin.y = TMath::Min(vMin.y, rPoint.y);
            vMax.x = TMath::Max(vMax.x, rPoint.x);
            vMax.y = TMath::Max(vMax.y, rPoint.y);
        }
        if (bAllBehind == TTRUE || vMin.x > a_rcCullBox.m_vMax.x || vMax.x < a_rcCullBox.m_vMin.x ||
            vMin.y > a_rcCullBox.m_vMax.y || vMax.y < a_rcCullBox.m_vMin.y || bSkip == TTRUE)
            continue;
        vMin.x = TMath::Max(vMin.x, a_rcCullBox.m_vMin.x);
        vMax.x = TMath::Min(vMax.x, a_rcCullBox.m_vMax.x);
        vMin.y = TMath::Max(vMin.y, a_rcCullBox.m_vMin.y);
        vMax.y = TMath::Min(vMax.y, a_rcCullBox.m_vMax.y);
        CullBox oBox;
        oBox.m_vMin = vMin;
        oBox.m_vMax = vMax;
        for (TINT j = 0; j < pPortal->m_iNumCells; j++)
            Build(a_rcModelView, a_rcProjection, pPortal->m_piCells[j], oBox);
    }
    pCell->uiFlags &= ~Cell::FLAGS_BUILDING;
}

// Stands in for a function the linker removed (TSTRIPPED). Only its variable is
// left: the file's .sbss has 4 more bytes than its code uses.
static TSTRIPPED TINT AWorldVis_Stripped()
{
    static TINT s_iCounter;
    return s_iCounter++;
}

void AWorldVis::RenderLeafNodeIntersect(CellSphereTreeBranchNode *a_pNode, RenderData *a_pRenderData)
{
    TINT iActivePlaneCount = a_pRenderData->pFrustum->iActivePlaneCount;
    TINT16 *pIndices = a_pNode->GetLeafNode()->GetMeshIndices();
    for (TINT i = 0; i < a_pNode->GetLeafNode()->m_iNumMeshes; i++) {
        CellMeshSphere *pMeshSphere = a_pRenderData->pCell->ppCellMeshSpheres[pIndices[i]];
        TSphere oSphere(pMeshSphere->m_afSphere[0], pMeshSphere->m_afSphere[1], pMeshSphere->m_afSphere[2],
                        pMeshSphere->m_afSphere[3]);
        if (a_pRenderData->pFrustum->IntersectSphereReduce(oSphere) != FISR_NOT_VISIBLE)
            m_fnRender(pMeshSphere, a_pRenderData);
        a_pRenderData->pFrustum->iActivePlaneCount = iActivePlaneCount;
    }
}

void AWorldVis::RenderLeafNode(CellSphereTreeBranchNode *a_pNode, RenderData *a_pRenderData)
{
    TINT16 *pIndices = a_pNode->GetLeafNode()->GetMeshIndices();
    for (TINT i = 0; i < a_pNode->GetLeafNode()->m_iNumMeshes; i++)
        m_fnRender(a_pRenderData->pCell->ppCellMeshSpheres[pIndices[i]], a_pRenderData);
}

// Draws every leaf from a_pNode up to a_pEnd.
inline void AWorldVis::RenderTree(CellSphereTreeBranchNode *a_pNode, CellSphereTreeBranchNode *a_pEnd, RenderData *a_pRenderData)
{
    TINT iActivePlaneCount = a_pRenderData->pFrustum->iActivePlaneCount;
    a_pRenderData->pFrustum->iActivePlaneCount = 0;
    while (a_pNode < a_pEnd) {
        if (a_pNode->IsLeaf()) {
            RenderLeafNode(a_pNode, a_pRenderData);
            a_pNode = a_pNode->GetLeafNode()->End();
        } else {
            a_pNode = a_pNode->GetSubNode();
        }
    }
    a_pRenderData->pFrustum->iActivePlaneCount = iActivePlaneCount;
}

void AWorldVis::RenderTreeIntersectNonRecurse(CellSphereTreeBranchNode *a_pNode, RenderData *a_pRenderData)
{
    CellSphereTreeBranchNode *pLast = a_pNode;
    while (pLast->m_pRight)
        pLast = pLast->m_pRight;

    CellSphereTreeBranchNode oEnd;
    pLast = pLast->GetLeafNode()->End();
    oEnd.m_pRight = pLast;
    StackValue *pStack = s_pStack + 1;
    TINT iDepth = 0;
    oEnd.m_afSphere[0] = 0.0f;
    oEnd.m_afSphere[1] = 0.0f;
    oEnd.m_afSphere[2] = 0.0f;
    oEnd.m_afSphere[3] = 0.0f;
    pStack[-1].iInitialPlaneCount = a_pRenderData->pFrustum->iActivePlaneCount;
    pStack[-1].pNextNode = a_pNode;
    pStack[-1].pPrevNode = &oEnd;
    pStack[0].iInitialPlaneCount = a_pRenderData->pFrustum->iActivePlaneCount;
    pStack[0].pNextNode = a_pNode;
    pStack[0].pPrevNode = &oEnd;
    do {
        CellSphereTreeBranchNode *pNode = pStack[iDepth].pNextNode;
        a_pRenderData->pFrustum->iActivePlaneCount = pStack[iDepth].iInitialPlaneCount;
        if (pNode->IsLeaf()) {
            RenderLeafNodeIntersect(pNode, a_pRenderData);
            iDepth--;
            pStack[iDepth].pNextNode = pStack[iDepth].pNextNode->m_pRight;
        } else {
            TSphere oSphere(pNode->m_afSphere[0], pNode->m_afSphere[1], pNode->m_afSphere[2], pNode->m_afSphere[3]);
            switch (a_pRenderData->pFrustum->IntersectSphereReduce(oSphere)) {
                case FISR_ALL_VISIBLE:
                    RenderTree(pNode, pStack[iDepth].pPrevNode->m_pRight, a_pRenderData);
                // fall through
                case FISR_NOT_VISIBLE:
                    iDepth--;
                    pStack[iDepth].pNextNode = pStack[iDepth].pNextNode->m_pRight;
                    break;
                case FISR_PARTIALLY_VISIBLE:
                    iDepth++;
                    pStack[iDepth].iInitialPlaneCount = a_pRenderData->pFrustum->iActivePlaneCount;
                    pStack[iDepth].pNextNode = pNode->GetSubNode();
                    pStack[iDepth].pPrevNode = pNode;
                    break;
            }
        }
    } while (iDepth >= 0);
}

void AWorldVis::Render(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection)
{
    StackValue aStack[101];
    RenderData oRenderData;
    RenderData *pRenderData = &oRenderData;
    s_pStack = aStack;

    if (m_fnRender) {
        TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
        TMatrix44 oViewModel = a_rcModelView;
        oViewModel.InvertOrthogonal();
        TMatrix44 oProjection;
        TRenderContext::ComputePerspectiveProjection(oProjection, pContext->GetViewportParams(), pContext->GetProjectionParams());
        for (TINT i = 0; i < m_iNumBuiltCells; i++) {
            Frustum oPortalFrustum;
            Frustum oFrustum;
            CellNode &rNode = m_pCellNodes[i];
            Cell *pCell = m_pWorld->m_ppCells[rNode.iCellIndex];
            for (CellSettings *pSettings = pCell->pNode->pCellSettings; pSettings; pSettings = pSettings->pNext) {
                CreatePortalFrustum(oPortalFrustum, pSettings->oCullBox, oProjection);
                oFrustum.Transform(oPortalFrustum, oViewModel);
                pRenderData->pCell = pCell;
                pRenderData->pFrustum = &oFrustum;
                oFrustum.InitReduce();
                RenderTreeIntersectNonRecurse(pCell->pTreeBranchNodes, pRenderData);
            }
        }
    }
}
