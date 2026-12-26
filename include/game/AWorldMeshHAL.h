#ifndef GAME_AWORLDMESHHAL_H
#define GAME_AWORLDMESHHAL_H

#include "game/AWorldShader.h"
#include "toshi/TVector3.h"

struct CellMeshSphere;
class AWorldMeshHAL;

// A mesh of a world's cell as it is in the model file (OpenBarnyard's
// CellMesh): the vertices and the display list that draws them.
struct AWorldMeshData {
    void Draw();

    AWorldMeshHAL *m_pMesh;    // 0x0: the mesh that is made of it
    TFLOAT m_fX;               // 0x4: where it is
    TFLOAT m_fY;               // 0x8
    TFLOAT m_fZ;               // 0xC
    TFLOAT m_fRadius;          // 0x10: of the sphere around it; not read
    const void *m_pPositions;  // 0x14
    const void *m_pTexCoords;  // 0x18
    const void *m_pColours;    // 0x1C
    CellMeshSphere *m_pSphere; // 0x20: the one that has this mesh; not read
    void *m_pDisplayList;      // 0x24
    TUINT32 m_uiDisplayListSize; // 0x28
    const TCHAR *m_szMaterial; // 0x2C
    TUINT32 m_uiNumIndices;    // 0x30: how many vertices the display list draws; not read
    TUINT8 m_uiPositionFrac;          // 0x34
    TUINT8 m_uiPositionType;          // 0x35
    TUINT8 m_uiHasAlpha;          // 0x36: 0x80 when the vertices' colours have alpha
    TUINT8 m_uiTexCoordType;          // 0x37
};

// The GameCube version of the world shader's mesh (0x20 bytes). Code in
// game/AWorldShaderHAL.cpp.
class AWorldMeshHAL : public AWorldMesh {
    TDECLARE_CLASS();

public:
    AWorldMeshHAL();
    virtual TBOOL Render();
    virtual void OnDestroy();

    TBOOL Create(AWorldMeshData *a_pData);
    // 2 when the vertices' colours have alpha.
    TINT GetColourType() const TSTRIPPED;
    void ClearFlags(TINT a_iFlags) TSTRIPPED;

    AWorldMeshData *m_pData; // 0x18
    TUINT8 m_uiFlags;        // 0x1C
};

inline void AWorldMeshHAL::ClearFlags(TINT a_iFlags) { m_uiFlags &= ~a_iFlags; }

inline TINT AWorldMeshHAL::GetColourType() const
{
    TINT iType = m_pData->m_uiHasAlpha;
    if (iType & 0x80)
        iType = 2;
    else
        iType = 1;
    return iType;
}

#endif
