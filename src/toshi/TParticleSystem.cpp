// Unit 0x7F0A4938-0x7F0A75D8: TParticleSystem, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ASysShader.h"
#include "game/AMaterialLibraryManagerList.h"
#include "toshi/TResetMonitor.h"
#include "toshi/TGenericParticles.h"
#include "toshi/TParticleEffect.h"
#include "toshi/TParticleMaterial.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticleModel.h"
#include "toshi/TParticleSystem.h"
#include "toshi/TRenderContext.h"
#include "toshi/TRenderGCInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/TTestParticles.h"
#include "toshi/TTRB.h"

TParticleSystem *TParticleSystem::s_pCreatingSystem = TNULL;
TINT g_iUnusedParticleSystem0 = 0;
TINT g_iUnusedParticleSystem1 = 0;
TParticleSystem *TParticleSystem::s_pSingleton = TNULL;

// The static members of the five buffer types. TGenericParticles.cpp has the index
// constants of the first four as well, and those are the ones the code uses.
template TSharedBuffer<TFLOAT, 32>::TNode *TSharedBuffer<TFLOAT, 32>::ms_pNodes;
template TINT TSharedBuffer<TFLOAT, 32>::ms_iNumNodes;
template TSharedBuffer<TVector4, 32>::TNode *TSharedBuffer<TVector4, 32>::ms_pNodes;
template TINT TSharedBuffer<TVector4, 32>::ms_iNumNodes;
template TSharedBuffer<TUINT8, 32>::TNode *TSharedBuffer<TUINT8, 32>::ms_pNodes;
template TINT TSharedBuffer<TUINT8, 32>::ms_iNumNodes;
template TSharedBuffer<TUINT32, 32>::TNode *TSharedBuffer<TUINT32, 32>::ms_pNodes;
template TINT TSharedBuffer<TUINT32, 32>::ms_iNumNodes;
template TSharedBuffer<TQuaternion, 32>::TNode *TSharedBuffer<TQuaternion, 32>::ms_pNodes;
template TINT TSharedBuffer<TQuaternion, 32>::ms_iNumNodes;
template TINT TSharedBuffer<TFLOAT, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TFLOAT, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TVector4, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TVector4, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TUINT8, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TUINT8, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TUINT32, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TUINT32, 32>::ms_iSubIndexMask;
template TINT TSharedBuffer<TQuaternion, 32>::ms_iMainIndexShift;
template TINT TSharedBuffer<TQuaternion, 32>::ms_iSubIndexMask;

TParticleSystem::ACreateData::ACreateData()
{
    m_iMaxFloats = 16000;
    m_iMaxVec4s = 16000;
    m_iMaxQuaternions = 4096;
    m_iMaxUChars = 16000;
    m_iMaxUInts = 12096;
    m_iMaxEffectInstances = 128;
}

TParticleSystem::TParticleSystem(const ACreateData &a_rcCreateData)
    : m_pTRB(TNULL), m_pTexturesTRB(TNULL), m_pAllocedParticleNodes(TNULL), m_pLockedMeshes(TNULL), m_piMaterialParticles(TNULL), m_piMaterialVerts(TNULL), m_piUnusedPerModel(TNULL), m_piUnusedPair(TNULL)
{
    s_pSingleton = this;
    m_iDetail = -1;
    m_fLODStart = 0.7f;
    m_iMaxParticles = 2000;
    m_fnTexturesLoaded = TNULL;
    m_fnTexturesDestroyed = TNULL;
    m_pEffectManager = TNULL;
    m_pMaterialManager = TNULL;
    m_pModelManager = TNULL;
    m_pTextures = TNULL;
    m_aWorldPlanes[0].Set(TVector3::VEC_POSX, 1.0f);
    m_aWorldPlanes[1].Set(TVector3::VEC_NEGX, 1.0f);
    m_aWorldPlanes[2].Set(TVector3::VEC_POSY, 1.0f);
    m_aWorldPlanes[3].Set(TVector3::VEC_NEGY, 1.0f);
    m_aWorldPlanes[4].Set(TVector3::VEC_POSZ, 1.0f);
    m_aWorldPlanes[5].Set(TVector3::VEC_NEGZ, 1.0f);
    for (TINT i = 0; i < PARTICLES_NUMOF; i++) {
        m_apParticles[i] = TNULL;
        m_aiNumSystems[i] = 0;
    }
    s_pCreatingSystem = this;
    Create(a_rcCreateData);
}

