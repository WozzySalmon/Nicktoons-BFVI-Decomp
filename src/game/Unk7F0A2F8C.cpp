// Unit 0x7F0A2F8C-0x7F0A4938: the other key types, the timeline, the materials,
// the mesh and the base of the particles, as in OpenToshi.

#include <new>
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
#include "toshi/Unk7F17BC10.h"

extern TRandom lbl_800CD108;
TRandom lbl_800CD230;

void TParticleKeyframeEventRandomiseVelDirs::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeEventRandomiseVelDirs::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeEventRandomiseVelDirs::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeEventRandomiseVelDirs::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    a_pParticles->m_avVelocity[a_iParticle].x = lbl_800CD108.GetFloatSigned();
    a_pParticles->m_avVelocity[a_iParticle].y = lbl_800CD108.GetFloatSigned();
    a_pParticles->m_avVelocity[a_iParticle].z = lbl_800CD108.GetFloatSigned();
}

void TParticleKeyframeEventReverseVelDirs::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeEventReverseVelDirs::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeEventReverseVelDirs::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeEventReverseVelDirs::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TVector4 &rVelocity = a_pParticles->m_avVelocity[a_iParticle];
    rVelocity.x = -rVelocity.x;
    rVelocity.y = -rVelocity.y;
    rVelocity.z = -rVelocity.z;
}

void TParticleKeyframeMass::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeMass::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeMass::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TParticleKeyframe::FloatData *pData = (TParticleKeyframe::FloatData *)a_pKey->m_pData;
    TFLOAT fMass;
    if (a_pKey->m_pPrev == TNULL)
        fMass = TMath::Lerp(a_pParticles->m_afMass[a_iParticle], pData->m_fValue, a_fT);
    else
        fMass = TMath::Lerp(((TParticleKeyframe::FloatData *)a_pKey->m_pPrev->m_pData)->m_fValue, pData->m_fValue, a_fT);
    if (fMass == 0.0f)
        fMass = 0.01f;
    a_pParticles->m_afMass[a_iParticle] = fMass;
}

void TParticleKeyframeMass::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeSize::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeSize::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey)
{
    a_pKey->m_pPrev = a_pPrevKey;
}

// When the particle gets to a new key, its size becomes the one of the key it
// leaves.
void TParticleKeyframeSize::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    TParticleKeyframe *pCurKey = (TParticleKeyframe *)a_pParticles->m_apCurSizeKey[a_iParticle];
    if (pCurKey == a_pKey)
        return;
    if (pCurKey != TNULL) {
        if (pCurKey->IsType(TParticleKeyframe::KEYFRAMETYPE_SIZEMULT))
            a_pParticles->m_afSize[a_iParticle] *= ((TParticleKeyframe::FloatData *)pCurKey->m_pData)->m_fValue;
        else
            a_pParticles->m_afSize[a_iParticle] = ((TParticleKeyframe::FloatData *)pCurKey->m_pData)->m_fValue;
    }
    a_pParticles->m_apCurSizeKey[a_iParticle] = (TUINT32)a_pKey;
}

void TParticleKeyframeSize::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

TFLOAT TParticleKeyframe::GetSize(TGenericParticles *a_pParticles, TINT a_iParticle)
{
    TFLOAT fT = a_pParticles->m_afLife[a_iParticle];
    FloatData *pData = (FloatData *)m_pData;
    if (m_pPrev != TNULL) {
        TFLOAT fPrevTime = m_pPrev->m_pData->m_fTime;
        fT = fT - fPrevTime;
        fT = fT / (pData->m_fTime - fPrevTime);
    } else {
        fT = fT / pData->m_fTime;
    }
    TMath::Clip(fT, 0.0f, 1.0f);
    fT = Ease(fT);
    TFLOAT fSize = a_pParticles->m_afSize[a_iParticle];
    TFLOAT fTo = pData->m_fValue;
    if (IsType(KEYFRAMETYPE_SIZEMULT))
        fTo *= fSize;
    TFLOAT fResult = TMath::Lerp(fSize, fTo, fT);
    if (fResult == 0.0f)
        fResult = 0.01f;
    return fResult;
}

void TParticleKeyframeTimeline::InitState(TParticleKeyframeState &a_rState)
{
    a_rState.m_iCurKey = -1;
    a_rState.m_iLoops = 1;
    a_rState.m_pCurKey = TNULL;
    a_rState.m_pPrevKey = TNULL;
    a_rState.m_fTime = 0.0f;
}

void TParticleKeyframeTimeline::UpdateEvents(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TINT iEvent = a_pParticles->m_auiEventIndex[i];
        if (iEvent < m_iNumLoopKeyframes) {
            TFLOAT fLife = a_pParticles->m_afLife[i];
            TParticleKeyframe *pKey = m_aLoopKeyframes[iEvent];
            if (!(fLife <= pKey->m_pData->m_fTime)) {
                pKey->m_fnUpdateParticle(pKey, a_pParticles, 0.0f, i);
                a_pParticles->m_auiEventIndex[i] = iEvent + 1;
            }
        }
    }
}

