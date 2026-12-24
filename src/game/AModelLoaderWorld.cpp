// AModelLoader: the world's meshes of a model file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TModel.h"
#include "game/AModelLoader.h"
#include "game/AWorldMeshHAL.h"
#include "game/AWorldModel.h"
#include "game/AWorldShader.h"
#include "game/TTextureFactoryHAL.h"


extern TTextureFactoryHAL *lbl_80135748 __asm__("lbl_80135748");

static TINT s_iMeshIndex __asm__("lbl_801361BC");

// The cell whose tree is loaded.
struct AWorldCellRef {
    AWorldCellRef(AWorldCell *a_pCell, TINT a_iUnk4) : m_pCell(a_pCell), m_iUnk4(a_iUnk4) {}

    AWorldCell *m_pCell; // 0x0
    TINT m_iUnk4;        // 0x4: never read
};

// Makes the meshes of a_pNode and the nodes under it (OpenBarnyard's
// LoadTreeIntersect).
static void LoadTreeIntersect(AWorldTreeNode *a_pNode, const AWorldCellRef &a_rCell, TModelLOD *a_pLOD)
{
    AWorldShader *pShader = AWorldShader::ms_pSingleton;
    TTextureFactoryHAL *pTextures = lbl_80135748;
    if (a_pNode->IsLeaf()) {
        const TINT16 *pIndices = a_pNode->GetMeshIndices();
        for (TINT i = 0; i < a_pNode->GetNumMeshes(); i++) {
            AWorldMeshData *pData = a_rCell.m_pCell->m_ppMeshes[pIndices[i]]->m_pMesh;
            AWorldMeshHAL *pMesh = static_cast<AWorldMeshHAL *>(pShader->CreateMesh(TNULL));
            pMesh->Create(pData);
            pData->m_pMesh = pMesh;

            TMaterial *pMaterial = TNULL;
            TMaterialLibrary *pLibrary = TNULL;
            AUVAnimation *pAnimation = TNULL;
            AModelLoader::GetMaterial(pShader, pData->m_szMaterial, pMaterial, pLibrary, pAnimation, 1);
            pMesh->m_pLibrary = pLibrary;
            pMesh->m_pAnimation = pAnimation;

            AWorldMaterial *pUsed = static_cast<AWorldMaterial *>(pMaterial);
            if (pUsed == TNULL) {
                pUsed = pShader->CreateMaterial(TNULL);
                pUsed->Create(0);
                pUsed->SetFlags(1, TFALSE);
                pUsed->SetTexture(0, pTextures->m_pChecker);
                pUsed->SetTextureNum(1);
            }
            if (pMesh->GetColourType() == 2 && pUsed->m_eBlendMode == 0)
                pUsed->SetBlendMode(10, 0);
            pMesh->m_pMaterial = pUsed;
            a_pLOD->ppMeshes[s_iMeshIndex] = pMesh;
            s_iMeshIndex++;
        }
    } else {
        LoadTreeIntersect(a_pNode->GetLeft(), a_rCell, a_pLOD);
        LoadTreeIntersect(a_pNode->m_pRight, a_rCell, a_pLOD);
    }
}

void AModelLoader::LoadWorldMeshTRB(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileLOD *a_pInfo)
{
    s_iMeshIndex = 0;
    AWorldDatabase *pDatabase = static_cast<AWorldDatabase *>(a_pModel->m_pTRB->GetSymbolAddress(TModel::TranslateSymbolName("Database")));
    for (TINT i = 0; i < pDatabase->m_iNumModels; i++) {
        AWorldModel *pModel = pDatabase->m_ppModels[i];
        TINT iNumCells = pModel->m_iNumCells;
        for (TINT j = 0; j < iNumCells; j++) {
            AWorldCell *pCell = pModel->m_ppCells[j];
            TINT iUnk4 = 0;
            LoadTreeIntersect(pCell->m_pTree, AWorldCellRef(pCell, iUnk4), a_pLOD);
        }
    }
}
