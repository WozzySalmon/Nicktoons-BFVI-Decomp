// AInstanceRenderer, which draws one model many times in a frame.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AModelInstance.h"
#include "game/AWorldMaterialHAL.h"
#include "game/AInstanceRenderer.h"
#include "toshi/TMaterial.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMesh.h"
#include "toshi/TModel.h"
#include "game/AModelFactory.h"
#include "toshi/TModelSceneObject.h"
#include <string.h>


AInstanceRenderer *AInstanceRenderer::ms_pSingleton = TNULL;

AInstanceRenderer::AInstanceRenderer() : m_iNumModels(0)
{
    ms_pSingleton = this;
    for (TINT i = 0; i < MAX_SMALL_BUFFERS; i++) {
        m_aBuffers[i].m_ppTransforms = new const TMatrix44 *[SMALL_BUFFER_SIZE];
        m_aBuffers[i].m_pOpacities = new TFLOAT[SMALL_BUFFER_SIZE];
        m_aBuffers[i].m_pColours = new TUINT32[SMALL_BUFFER_SIZE];
        m_aBuffers[i].m_ppPositions = new const TVector4 *[SMALL_BUFFER_SIZE];
        m_aBuffers[i].m_uiType = BUFFERTYPE_Small;
    }
    for (TINT i = MAX_SMALL_BUFFERS; i < MAX_BUFFERS; i++) {
        m_aBuffers[i].m_ppTransforms = new const TMatrix44 *[LARGE_BUFFER_SIZE];
        m_aBuffers[i].m_pOpacities = new TFLOAT[LARGE_BUFFER_SIZE];
        m_aBuffers[i].m_pColours = new TUINT32[LARGE_BUFFER_SIZE];
        m_aBuffers[i].m_ppPositions = new const TVector4 *[LARGE_BUFFER_SIZE];
        m_aBuffers[i].m_uiType = BUFFERTYPE_Large;
    }
}

AInstanceRenderer::~AInstanceRenderer()
{
    ms_pSingleton = TNULL;
    for (TINT i = 0; i < m_iNumModels; i++) {
    }
    for (TINT i = 0; i < MAX_BUFFERS; i++) {
        delete[] m_aBuffers[i].m_ppTransforms;
        delete[] m_aBuffers[i].m_pOpacities;
        delete[] m_aBuffers[i].m_ppPositions;
        delete[] m_aBuffers[i].m_pColours;
    }
}

TINT AInstanceRenderer::AddModel(const TCHAR *a_szName)
{
    TINT iModel = m_iNumModels;
    for (TINT i = 0; i < m_iNumModels; i++) {
        if (m_aModels[i].m_uiNumRefs != 0) {
            if (stricmp(a_szName, m_aModels[i].m_szName) == 0) {
                m_aModels[i].m_uiNumRefs++;
                return i;
            }
        } else if (i < iModel)
            iModel = i;
    }
    Model &rModel = m_aModels[iModel];
    rModel.m_pInstance = AModelFactory::ms_pSingleton->CreateInstance(a_szName, 1);
    rModel.m_pInstance->m_uiFlags &= ~0x1000;
    strcpy(rModel.m_szName, a_szName);
    rModel.m_uiMaxCount = SMALL_BUFFER_SIZE;
    rModel.m_pBuffer = AllocateBuffer(BUFFERTYPE_Small);
    rModel.m_uiNumRefs = 1;
    if (iModel == m_iNumModels)
        m_iNumModels = iModel + 1;
    return iModel;
}

void AInstanceRenderer::RemoveModel(TINT a_iModel)
{
    Model &rModel = m_aModels[a_iModel];
    if (--rModel.m_uiNumRefs == 0) {
        AModelFactory::ms_pSingleton->DestroyInstance(rModel.m_pInstance);
        rModel.m_uiMaxCount = 0;
        FreeBuffer(rModel.m_pBuffer);
        rModel.m_pBuffer = TNULL;
        rModel.m_uiCount = 0;
        m_iNumModels = 0;
        for (TINT i = 0; i < MAX_MODELS; i++) {
            if (m_aModels[i].m_uiNumRefs != 0)
                m_iNumModels = i + 1;
        }
    }
}