TBOOL TParticleKeyframeTimeline::Update(TFLOAT a_fDeltaTime, TParticleKeyframeState &a_rState)
{
    if (a_rState.m_pCurKey == TNULL) {
        a_rState.m_pCurKey = GetNextKeyframe(a_rState);
        if (a_rState.m_pCurKey == TNULL)
            return TFALSE;
        a_rState.m_pCurKey->m_fnStart(a_rState.m_pCurKey, TNULL);
    }
    a_rState.m_fTime += a_fDeltaTime;
    TParticleKeyframe *pCurKey = a_rState.m_pCurKey;
    TFLOAT fTime = a_rState.m_fTime;
    TFLOAT fKeyTime = pCurKey->m_pData->m_fTime;
    if (a_rState.m_pPrevKey != TNULL) {
        TFLOAT fPrevTime = a_rState.m_pPrevKey->m_pData->m_fTime;
        fTime -= fPrevTime;
        fKeyTime -= fPrevTime;
    }
    TFLOAT fT = pCurKey->Ease(fTime / fKeyTime);
    pCurKey->m_fnUpdate(pCurKey, a_fDeltaTime, fT, &a_rState);
    if (!(a_rState.m_fTime <= pCurKey->m_pData->m_fTime)) {
        TParticleKeyframe *pNextKey = GetNextKeyframe(a_rState);
        if (pNextKey == TNULL)
            return TFALSE;
        a_rState.m_pPrevKey = a_rState.m_pCurKey;
        a_rState.m_pCurKey = pNextKey;
        pNextKey->m_fnStart(pNextKey, a_rState.m_pPrevKey);
    }
    return TTRUE;
}

TParticleKeyframe *TParticleKeyframeTimeline::GetNextKeyframe(TParticleKeyframeState &a_rState)
{
    if (m_iNumLoopKeyframes != 0) {
        if (a_rState.m_iLoops > 0 && a_rState.m_iCurKey >= 0 && m_aLoopKeyframes[a_rState.m_iCurKey]->m_pData->m_uiLoopType == TParticleKeyframe::LOOPTYPE_END) {
            // Back to the start of the loop.
            TINT16 iKey;
            for (iKey = 0; m_aLoopKeyframes[iKey]->m_pData->m_uiLoopType != TParticleKeyframe::LOOPTYPE_START; iKey++)
                ;
            a_rState.m_fTime -= m_aLoopKeyframes[a_rState.m_iCurKey]->m_pData->m_fTime;
            a_rState.m_fTime += m_aLoopKeyframes[iKey]->m_pData->m_fTime;
            a_rState.m_iCurKey = iKey;
            return m_aLoopKeyframes[iKey];
        }
        a_rState.m_iCurKey++;
        if (a_rState.m_iCurKey < m_iNumLoopKeyframes)
            return m_aLoopKeyframes[a_rState.m_iCurKey];
    }
    a_rState.m_iCurKey = -1;
    return TNULL;
}

void TParticleKeyframeTimeline::UpdateParticles(TGenericParticles *a_pParticles, TINT a_iStart, TINT a_iEnd)
{
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        TFLOAT fLife = a_pParticles->m_afLife[i];
        for (TINT j = 0; j < m_iNumLoopKeyframes; j++) {
            TParticleKeyframe *pKey = m_aLoopKeyframes[j];
            if (!(fLife >= pKey->m_pData->m_fTime)) {
                TFLOAT fKeyTime = pKey->m_pData->m_fTime;
                if (j > 0) {
                    TFLOAT fPrevTime = m_aLoopKeyframes[j - 1]->m_pData->m_fTime;
                    fLife -= fPrevTime;
                    fKeyTime -= fPrevTime;
                }
                TFLOAT fT = pKey->Ease(fLife / fKeyTime);
                m_aLoopKeyframes[j]->m_fnUpdateParticle(m_aLoopKeyframes[j], a_pParticles, fT, i);
                break;
            }
        }
    }
}

void TParticleKeyframeTimeline::Link()
{
    for (TINT i = 0; i < m_iNumLoopKeyframes; i++) {
        m_aLoopKeyframes[i]->Link();
        if (i > 0)
            m_aLoopKeyframes[i]->m_pPrev = m_aLoopKeyframes[i - 1];
    }
}

void TParticleKeyframeUV::Link(TParticleKeyframe *a_pKey)
{
    a_pKey->m_fnStart = Start;
    a_pKey->m_fnUpdate = Update;
    a_pKey->m_fnUpdateParticle = UpdateParticle;
}