TParticleSystem::TParticlesNode::~TParticlesNode()
{
    // Every node destroys the shared buffers; after the first one they are
    // already empty.
    TParticleFloatBuffer::DestroySharedBuffers();
    TParticleV4Buffer::DestroySharedBuffers();
    TParticleUCharBuffer::DestroySharedBuffers();
    TParticleUIntBuffer::DestroySharedBuffers();
    TParticleQuatBuffer::DestroySharedBuffers();
}

TParticleSystem::AMeshNode::~AMeshNode()
{
    if (m_pMesh)
        m_pMesh->DestroyResource();
}

TParticleSystem::~TParticleSystem()
{
    StopAllParticles();
    s_pSingleton = TNULL;
    TRenderGCInterface::GetSingleton()->WaitForEndOfRender();
    DestroyMeshes();
    Destroy();
    delete m_pEffectManager;
}

void TParticleSystem::Destroy()
{
    TRenderGCInterface::GetSingleton()->WaitForEndOfRender();
    if (m_pTextures) {
        if (m_fnTexturesDestroyed)
            m_fnTexturesDestroyed(m_pTextures);
        AMaterialLibraryManagerList::ms_pSingleton->DestroyLibrary(m_pTextures);
        m_pTextures = TNULL;
    }
    delete[] m_piMaterialParticles;
    delete[] m_piMaterialVerts;
    delete[] m_piUnusedPerModel;
    delete[] m_pLockedMeshes;
    delete[] m_piUnusedPair;
    m_piMaterialParticles = TNULL;
    m_piMaterialVerts = TNULL;
    m_piUnusedPerModel = TNULL;
    m_pLockedMeshes = TNULL;
    m_piUnusedPair = TNULL;
    m_pEffectManager->ClearInstanceLists();
    if (m_pMaterialManager)
        m_pMaterialManager->Destroy();
    m_pMaterialManager = TNULL;
    if (m_pModelManager)
        m_pModelManager->Destroy();
    m_pModelManager = TNULL;
    if (m_pTRB) {
        m_pTRB->Close();
        delete m_pTRB;
        m_pTRB = TNULL;
    }
    if (m_pTexturesTRB) {
        m_pTexturesTRB->Close();
        delete m_pTexturesTRB;
        m_pTexturesTRB = TNULL;
    }
}

TParticles *TParticleSystem::CreateParticles(PARTICLES a_eType)
{
    if (m_aFreeParticles[a_eType].Count() > 0) {
        TParticlesNode *pNode = m_aFreeParticles[a_eType].RemoveHead();
        m_oUsedParticles.InsertTail(pNode);
        return pNode->m_pParticles;
    }
    return TNULL;
}

void TParticleSystem::GetParticleOffsets()
{
    TFLOAT fHalf = 0.5f;
    const TMatrix44 &rViewModel = TRenderInterface::GetSingleton()->GetCurrentContext()->GetViewModelMatrix();
    m_vRight.Multiply(rViewModel.AsBasisVector4(BASISVECTOR_RIGHT), fHalf);
    m_vUp.Multiply(rViewModel.AsBasisVector4(BASISVECTOR_UP), fHalf);
    m_vForward.Multiply(rViewModel.AsBasisVector4(BASISVECTOR_FORWARD), fHalf);
    m_vOffsetTL = m_vUp - m_vRight;
    m_vOffsetTR = m_vUp + m_vRight;
    m_vOffsetBL = TVector4::VEC_ZERO - m_vUp - m_vRight;
    m_vOffsetBR = m_vRight - m_vUp;
}

