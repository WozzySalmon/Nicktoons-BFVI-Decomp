// Unit 0x7F0289B8-0x7F028DEC: draws an AModelInstance's model.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AMaterialManager.h"
#include "game/AModelInstance.h"
#include "game/AWorldMeshHAL.h"
#include "game/ASkinMeshHAL.h"
#include "game/AWorldShaderHAL.h"
#include "game/AWorldLight.h"
#include "toshi/TModel.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TSkeleton.h"

void RenderModelInstance(TModelInstance *a_pInstance, void *a_pUserData);

static inline void ClearFlag(AModelInstance *a_pModel, TUINT a_uiFlag) { a_pModel->m_uiFlags &= ~a_uiFlag; }

void RenderModelInstance(TModelInstance *a_pInstance, void *a_pUserData)
{
    AModelInstance *pModel = (AModelInstance *)a_pUserData;
    TModel *pTModel = a_pInstance->GetModel();
    TSkeletonInstance *pSkeleton = a_pInstance->m_pSkeletonInstance;
    if (pSkeleton->GetAnimationCount() != 0)
        pSkeleton->UpdateState(TFALSE);
    TModelLOD &rLOD = pTModel->m_LODs[a_pInstance->m_iCurrentLOD];
    if (rLOD.iNumMeshes > 0) {
        TBOOL bWorld = TFALSE;
        TBOOL bSkin = TFALSE;
        if (pModel->IsFlagged(AModelInstance::FLAG_FindShader)) {
            bWorld = rLOD.ppMeshes[0]->IsExactly(&AWorldMeshHAL::ms_oClass);
            // The PS2 version has a third flag here (0x80), for a mesh that is neither.
            bSkin = !bWorld && rLOD.ppMeshes[0]->IsExactly(&ASkinMeshHAL::ms_oClass) == TTRUE;
            if (bWorld)
                pModel->m_uiFlags |= AModelInstance::FLAG_WorldShader;
            else if (bSkin)
                pModel->m_uiFlags |= AModelInstance::FLAG_SkinShader;
            ClearFlag(pModel, AModelInstance::FLAG_FindShader);
        } else if (pModel->IsFlagged(AModelInstance::FLAG_WorldShader)) {
            bWorld = TTRUE;
        } else if (pModel->IsFlagged(AModelInstance::FLAG_SkinShader)) {
            bSkin = TTRUE;
        }
        TRenderInterface::ms_pSingleton->GetCurrentContext()->m_pCurrentSkeletonInstance = pSkeleton;
        TBOOL bScaled = pModel->m_vScale.x != 1.0f || pModel->m_vScale.y != 1.0f || pModel->m_vScale.z != 1.0f || pModel->m_vScale.w != 1.0f;
        TMatrix44 oModelView;
        if (bScaled) {
            TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
            oModelView = pContext->m_oModelViewMatrix;
            TMatrix44 oScaled = oModelView;
            oScaled.Scale(pModel->m_vScale);
            pContext->SetModelViewMatrix(oScaled);
        }
        if (bWorld) {
            ((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_bNoInstance = TFALSE;
            AMaterialManager::ms_pSingleton->UpdateUVs(a_pInstance);
        }
        if (pModel->m_uiFlags & AModelInstance::FLAG_OwnLight)
            pModel->ApplyOwnLight();
        else if (AWorldLight::ms_pSingleton)
            pModel->ApplyWorldLight();
        if (pModel->m_uiFlags & AModelInstance::FLAG_OwnAmbient)
            pModel->ApplyOwnAmbient();
        else if (AWorldLight::ms_pSingleton)
            pModel->ApplyWorldAmbient();
        TMaterial *pMaterial = TNULL;
        TBOOL bOtherMaterial = TFALSE;
        if (bSkin && pModel->IsFlagged(AModelInstance::FLAG_OtherMaterial))
            bOtherMaterial = TTRUE;
        for (TINT i = 0; i < rLOD.iNumMeshes; i++) {
            ASkinMesh *pMesh = (ASkinMesh *)rLOD.ppMeshes[i];
            if (bOtherMaterial) {
                pMaterial = pMesh->m_pMaterial;
                pMesh->m_pMaterial = pMesh->m_pOwnMaterial;
            }
            pMesh->Render();
            if (bOtherMaterial)
                pMesh->m_pMaterial = pMaterial;
        }
        if (bWorld)
            ((AWorldShaderHAL *)AWorldShader::GetSingleton())->m_bNoInstance = TTRUE;
        if (bScaled)
            TRenderInterface::ms_pSingleton->GetCurrentContext()->SetModelViewMatrix(oModelView);
    }
}