void TParticleKeyframeUV::Start(TParticleKeyframe *a_pKey, TParticleKeyframe *a_pPrevKey) {}

void TParticleKeyframeUV::Update(TParticleKeyframe *a_pKey, TFLOAT a_fDeltaTime, TFLOAT a_fT, TParticleKeyframeState *a_pState) {}

void TParticleKeyframeUV::UpdateParticle(TParticleKeyframe *a_pKey, TGenericParticles *a_pParticles, TFLOAT a_fT, TINT a_iParticle)
{
    if (a_pKey->m_pPrev != TNULL)
        a_pParticles->m_aiUVIndex[a_iParticle] = (TINT)((TParticleKeyframe::FloatData *)a_pKey->m_pPrev->m_pData)->m_fValue;
}

// A texture of the level, by name.
struct TUnk7F0A3B10Texture {
    void *m_pUnk00;    // 0x0
    void *m_pTexture;  // 0x4
};

class TUnk7F0A3B10Textures {
public:
    TUnk7F0A3B10Texture *FindTexture(const TCHAR *a_szName, void *a_pUnk1, void *a_pUnk2) __asm__("fn_7F086EB4");
};

struct TUnk7F0A3B10Invalid {
    TUINT8 m_aUnk00[8];
    void *m_pTexture; // 0x8
};

extern TUnk7F0A3B10Textures *lbl_801352B8;
extern TUnk7F0A3B10Invalid *lbl_80135748;

void TParticleMaterial::Create()
{
    TUnk7F0A3B10Texture *pTexture = lbl_801352B8->FindTexture(m_szTexture, TNULL, TNULL);
    if (pTexture)
        m_pTexture = pTexture->m_pTexture;
    if (m_pTexture == TNULL)
        m_pTexture = lbl_80135748->m_pTexture;
    ASysMaterial *pMaterial = ASysShader::GetSingleton()->CreateMaterial(m_szName);
    m_pMaterial = pMaterial;
    pMaterial->m_pTextures[0] = m_pTexture;
    m_pMaterial->m_iNumTextures = 1;
    switch (m_eBlendMode) {
    case BLENDMODE_NORMAL:
        pMaterial->Create(1);
        break;
    case BLENDMODE_ADDITIVE:
        pMaterial->Create(3);
        break;
    case BLENDMODE_2:
        pMaterial->Create(4);
        break;
    case BLENDMODE_3:
        pMaterial->Create(4);
        break;
    }
    pMaterial->SetFlags(1, TTRUE);
}

void TParticleMaterial::Destroy()
{
    ASysMaterial *pMaterial = m_pMaterial;
    if (pMaterial) {
        pMaterial->OnDestroy();
        delete pMaterial;
    }
}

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

void TParticleMesh::Lock(ASysMesh *a_pMesh, TMaterial *a_pMaterial)
{
    m_pMesh = a_pMesh;
    a_pMesh->Lock(m_oLockBuffer);
    TVertexPoolResourceInterface::LockBuffer &rVertexLock = m_oLockBuffer.VertexLock;
    TUINT8 **pStreams = rVertexLock.apStreams;
    m_pIndices = (Index *)m_oLockBuffer.IndexLock.pBuffer;
    m_uiUsedVerts = 0;
    m_uiUsedIndices = 0;
    m_pPositions = (TVector3 *)pStreams[0];
    m_pColours = (TINT *)pStreams[1];
    m_pUVs = (TVector2 *)pStreams[2];
    m_pMesh->m_pMaterial = a_pMaterial;
}

void TParticleMesh::Unlock(TUINT a_uiNumVerts, TUINT a_uiNumIndices)
{
    m_pIndices += a_uiNumIndices;
    m_pPositions += a_uiNumVerts;
    m_pColours += a_uiNumVerts;
    m_pUVs += a_uiNumVerts;
    m_uiUsedVerts += TMath::UInt32ToUInt16(a_uiNumVerts);
    m_uiUsedIndices += TMath::UInt32ToUInt16(a_uiNumIndices);
    if (m_uiUsedVerts >= m_pMesh->m_uiMaxVertices || m_uiUsedIndices >= m_pMesh->m_uiMaxIndices) {
        m_pMesh->Unlock(m_uiUsedVerts, m_uiUsedIndices);
        m_pMesh->Validate();
        m_pMesh->Render();
        m_pMesh = TNULL;
        m_uiUsedVerts = 0;
        m_uiUsedIndices = 0;
        m_pIndices = TNULL;
        m_pPositions = TNULL;
        m_pColours = TNULL;
        m_pUVs = TNULL;
    }
}

void TParticleMesh::ForceUnlock()
{
    if (m_pMesh) {
        m_pMesh->Unlock(m_uiUsedVerts, m_uiUsedIndices);
        m_pMesh->Validate();
        m_pMesh->Render();
        m_pMesh = TNULL;
        m_uiUsedVerts = 0;
        m_uiUsedIndices = 0;
        m_pIndices = TNULL;
        m_pPositions = TNULL;
        m_pColours = TNULL;
        m_pUVs = TNULL;
    }
}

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

