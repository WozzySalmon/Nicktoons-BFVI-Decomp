// Unit 0x7F0A75D8-0x7F0A7938: TTestParticles, a particle that is a square facing the camera.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "game/TUnk7F00A754.h"
#include "game/SaveLoad.h"
#include "game/TUnk7F005200.h"
#include "toshi/TParticleMesh.h"
#include "toshi/TParticles.h"
#include "toshi/TTestParticles.h"
#include "toshi/TParticleSystem.h"
#include "game/TUnk7F0A7C60.h"

void TTestParticles::SetPosition(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    TVector4 v0;
    TVector4 v1;
    TVector4 v2;
    TVector4 v3;

    TFLOAT fSize = 3.0f;
    v0.Multiply(TParticleSystem::s_pCreatingSystem->m_vOffsetBL, fSize);
    v2.Multiply(TParticleSystem::s_pCreatingSystem->m_vOffsetTL, fSize);
    v1.Multiply(TParticleSystem::s_pCreatingSystem->m_vOffsetBR, fSize);
    v3.Multiply(TParticleSystem::s_pCreatingSystem->m_vOffsetTR, fSize);

    a_pMesh->SetPosition(a_iVertIndex, v0, a_pParticles->m_oBoundingSphere);
    a_pMesh->SetPosition(a_iVertIndex + 1, v2, a_pParticles->m_oBoundingSphere);
    a_pMesh->SetPosition(a_iVertIndex + 2, v1, a_pParticles->m_oBoundingSphere);
    a_pMesh->SetPosition(a_iVertIndex + 3, v3, a_pParticles->m_oBoundingSphere);
}

void TTestParticles::SetUV(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    a_pMesh->SetUV(a_iVertIndex, 0.0f, 1.0f);
    a_pMesh->SetUV(a_iVertIndex + 1, 0.0f, 1.0f);
    a_pMesh->SetUV(a_iVertIndex + 2, 0.0f, 1.0f);
    a_pMesh->SetUV(a_iVertIndex + 3, 0.0f, 1.0f);
}

void TTestParticles::SetColour(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles)
{
    a_pMesh->SetColour(a_iVertIndex, -1);
    a_pMesh->SetColour(a_iVertIndex + 1, -1);
    a_pMesh->SetColour(a_iVertIndex + 2, -1);
    a_pMesh->SetColour(a_iVertIndex + 3, -1);
}

TTestParticles::TTestParticles() {}

TTestParticles::~TTestParticles() {}

void TTestParticles::Initialise()
{
    m_fTime = 0.0f;
}

void TTestParticles::Deinitialise()
{
    TParticles::Deinitialise();
}

TBOOL TTestParticles::Update(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    return m_fTime <= 3.0f;
}

void TTestParticles::Render()
{
    RenderVerts(SetPosition, SetUV, SetColour, SetQuadIndices, this);
}

TINT TTestParticles::GetVertsPerNumParticles(TINT a_iNumParticles)
{
    return a_iNumParticles * 4;
}
