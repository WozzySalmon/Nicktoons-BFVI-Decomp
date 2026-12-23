#ifndef GAME_AWORLDMODEL_H
#define GAME_AWORLDMODEL_H

#include "toshi/TSphere.h"

struct AWorldMeshData;

// The parts of a world's model file, as in OpenBarnyard (AWorld.h there).

// A mesh of a cell with its bounding sphere.
struct AWorldMeshSphere {
    TSphere m_oSphere;       // 0x0
    AWorldMeshData *m_pMesh; // 0x10
};

// A node of a cell's tree of spheres. A branch is followed by its first
// child; a leaf (no m_pRight) by the number and the indices of its meshes.
struct AWorldTreeNode {
    TBOOL IsLeaf() const { return m_pRight == TNULL; }
    TINT GetNumMeshes() const { return *reinterpret_cast<const TINT *>(this + 1); }
    const TINT16 *GetMeshIndices() const { return reinterpret_cast<const TINT16 *>(reinterpret_cast<const TINT *>(this + 1) + 1); }
    AWorldTreeNode *GetLeft() { return this + 1; }

    TSphere m_oSphere;        // 0x0
    AWorldTreeNode *m_pRight; // 0x10
};

struct AWorldCell {
    TUINT8 m_aUnk00[0x84];
    TINT m_iNumMeshes;            // 0x84
    AWorldMeshSphere **m_ppMeshes; // 0x88
    AWorldTreeNode *m_pTree;      // 0x8C
};

struct AWorldModel {
    TINT m_iNumCells;       // 0x0
    AWorldCell **m_ppCells; // 0x4
};

// The "Database" symbol.
struct AWorldDatabase {
    TINT m_iNumModels;       // 0x0
    AWorldModel **m_ppModels; // 0x4
};

#endif
