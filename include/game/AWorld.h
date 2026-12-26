#ifndef GAME_AWORLD_H
#define GAME_AWORLD_H

#include "toshi/TMatrix44.h"
#include "toshi/TPlane.h"
#include "toshi/TSphere.h"
#include "toshi/TVector2.h"

// A terrain model's own visibility data: rooms ("cells") joined by portals,
// each room with a tree of spheres around its meshes. The names are
// OpenBarnyard's (World/AWorld.h); its portals aren't known there.

struct AWorldMeshData;

// A rectangle on the screen.
struct CullBox {
    TVector2 m_vMin; // 0x0
    TVector2 m_vMax; // 0x8
};

// One way a cell is seen: the part of the screen it shows in.
struct CellSettings {
    CellSettings() {}

    CellSettings *pNext; // 0x0
    CullBox oCullBox;    // 0x4
    TINT Unknown;        // 0x14
};

// A cell that is seen.
struct CellNode {
    TINT iCellIndex;             // 0x0
    CellSettings *pCellSettings; // 0x4
    TINT Unknown;                // 0x8
};

struct FrustumPlane {
    FrustumPlane() : uiClipFlag(0) {}

    void SetClipFlag(TUINT32 a_uiClipFlag) { uiClipFlag = a_uiClipFlag; }

    TPlane oPlane;      // 0x0
    TUINT32 uiClipFlag; // 0x10
};

enum FrustumIntersectSphereResult {
    FISR_ALL_VISIBLE,
    FISR_NOT_VISIBLE,
    FISR_PARTIALLY_VISIBLE
};

class Frustum {
public:
    Frustum();

    void Transform(const Frustum &a_rFrustum, const TMatrix44 &a_rMatrix);
    void InitReduce();
    FrustumIntersectSphereResult IntersectSphereReduce(const TSphere &a_rSphere);

    TUINT16 aUnused[6];             // 0x0
    FrustumPlane aFrustumPlanes[6]; // 0x10
    TPlane *apActivePlanes[6];      // 0xD0
    TINT iActivePlaneCount;         // 0xE8
};

struct CellMeshSphere {
    TFLOAT m_afSphere[4];        // 0x0: the centre and the radius
    AWorldMeshData *m_pCellMesh; // 0x10
};

struct CellSphereTreeBranchNode;

// Follows its CellSphereTreeBranchNode; the mesh indices follow it.
struct CellSphereTreeLeafNode {
    TINT16 *GetMeshIndices() { return (TINT16 *)(this + 1); }
    TINT16 GetMeshIndex(TINT a_iIndex) { return GetMeshIndices()[a_iIndex]; }
    CellSphereTreeBranchNode *End()
    {
        TUINT uiEnd = (TUINT)(this + 1);
        uiEnd += m_iNumMeshes * 2;
        return (CellSphereTreeBranchNode *)((uiEnd + 3) & ~3);
    }

    TINT m_iNumMeshes; // 0x0
};

struct CellSphereTreeBranchNode {
    TBOOL IsLeaf() const { return m_pRight == TNULL; }
    CellSphereTreeLeafNode *GetLeafNode() { return (CellSphereTreeLeafNode *)(this + 1); }
    CellSphereTreeBranchNode *GetSubNode() { return this + 1; }

    TFLOAT m_afSphere[4];               // 0x0: the centre and the radius
    CellSphereTreeBranchNode *m_pRight; // 0x10
};

// An opening in a cell and the cells behind it.
struct CellPortal {
    TINT m_iUnused0;
    TINT m_iNumCells;     // 0x4
    TINT *m_piCells;      // 0x8
    TVector3 m_vNormal;   // 0xC
    TINT m_iNumVertices;  // 0x18
    TVector3 *m_pVertices; // 0x1C
};

struct Cell {
    enum FLAGS { FLAGS_BUILDING = 1 };

    TUINT32 uiFlags;                            // 0x0
    TUINT32 m_auiUnused04[27];                  // 0x4: 0 in every file
    TINT m_iNumPortals;                         // 0x70
    CellPortal **m_ppPortals;                   // 0x74
    TUINT32 m_auiUnused78[2];                   // 0x78: 0 in every file
    CellNode *pNode;                            // 0x80
    TUINT32 uiNumMeshes;                        // 0x84
    CellMeshSphere **ppCellMeshSpheres;         // 0x88
    CellSphereTreeBranchNode *pTreeBranchNodes; // 0x8C
};

struct World {
    TINT m_iNumCells; // 0x0
    Cell **m_ppCells; // 0x4
};

// "Database" in a terrain model's file.
struct WorldDatabase {
    TINT m_iNumWorlds;  // 0x0
    World **m_ppWorlds; // 0x4
};

struct RenderData {
    Cell *pCell;       // 0x0
    Frustum *pFrustum; // 0x4
};

#endif
