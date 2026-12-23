// AModelLoader: reading a model file.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TUtil.h"
#include "game/AModelLoader.h"
#include "game/ASkinShader.h"

const TCHAR *Unk7F17D7D4(const TCHAR *a_szName) __asm__("fn_7F17D7D4");

extern AModelFileMaterials lbl_801153C0 __asm__("lbl_801153C0");
extern AModelFileMaterial s_aFileMaterials[] __asm__("lbl_800ADBC0");

extern "C" void fn_7F024474() {}

extern "C" void fn_7F024478() {}

TBOOL AModelLoader::LoadTRB(TTRB *a_pTRB, TModel *a_pModel)
{
    TUINT32 uiLOD = 0;
    AModelFileHeader *pHeader = static_cast<AModelFileHeader *>(a_pTRB->GetSymbolAddress(Unk7F17D7D4("Header")));
    AModelFileMaterials *pMaterials = static_cast<AModelFileMaterials *>(a_pTRB->GetSymbolAddress(Unk7F17D7D4("Materials")));
    TUtil::MemCopy(s_aFileMaterials, pMaterials + 1, pMaterials->m_uiSize);
    lbl_801153C0 = *pMaterials;
    a_pModel->m_iNumLODs = pHeader->m_uiNumLODs;
    a_pModel->m_fUnk0C = pHeader->m_fUnk04;
    AModelFileLOD *pInfo = pHeader->m_pLODs;
    for (; uiLOD < pHeader->m_uiNumLODs; uiLOD++, pInfo++) {
        TModelLOD *pLOD = &a_pModel->m_LODs[uiLOD];
        pLOD->iNumMeshes = pInfo->m_iNumMeshes;
        pLOD->ppMeshes = static_cast<TMesh **>(TMalloc(pLOD->iNumMeshes * 4, TNULL, TNULL, -1));
        pLOD->m_BoundingSphere.m_Origin.Set(pInfo->m_oSphere.m_Origin.x, pInfo->m_oSphere.m_Origin.y,
                                            pInfo->m_oSphere.m_Origin.z);
        pLOD->m_BoundingSphere.m_fRadius = pInfo->m_oSphere.m_fRadius;
        if (pInfo->m_uiShader == 2) {
            LoadWorldMeshTRB(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        } else {
            if (pInfo->m_uiShader != 0)
                return TFALSE;
            LoadSkinMeshTRB(a_pTRB, a_pModel, uiLOD, pLOD, pInfo);
        }
    }
    return TTRUE;
}