void TParticleSystem::CreateMeshes()
{
    ASysShader *pShader = ASysShader::GetSingleton();
    TINT iMaxVerts = 40;
    TINT iMaxIndices = 60;
    TINT iNumMeshes = m_oFreeMeshes.Count();
    TINT i;
    if (iNumMeshes > m_iMaxNumMeshes) {
        while (m_oFreeMeshes.Count() > m_iMaxNumMeshes) {
            AMeshNode *pNode = m_oFreeMeshes.RemoveHead();
            delete pNode;
        }
    } else {
        for (i = iNumMeshes; i < m_iMaxNumMeshes; i++) {
            AMeshNode *pNode = new AMeshNode();
            pNode->m_pMesh = pShader->CreateMesh(TNULL);
            if (pNode->m_pMesh) {
                if (pNode->m_pMesh->CreatePools(0x64, iMaxVerts, iMaxIndices) == TTRUE) {
                    m_oFreeMeshes.InsertHead(pNode);
                    continue;
                }
                if (pNode->m_pMesh) {
                    pNode->m_pMesh->DestroyResource();
                    pNode->m_pMesh = TNULL;
                }
            }
            delete pNode;
            break;
        }
    }
    if (m_pAllocedParticleNodes)
        return;
    // The particles of each type and their nodes.
    TINT iNumNodes = 0;
    TINT iNode = 0;
    for (i = 0; i < PARTICLES_NUMOF; i++)
        iNumNodes += m_aiNumSystems[i];
    m_pAllocedParticleNodes = new TParticlesNode[iNumNodes];
    for (i = 0; i < PARTICLES_NUMOF; i++) {
        TINT iNumSystems = m_aiNumSystems[i];
        if (iNumSystems <= 0)
            continue;
        switch (i) {
        case PARTICLES_TEST:
            m_apParticles[i] = new TTestParticles[iNumSystems];
            break;
        case PARTICLES_GENERIC:
            m_apParticles[i] = new TGenericParticles[iNumSystems];
            break;
        }
        for (TINT j = 0; j < m_aiNumSystems[i]; j++) {
            TParticlesNode *pNode = &m_pAllocedParticleNodes[iNode++];
            pNode->m_eType = (PARTICLES)i;
            switch (i) {
            case PARTICLES_TEST:
                pNode->m_pParticles = &((TTestParticles *)m_apParticles[i])[j];
                break;
            case PARTICLES_GENERIC:
                pNode->m_pParticles = &((TGenericParticles *)m_apParticles[i])[j];
                break;
            }
            pNode->m_pParticles->Deinitialise();
            m_aFreeParticles[i].InsertHead(*pNode);
        }
    }
}

void TParticleSystem::DestroyMeshes()
{
    // The particles in use are stopped.
    TNodeList<TParticlesNode>::Iterator it, itNext;
    for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it = itNext) {
        itNext = it;
        itNext++;
        TParticlesNode *pNode = it;
        m_oUsedParticles.Remove(pNode);
        pNode->m_pParticles->Deinitialise();
        m_aFreeParticles[pNode->m_eType].InsertHead(pNode);
    }
    if (m_pAllocedParticleNodes == TNULL)
        return;
    for (TINT iType = 0; iType < PARTICLES_NUMOF; iType++) {
        m_aFreeParticles[iType].RemoveAll();
        switch (iType) {
        case PARTICLES_TEST:
            delete[] (TTestParticles *)m_apParticles[iType];
            break;
        case PARTICLES_GENERIC:
            delete[] (TGenericParticles *)m_apParticles[iType];
            break;
        }
        m_apParticles[iType] = TNULL;
    }
    delete[] m_pAllocedParticleNodes;
    m_pAllocedParticleNodes = TNULL;
}

