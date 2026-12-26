// Unit 0x7F0A3DEC-0x7F0A404C: TParticleMesh, as in OpenToshi.
#include <new>
#include "toshi/TTextureNames.h"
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
