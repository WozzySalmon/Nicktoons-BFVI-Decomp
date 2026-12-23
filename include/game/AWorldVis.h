#ifndef GAME_AWORLDVIS_H
#define GAME_AWORLDVIS_H

#include "game/AWorld.h"
#include "toshi/T2Array.h"

// Finds and draws the parts of a terrain model that are seen through its
// portals (OpenBarnyard's World/AWorldVIS.h, 0x3C bytes). Code in
// game/Unk7F1820B0.cpp.
class AWorldVis {
public:
    enum { MAX_VISIBLE_CELLS = 1 };

    struct StackValue {
        CellSphereTreeBranchNode *pNextNode; // 0x0
        CellSphereTreeBranchNode *pPrevNode; // 0x4
        TINT iInitialPlaneCount;             // 0x8
    };

    typedef void (*t_RenderCallback)(CellMeshSphere *a_pMeshSphere, RenderData *a_pRenderData);

    AWorldVis();
    ~AWorldVis();

    void Create(World *a_pWorld);
    void Destroy();
    void Reset();
    void Build(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection, TINT a_iCell);
    void Build(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection, TINT a_iCell, const CullBox &a_rcCullBox);
    void RenderLeafNodeIntersect(CellSphereTreeBranchNode *a_pNode, RenderData *a_pRenderData);
    void RenderLeafNode(CellSphereTreeBranchNode *a_pNode, RenderData *a_pRenderData);
    void RenderTree(CellSphereTreeBranchNode *a_pNode, CellSphereTreeBranchNode *a_pEnd, RenderData *a_pRenderData);
    void RenderTreeIntersectNonRecurse(CellSphereTreeBranchNode *a_pNode, RenderData *a_pRenderData);
    // a_rcProjection isn't used.
    void Render(const TMatrix44 &a_rcModelView, const TMatrix44 &a_rcProjection);

    static StackValue *s_pStack;
    // No code uses it; the file's .sbss has 4 more bytes than its code needs.
    static TINT s_iUnk8013639C;

    World *m_pWorld;                                 // 0x0
    T2Array<CellSettings, MAX_VISIBLE_CELLS> m_aCellSettings; // 0x4
    CellNode *m_pCellNodes;                          // 0x1C
    TINT m_iNumBuiltCells;                           // 0x20
    TINT m_iNumCellSettings;                         // 0x24
    TINT m_iUnk28;
    TVector3 m_ViewModelPos;                         // 0x2C
    t_RenderCallback m_fnRender;                     // 0x38
};

#endif
