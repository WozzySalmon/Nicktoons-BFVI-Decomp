// Unit 0x7F0A3CA0-0x7F0A3DEC: TParticleMaterialManager, as in OpenToshi.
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

void TParticleMaterialManager::Create()
{
    for (TINT i = 0; i < m_iNumMaterials; i++)
        m_pMaterials[i].Create();
}

void TParticleMaterialManager::Destroy()
{
    for (TINT i = 0; i < m_iNumMaterials; i++)
        m_pMaterials[i].Destroy();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
}

TINT TParticleMaterialManager::FindMaterial(const TCHAR *a_szName)
{
    if (a_szName == TNULL)
        return 0;
    for (TINT i = 0; i < m_iNumMaterials; i++) {
        TParticleMaterial *pMaterial = &m_pMaterials[i];
        if (TStringManager::String8CompareNoCase(a_szName, pMaterial->m_szName, -1) == 0)
            return i;
    }
    return 0;
}
