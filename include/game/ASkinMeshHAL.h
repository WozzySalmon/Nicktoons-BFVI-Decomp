#ifndef GAME_ASKINMESHHAL_H
#define GAME_ASKINMESHHAL_H

#include "game/ASkinShader.h"

// How a vertex group follows the bones (0x10 bytes).
struct ASkinMeshBones {
    TUINT8 m_uiNumBones;  // 0x0
    TUINT8 m_auiBones[3]; // 0x1
    TFLOAT m_afWeights[3]; // 0x4
};

struct ASkinMeshBoneTable {
    TINT16 m_iUnused0;          // 0x0: 0 in every model
    TINT16 m_iCount;         // 0x2
    ASkinMeshBones *m_pBones; // 0x4
};

// A part of a skinned mesh (0x18 bytes): a display list and the matrices it
// uses.
class ASkinMeshEntry {
public:
    void *m_pDisplayList;     // 0x0
    TUINT32 m_uiSize;         // 0x4
    TUINT32 m_uiNumIndices;   // 0x8: how many vertices it draws; not read
    TUINT8 m_auiMatrices[12]; // 0xC: ends with 0xFF
};

// A "LOD%d_Mesh_%d" of a model file.
class ASkinMeshData {
public:
    const void *m_pPositions;   // 0x0
    const void *m_pNormals;     // 0x4: or the colours
    const void *m_pTexCoords;   // 0x8
    ASkinMeshEntry *m_pEntries;  // 0xC
    TINT m_iCount;              // 0x10
    const TCHAR *m_szMaterial;  // 0x14
    ASkinMeshBoneTable *m_pBones; // 0x18
    TUINT8 m_uiPositionFrac;           // 0x1C
    TUINT8 m_uiHasColours;           // 0x1D: 0x80 when it has colours instead of normals
    TUINT8 m_uiHasAlpha;           // 0x1E: 0x80 when they have alpha
    TUINT8 m_uiTexCoordType;           // 0x1F
};

// The GameCube version of the skin shader's mesh (0x20 bytes). Code in
// game/ASkinShaderHAL.cpp.
class ASkinMeshHAL : public ASkinMesh {
    TDECLARE_CLASS();

public:
    ASkinMeshHAL();
    virtual TBOOL Render();
    virtual void OnDestroy();

    TBOOL SetData(void *a_pData);

    ASkinMeshData *m_pData;
    TUINT32 m_iUnused1C;
};

#endif