TParticles::TParticles()
{
    m_oBoundingSphere = TVector4::VEC_ZERO;
    m_iNumParticles = 0;
    m_iNumRenderingParticles = 0;
    m_iMaterial = -1;
    m_fLODDistanceScale = 1.0f / (300.0f * 300.0f);
    m_iMinNumParticles = 0;
}

TParticles::~TParticles() {}

void TParticles::SetNumParticles(TINT a_iNumParticles)
{
    m_iNumParticles = a_iNumParticles;
    if (m_iNumRenderingParticles > a_iNumParticles)
        m_iNumRenderingParticles = a_iNumParticles;
}

void TParticles::Deinitialise()
{
    SetNumParticles(0);
}

TBOOL TParticles::IsVisible()
{
    return IsSphereVisible(m_oBoundingSphere, m_oBoundingSphere.w);
}

TBOOL TParticles::IsSphereVisible(const TVector4 &a_rcCentre, TFLOAT a_fRadius)
{
    TParticleSystem *pSystem = TParticleSystem::s_pCreatingSystem;
    TUINT uiNumPlanes = pSystem->m_iNumWorldPlanes;
    TVector4 *pPlanes = pSystem->GetWorldPlanes();
    if (pPlanes == TNULL)
        return TFALSE;
    for (TUINT i = 0; i < uiNumPlanes; i++) {
        if (TVector4::DotProduct3(pPlanes[i], a_rcCentre) - pPlanes[i].w < -a_fRadius)
            return TFALSE;
    }
    return TTRUE;
}

void TParticles::RenderVerts(t_SetVertsFn a_fnSetPosition, t_SetVertsFn a_fnSetUV, t_SetVertsFn a_fnSetColour, t_SetIndicesFn a_fnSetIndices, TParticles *a_pParticles)
{
    if (m_iNumRenderingParticles <= 0)
        return;
    TINT iNumVertsLeft = m_iNumRenderingParticles * 4;
    TBOOL bDone = TFALSE;
    TINT iParticle = 0;
    do {
        ASysMesh::LockBuffer oLockBuffer;
        TINT iMinVerts = GetVertsPerNumParticles(1);
        TParticleMesh *pMesh = TParticleSystem::s_pCreatingSystem->GetMesh(iNumVertsLeft, iMinVerts, m_iMaterial);
        if (pMesh == TNULL) {
            bDone = TTRUE;
        } else {
            TINT iMaxVertices = pMesh->GetMaxVertices();
            TINT iNumParticles = iMaxVertices / (TUINT)GetVertsPerNumParticles(1);
            if (iNumParticles == 0)
                return;
            if (iNumParticles + iParticle >= m_iNumRenderingParticles) {
                iNumParticles = m_iNumRenderingParticles - iParticle;
                bDone = TTRUE;
            }
            iNumVertsLeft -= GetVertsPerNumParticles(iNumParticles);
            for (TINT i = 0; i < iNumParticles; i++) {
                a_fnSetColour(pMesh, i * 4, iParticle, a_pParticles);
                a_fnSetUV(pMesh, i * 4, iParticle, a_pParticles);
                a_fnSetPosition(pMesh, i * 4, iParticle, a_pParticles);
                iParticle++;
            }
            TINT iNumVerts = GetVertsPerNumParticles(iNumParticles);
            TINT iNumIndices = a_fnSetIndices(pMesh, iNumParticles, a_pParticles);
            pMesh->Unlock(iNumVerts, iNumIndices);
        }
    } while (!bDone);
}

TINT TParticles::SetQuadIndices(TParticleMesh *a_pMesh, TINT a_iNumParticles, TParticles *a_pParticles)
{
    TUINT16 uiIndex = 0;
    TUINT16 uiVert = 0;
    for (TINT i = 0; i < a_iNumParticles; i++) {
        a_pMesh->SetIndex(uiIndex++, uiVert);
        a_pMesh->SetIndex(uiIndex++, uiVert++);
        a_pMesh->SetIndex(uiIndex++, uiVert++);
        a_pMesh->SetIndex(uiIndex++, uiVert++);
        a_pMesh->SetIndex(uiIndex++, uiVert);
        a_pMesh->SetIndex(uiIndex++, uiVert++);
    }
    return a_iNumParticles * 6;
}

TINT TParticles::GetVertsPerNumParticles(TINT a_iNumParticles) { return a_iNumParticles * 4; }
TINT TParticles::GetMaxNumParticles() { return m_iNumParticles; }
void TParticles::SetNumRenderingParticles(TINT a_iNumParticles) { m_iNumRenderingParticles = a_iNumParticles; }
