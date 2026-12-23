// Unit 0x7F0A42D4-0x7F0A4938: TParticles, as in OpenToshi.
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
#include "toshi/Unk7F17BC10.h"

TRandom lbl_800CD230;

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