TParticleMesh *TParticleSystem::GetMesh(TUINT a_uiNumVerts, TUINT a_uiMinVerts, TINT a_iMaterial)
{
    if (a_iMaterial < 0)
        return TNULL;
    TMaterial *pMaterial = m_pMaterialManager->GetMaterial(a_iMaterial).m_pMaterial;
    if (m_pLockedMeshes[a_iMaterial].IsLocked() == TTRUE) {
        TParticleMesh *pLockedMesh = &m_pLockedMeshes[a_iMaterial];
        if ((TUINT)pLockedMesh->GetMaxVertices() >= a_uiMinVerts)
            return pLockedMesh;
        pLockedMesh->ForceUnlock();
    }
    if (!m_pLockedMeshes[a_iMaterial].IsLocked() && m_oFreeMeshes.Count() > 0) {
        AMeshNode *pNode;
        for (TNodeList<AMeshNode>::Iterator it = m_oFreeMeshes.Begin(); it != m_oFreeMeshes.End(); it++) {
            if (it->m_pMesh->GetMaxVertices() >= a_uiNumVerts) {
                pNode = m_oFreeMeshes.Remove(it);
                m_oUsedMeshes.InsertTail(pNode);
                m_pLockedMeshes[a_iMaterial].Lock(pNode->m_pMesh, pMaterial);
                return &m_pLockedMeshes[a_iMaterial];
            }
        }
        pNode = m_oFreeMeshes.RemoveTail();
        m_oUsedMeshes.InsertTail(pNode);
        m_pLockedMeshes[a_iMaterial].Lock(pNode->m_pMesh, pMaterial);
        return &m_pLockedMeshes[a_iMaterial];
    }
    return TNULL;
}

void TParticleSystem::LoadTRB(const TCHAR *a_szName)
{
    TCHAR szPath[256];
    TStringManager::String8Format(szPath, sizeof(szPath), "%s.ttl", a_szName);
    TTRB *pTexturesTRB = new TTRB();
    pTexturesTRB->Load(szPath, 0);
    TStringManager::String8Format(szPath, sizeof(szPath), "%s.trb", a_szName);
    TTRB *pTRB = new TTRB();
    pTRB->Load(szPath, 0);
    LoadTRB(pTRB, pTexturesTRB, a_szName);
}

void TParticleSystem::LoadTRB(TTRB *a_pTRB, TTRB *a_pTexturesTRB, const TCHAR *a_szName)
{
    StopAllParticles();
    Destroy();
    m_pTexturesTRB = a_pTexturesTRB;
    TCHAR szPath[256];
    TStringManager::String8Format(szPath, sizeof(szPath), "%s.ttl", a_szName);
    m_pTextures = AMaterialLibraryManagerList::ms_pSingleton->CreateLibraryFromTRB(m_pTexturesTRB, szPath);
    if (m_fnTexturesLoaded)
        m_fnTexturesLoaded(m_pTextures);
    TResetMonitor::GetSingleton()->ExitOnReset(1);
    m_pTRB = a_pTRB;
    TUINT32 *puiVersion = (TUINT32 *)a_pTRB->GetSymbolAddress("Header");
    if (*puiVersion == 0x01000003) {
        m_pMaterialManager = (TParticleMaterialManager *)m_pTRB->GetSymbolAddress("MaterialManager");
        m_pMaterialManager->Create();
        m_pModelManager = (TParticleModelManager *)m_pTRB->GetSymbolAddress("ModelManager");
        // The models are in the TRB's folder.
        TINT iLastSlash = -1;
        for (TINT i = 0; a_szName[i] != '\0'; i++) {
            if (a_szName[i] == '/' || a_szName[i] == '\\')
                iLastSlash = i;
        }
        if (iLastSlash >= 0)
            TStringManager::String8Copy(szPath, a_szName, iLastSlash + 1);
        szPath[iLastSlash + 1] = '\0';
        m_pModelManager->Create(szPath);
        m_pEffectManager->Create(m_pTRB);
        TINT iNumMaterials = m_pMaterialManager->m_iNumMaterials;
        TINT iNumModels = m_pModelManager->m_iNumModels;
        m_piMaterialParticles = new TINT[iNumMaterials];
        m_piMaterialVerts = new TINT[iNumMaterials];
        if (iNumModels > 0)
            m_piUnusedPerModel = new TINT[iNumModels];
        m_pLockedMeshes = new TParticleMesh[iNumMaterials];
        m_piUnusedPair = new TINT[2];
    }
}