void AInstanceRenderer::Add(TINT a_iModel, const TMatrix44 *a_pTransform, const TVector4 *a_pPosition, TFLOAT a_fOpacity, TUINT32 a_uiColour)
{
    Model &rModel = m_aModels[a_iModel];
    if (rModel.m_uiCount >= rModel.m_uiMaxCount) {
        if (rModel.m_pBuffer->m_uiType == BUFFERTYPE_Large)
            return;
        Buffer *pBuffer = AllocateBuffer(BUFFERTYPE_Large);
        for (TINT i = 0; i < rModel.m_uiCount; i++) {
            pBuffer->m_ppTransforms[i] = rModel.m_pBuffer->m_ppTransforms[i];
            pBuffer->m_ppPositions[i] = rModel.m_pBuffer->m_ppPositions[i];
            pBuffer->m_pOpacities[i] = rModel.m_pBuffer->m_pOpacities[i];
            pBuffer->m_pColours[i] = rModel.m_pBuffer->m_pColours[i];
        }
        FreeBuffer(rModel.m_pBuffer);
        rModel.m_pBuffer = pBuffer;
        rModel.m_uiMaxCount = LARGE_BUFFER_SIZE;
    }
    rModel.m_pBuffer->m_ppTransforms[rModel.m_uiCount] = a_pTransform;
    rModel.m_pBuffer->m_ppPositions[rModel.m_uiCount] = a_pPosition;
    rModel.m_pBuffer->m_pOpacities[rModel.m_uiCount] = a_fOpacity;
    rModel.m_pBuffer->m_pColours[rModel.m_uiCount] = a_uiColour;
    rModel.m_uiCount++;
}

void AInstanceRenderer::Render()
{
    for (TINT i = 0; i < m_iNumModels; i++) {
        if (m_aModels[i].m_uiCount != 0) {
            RenderModel(m_aModels[i].m_pInstance, m_aModels[i].m_pBuffer, m_aModels[i].m_uiCount);
            m_aModels[i].m_uiCount = 0;
        }
    }
}

void AInstanceRenderer::RenderModel(AModelInstance *a_pInstance, Buffer *a_pBuffer, TINT a_iCount)
{
    const TMatrix44 *pLast = TNULL;
    a_pInstance->SetUseOwnAmbient(TTRUE);
    TMatrix44 oTransform;
    for (TINT i = 0; i < a_iCount; i++) {
        if (pLast != a_pBuffer->m_ppTransforms[i]) {
            oTransform.AsBasisVector4(BASISVECTOR_RIGHT) = a_pBuffer->m_ppTransforms[i]->AsBasisVector4(BASISVECTOR_RIGHT);
            oTransform.AsBasisVector4(BASISVECTOR_UP) = a_pBuffer->m_ppTransforms[i]->AsBasisVector4(BASISVECTOR_UP);
            oTransform.AsBasisVector4(BASISVECTOR_FORWARD) = a_pBuffer->m_ppTransforms[i]->AsBasisVector4(BASISVECTOR_FORWARD);
        }
        pLast = a_pBuffer->m_ppTransforms[i];
        oTransform.SetTranslation(*a_pBuffer->m_ppPositions[i]);
        a_pInstance->SetMatrix(oTransform);
        a_pInstance->m_pSceneObject->SetOpacity(a_pBuffer->m_pOpacities[i]);
        a_pInstance->SetAmbientColour(a_pBuffer->m_pColours[i]);
        a_pInstance->CullAndRender(a_pInstance->m_pSceneObject);
    }
}

AInstanceRenderer::Buffer *AInstanceRenderer::AllocateBuffer(TINT a_eType)
{
    switch (a_eType) {
    case BUFFERTYPE_Small:
        for (TINT i = 0; i < MAX_SMALL_BUFFERS; i++) {
            if (!m_aBuffers[i].m_bUsed) {
                m_aBuffers[i].m_bUsed = TTRUE;
                return &m_aBuffers[i];
            }
        }
        break;
    case BUFFERTYPE_Large:
        for (TINT i = MAX_SMALL_BUFFERS; i < MAX_BUFFERS; i++) {
            if (!m_aBuffers[i].m_bUsed) {
                m_aBuffers[i].m_bUsed = TTRUE;
                return &m_aBuffers[i];
            }
        }
        break;
    }
    return TNULL;
}

void AInstanceRenderer::FreeBuffer(Buffer *a_pBuffer)
{
    for (TINT i = 0; i < MAX_BUFFERS; i++) {
        if (a_pBuffer == &m_aBuffers[i]) {
            m_aBuffers[i].m_bUsed = TFALSE;
            return;
        }
    }
}

void AInstanceRenderer::SetMaterials(TINT a_iModel)
{
    TModel *pModel = m_aModels[a_iModel].m_pInstance->m_pSceneObject->m_pModelInstance->m_pModel;
    TINT iNumLODs = pModel->m_iNumLODs;
    for (TINT i = 0; i < iNumLODs; i++) {
        TModelLOD &rLOD = pModel->m_LODs[i];
        TINT iNumMeshes = rLOD.iNumMeshes;
        for (TINT j = 0; j < iNumMeshes; j++) {
            TMaterial *pMaterial = rLOD.ppMeshes[j]->m_pMaterial;
            if (pMaterial->GetClass()->IsA(&AWorldMaterialHAL::ms_oClass))
                ((AWorldMaterialHAL *)pMaterial)->m_aiStageModes[0] = AWorldMaterialHAL::STAGE_Instanced;
        }
    }
}

// Stands in for a function the linker removed (TSTRIPPED). Only its string is
// left.
static TSTRIPPED const TCHAR *AInstanceRenderer_Stripped()
{
    return "ws_";
}
