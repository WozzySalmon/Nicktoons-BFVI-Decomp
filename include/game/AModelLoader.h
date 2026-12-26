#ifndef GAME_AMODELLOADER_H
#define GAME_AMODELLOADER_H

#include "toshi/T2DList.h"
#include "toshi/TMaterial.h"
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/TSphere.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class AUVAnimation;
class AWorldMaterial;
class TMaterialLibrary;
class TModel;
class TShader;
class TTextureResourceHAL;
struct TModelLOD;

// A level of detail in the "Header" symbol of a model file (0x20 bytes).
struct AModelFileLOD {
    TINT m_iNumMeshes;    // 0x0
    TINT m_iNumMeshes2;   // 0x4: added to the count by the skin's meshes
    TUINT16 m_uiUnused08; // 0x8: 0 in every model
    TUINT16 m_uiShader;   // 0xA: 0 skin, 2 world
    TUINT32 m_uiUnused0C; // 0xC: mostly 0; else what was in the exporter's memory
    TSphere m_oSphere;    // 0x10
};

// The "Header" symbol of a model file.
struct AModelFileHeader {
    TUINT32 m_uiNumLODs;   // 0x0
    TFLOAT m_fRenderDistance; // 0x4
    AModelFileLOD *m_pLODs; // 0x8
};

// The start of the "Materials" symbol of a model file; its entries follow.
struct AModelFileMaterials {
    TUINT32 m_uiUnused00;    // 0x0: 0 in every model
    TUINT32 m_uiUnused04;    // 0x4: 0 too
    TINT m_iNumEntries;   // 0x8
    TUINT32 m_uiSize;     // 0xC
};

// A material of a model file (0x128 bytes): the names of its textures.
struct AModelFileMaterial {
    // Empty: the static initialiser's bare loop is the table's construction.
    AModelFileMaterial() {}

    TCHAR m_szName[0x48];         // 0x0
    TCHAR m_aszTextures[7][0x20]; // 0x48: 1 is the first, 3 the second
};

// Loads the meshes and materials of the models (0x148 bytes), as in
// OpenToshi. Code in game/AModelLoader.cpp and the three files after it.
class AModelLoader : public TObject, public TSingleton<AModelLoader> {
    TDECLARE_CLASS();

public:
    // A material that is in use, or a free one (0x90 bytes).
    struct MaterialNode : public T2DList<MaterialNode>::Node {
        MaterialNode() {}
        ~MaterialNode() {}

        TMaterial *m_pMaterial;    // 0x8
        TCHAR m_szName[0x40];      // 0xC
        TINT m_iReferenceCount;    // 0x4C
        TCHAR m_szTexture[0x20];   // 0x50
        TCHAR m_szTexture2[0x20];  // 0x70
    };

    AModelLoader();
    virtual ~AModelLoader();

    // TModel's two callbacks for its files.
    static TBOOL AModelLoaderLoadTMDCallback(void *a_pFile, TModel *a_pModel);
    static TBOOL AModelLoaderLoadTRBCallback(TTRB *a_pTRB, TModel *a_pModel);
    TBOOL LoadTRB(TTRB *a_pTRB, TModel *a_pModel);

    // The meshes of a level of detail.
    static void LoadSkinMeshTRB(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileLOD *a_pInfo);
    static void LoadWorldMeshTRB(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileLOD *a_pInfo);

    // Whether the material a_szName of the model file has a texture a_iTexture.
    static TBOOL HasTexture(const TCHAR *a_szName, TINT a_iTexture);
    // Finds or makes the material a_szName with its texture a_iTexture.
    static void GetMaterial(TShader *a_pShader, const TCHAR *a_szName, TMaterial *&a_rpMaterial,
                            TMaterialLibrary *&a_rpLibrary, AUVAnimation *&a_rpAnimation, TINT a_iTexture);
    static void DestroyMaterial(TMaterial *a_pMaterial);
    // Finds the textures of all materials again.
    static void UpdateTextures();

    static AModelFileMaterials ms_oFileMaterials; // the "Materials" symbol of the file being loaded

    TTRB m_oTRB; // 0x8
};

#endif
