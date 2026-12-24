// Unit 0x7F0A404C-0x7F0A42D4: TParticleModel, as in OpenToshi.
#include <new>
#include "toshi/TEmptyName.h"
#include "game/ASysShader.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TMath.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRandom.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/TModelSceneObject.h"

void TParticleModel::Create(const TCHAR *a_szFolder)
{
    TCHAR szFile[256];
    TStringManager::String8Format(szFile, sizeof(szFile), "%s%s", a_szFolder, m_szName);
    m_pModel = new TManagedModel();
    m_pModel->Create(szFile);
    m_pInstance = m_pModel->CreateSceneObject(szFile);
}

void TParticleModel::Destroy()
{
    if (m_pInstance)
        delete m_pInstance;
    m_pInstance = TNULL;
    if (m_pModel)
        delete m_pModel;
    m_pModel = TNULL;
}

void TParticleModelManager::Create(const TCHAR *a_szFolder)
{
    m_pLibrary = TNULL;
    if (m_iNumModels > 0) {
        TCHAR szFile[256];
        TStringManager::String8Format(szFile, sizeof(szFile), "%s%s", a_szFolder, m_szLibrary);
        m_pLibrary = TRenderInterface::ms_pSingleton->m_oKeyframeLibraryManager.LoadLibrary(szFile);
    }
    for (TINT i = 0; i < m_iNumModels; i++)
        m_pModels[i].Create(a_szFolder);
}

void TParticleModelManager::Destroy()
{
    for (TINT i = 0; i < m_iNumModels; i++)
        m_pModels[i].Destroy();
    if (m_pLibrary) {
        TRenderInterface::ms_pSingleton->m_oKeyframeLibraryManager.UnloadLibrary(m_pLibrary);
        m_pLibrary = TNULL;
    }
}

TINT TParticleModelManager::FindModel(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        return -1;
    for (TINT i = 0; i < m_iNumModels; i++) {
        if (TStringManager::String8CompareNoCase(m_pModels[i].m_szName, a_szName, -1) == 0)
            return i;
    }
    return -1;
}