void TParticleSystem::Create(const ACreateData &a_rcCreateData)
{
    TParticleFloatBuffer::CreateSharedBuffers(a_rcCreateData.m_iMaxFloats / 32);
    TParticleV4Buffer::CreateSharedBuffers(a_rcCreateData.m_iMaxVec4s / 32);
    TParticleUCharBuffer::CreateSharedBuffers(a_rcCreateData.m_iMaxUChars / 32);
    TParticleUIntBuffer::CreateSharedBuffers(a_rcCreateData.m_iMaxUInts / 32);
    TParticleQuatBuffer::CreateSharedBuffers(a_rcCreateData.m_iMaxQuaternions / 32);
    SetDetail(2);
    CreateMeshes();
    m_pEffectManager = new TParticleEffectManager(a_rcCreateData.m_iMaxEffectInstances);
}

void TParticleSystem::SetDetail(TINT a_iDetail)
{
    if (m_iDetail != a_iDetail) {
        m_iDetail = a_iDetail;
        DestroyMeshes();
        m_fLODStart = 0.7f;
        m_iMaxNumMeshes = 30;
        m_iMaxParticles = 2000;
        m_aiNumSystems[PARTICLES_TEST] = 50;
        m_aiNumSystems[PARTICLES_GENERIC] = 50;
        CreateMeshes();
    }
}

void TParticleSystem::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMaterialManager == TNULL)
        return;
    TNodeList<TParticlesNode>::Iterator it, itNext;
    m_pEffectManager->Update(a_fDeltaTime);
    for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it = itNext) {
        itNext = it;
        itNext++;
        if (!it->m_pParticles->Update(a_fDeltaTime)) {
            TParticlesNode *pNode = it;
            m_oUsedParticles.Remove(pNode);
            pNode->m_pParticles->Deinitialise();
            m_aFreeParticles[pNode->m_eType].InsertHead(pNode);
        }
    }
    m_bUpdated = TTRUE;
}

