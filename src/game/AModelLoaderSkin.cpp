// AModelLoader: the skinned meshes of a model file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"
#include "game/AModelLoader.h"
#include "game/ASkinMeshHAL.h"
#include "game/ASkinShader.h"
#include "game/TTextureFactoryHAL.h"


extern TTextureFactoryHAL *lbl_80135748 __asm__("lbl_80135748");

void AModelLoader::LoadSkinMeshTRB(TTRB *a_pTRB, TModel *a_pModel, TINT a_iLOD, TModelLOD *a_pLOD, AModelFileLOD *a_pInfo)
{
    TINT iNumMeshes = a_pInfo->m_iNumMeshes + a_pInfo->m_iNumMeshes2;
    ASkinShader *pShader = ASkinShader::ms_pSingleton;
    TTextureFactoryHAL *pTextures = lbl_80135748;
    for (TINT iMesh = 0; iMesh < iNumMeshes; iMesh++) {
        TCHAR szName[0x80];
        TStringManager::String8Format(szName, 0x80, "LOD%d_Mesh_%d", a_iLOD, iMesh);
        ASkinMeshData *pData = static_cast<ASkinMeshData *>(a_pTRB->GetSymbolAddress(TModel::TranslateSymbolName(szName)));
        ASkinMesh *pMesh = pShader->CreateMesh(TNULL);
        static_cast<ASkinMeshHAL *>(pMesh)->SetData(pData);

        TMaterial *pMaterial = TNULL;
        TMaterial *pMaterial2 = TNULL;
        TMaterialLibrary *pLibrary = TNULL;
        AUVAnimation *pAnimation = TNULL;
        if (HasTexture(pData->m_szMaterial, 3))
            GetMaterial(pShader, pData->m_szMaterial, pMaterial2, pLibrary, pAnimation, 3);
        GetMaterial(pShader, pData->m_szMaterial, pMaterial, pLibrary, pAnimation, 1);
        ASkinMaterial *pUsed = static_cast<ASkinMaterial *>(pMaterial);
        if (pUsed == TNULL) {
            pUsed = pShader->CreateMaterial(TNULL);
            pUsed->Create(0);
            pUsed->SetFlags(1, TFALSE);
            pUsed->SetTexture(0, pTextures->m_pChecker);
            pUsed->SetTextureNum(1);
        }
        pMesh->m_pMaterial = pUsed;
        pMesh->m_pOwnMaterial = pMaterial2;
        a_pLOD->ppMeshes[iMesh] = pMesh;
    }
}