void TParticleSystem::Render()
{
    if (m_pMaterialManager == TNULL)
        return;
    GetParticleOffsets();
    // The planes the particles are culled with, facing in.
    TINT i = 0;
    TRenderContext *pContext = TRenderInterface::GetSingleton()->GetCurrentContext();
    m_iNumWorldPlanes = 6;
    pContext->GetWorldPlanes(m_aWorldPlanes, 6);
    for (i = 0; i < m_iNumWorldPlanes; i++) {
        TVector4 &rPlane = m_aWorldPlanes[i].AsVector4();
        rPlane.Set(-rPlane.x, -rPlane.y, -rPlane.z, -rPlane.w);
    }
    TVector4 vCamera = TRenderInterface::GetSingleton()->GetCurrentContext()->GetViewWorldMatrix().GetTranslation();
    TNodeList<TParticlesNode>::Iterator it;
    TUINT uiNumVerts = 0;
    TINT iNumParticles;
    TFLOAT fLODStart = m_fLODStart;
    TFLOAT fInvLODStart = 1.0f / fLODStart;
    TINT iNumMaterials = m_pMaterialManager->m_iNumMaterials;
    for (i = 0; i < iNumMaterials; i++) {
        m_piMaterialParticles[i] = 0;
        m_piMaterialVerts[i] = 0;
    }
    // The number of particles of each system, by its distance.
    for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it++) {
        TParticles *pParticles = it->m_pParticles;
        if (!pParticles->IsVisible()) {
            pParticles->SetNumRenderingParticles(0);
            continue;
        }
        TFLOAT fLOD = 1.0f - TVector4::DistanceSq(vCamera, pParticles->m_oBoundingSphere) * pParticles->m_fLODDistanceScale;
        if (fLOD < 0.0f) {
            iNumParticles = 0;
        } else {
            TFLOAT fRange = pParticles->GetMaxNumParticles() - pParticles->m_iMinNumParticles;
            if (fLOD >= fLODStart)
                fLOD = 1.0f;
            else
                fLOD *= fInvLODStart;
            iNumParticles = (TINT)(fLOD * fRange) + pParticles->m_iMinNumParticles;
        }
        pParticles->SetNumRenderingParticles(iNumParticles);
        if (it->m_pParticles->m_iMaterial >= 0) {
            uiNumVerts += pParticles->GetVertsPerNumParticles(iNumParticles);
            TINT iMaterial = pParticles->m_iMaterial;
            m_piMaterialVerts[iMaterial] += pParticles->GetVertsPerNumParticles(iNumParticles);
        }
    }
    // Too many vertices: every system has fewer particles.
    if (uiNumVerts > (TUINT)m_iMaxParticles) {
        for (i = 0; i < iNumMaterials; i++)
            m_piMaterialParticles[i] = 0;
        TFLOAT fScale = (TFLOAT)m_iMaxParticles / (TFLOAT)(TINT)uiNumVerts;
        for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it++) {
            TParticles *pParticles = it->m_pParticles;
            if (pParticles->m_iMaterial >= 0) {
                iNumParticles = pParticles->m_iNumRenderingParticles;
                iNumParticles = (TUINT)(fScale * iNumParticles);
                pParticles->SetNumRenderingParticles(iNumParticles);
                m_piMaterialParticles[it->m_pParticles->m_iMaterial] += it->m_pParticles->m_iNumRenderingParticles;
                TINT iMaterial = pParticles->m_iMaterial;
            m_piMaterialVerts[iMaterial] += pParticles->GetVertsPerNumParticles(it->m_pParticles->m_iNumRenderingParticles);
            }
        }
    }
    // The particles of each material, written to its meshes.
    for (i = iNumMaterials - 1; i >= 0; i--) {
        for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it++) {
            if (i == it->m_pParticles->m_iMaterial)
                it->m_pParticles->Render();
        }
        if (m_pLockedMeshes[i].IsLocked() == TTRUE)
            m_pLockedMeshes[i].ForceUnlock();
    }
    for (i = iNumMaterials - 1; i >= 0; i--) {
        if (m_pLockedMeshes[i].IsLocked() == TTRUE)
            m_pLockedMeshes[i].ForceUnlock();
    }
    // Those without a material render themselves (the models).
    for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it++) {
        if (it->m_pParticles->m_iMaterial < 0)
            it->m_pParticles->Render();
    }
    m_oFreeMeshes.InsertListTail(m_oUsedMeshes);
    m_bUpdated = TFALSE;
}

void TParticleSystem::StopAllParticles()
{
    m_pEffectManager->StopAllEffects();
    while (!m_oUsedParticles.IsEmpty()) {
        TParticlesNode *pNode = m_oUsedParticles.RemoveHead();
        pNode->m_pParticles->Deinitialise();
        m_aFreeParticles[pNode->m_eType].InsertHead(pNode);
    }
}

void TParticleSystem::StopParticles(TParticles *a_pParticles)
{
    if (a_pParticles == TNULL)
        return;
    TNodeList<TParticlesNode>::Iterator it, itNext;
    for (it = m_oUsedParticles.Begin(); it != m_oUsedParticles.End(); it = itNext) {
        itNext = it;
        itNext++;
        TParticlesNode *pNode = it;
        if (pNode->m_pParticles == a_pParticles) {
            m_oUsedParticles.Remove(pNode);
            pNode->m_pParticles->Deinitialise();
            m_aFreeParticles[pNode->m_eType].InsertHead(pNode);
            return;
        }
    }
}

const TMatrix44 &TParticleSystem::GetModelView()
{
    return TRenderInterface::GetSingleton()->GetCurrentContext()->m_oModelViewMatrix;
}

void TParticleSystem::SetModelView(const TMatrix44 &a_rcModelView)
{
    TRenderInterface *pRender = TRenderInterface::GetSingleton();
    TINT iNumMaterials = m_pMaterialManager->m_iNumMaterials;
    for (TINT i = 0; i < iNumMaterials; i++) {
        if (m_pLockedMeshes[i].IsLocked() == TTRUE)
            m_pLockedMeshes[i].ForceUnlock();
    }
    pRender->GetCurrentContext()->SetModelViewMatrix(a_rcModelView);
    GetParticleOffsets();
}
