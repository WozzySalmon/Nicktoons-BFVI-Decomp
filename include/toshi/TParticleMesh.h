#ifndef TOSHI_TPARTICLEMESH_H
#define TOSHI_TPARTICLEMESH_H

#include "game/ASysShader.h"
#include "toshi/TIndexPoolResourceInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector4.h"
#include "toshi/TVertexPoolResourceInterface.h"

// The locked mesh that the particles of one material are written to (0x48
// bytes), as in OpenToshi; here positions, colours and texture coordinates are
// in arrays of their own. Code in toshi/TParticleKeyframeEventRandomiseVelDirs.cpp.
class TParticleMesh {
public:
    // What an index chooses: a position, a colour and a texture coordinate.
    struct Index {
        TUINT8 m_uiPosition; // 0x0
        TUINT8 m_uiColour;   // 0x1
        TUINT8 m_uiUV;       // 0x2
    };

    TParticleMesh()
        : m_pMesh(TNULL), m_uiUsedVerts(0), m_uiUsedIndices(0), m_pIndices(TNULL), m_pPositions(TNULL), m_pColours(TNULL), m_pUVs(TNULL)
    {
    }

    void Lock(ASysMesh *a_pMesh, TMaterial *a_pMaterial);
    void Unlock(TUINT a_uiNumVerts, TUINT a_uiNumIndices);
    void ForceUnlock();

    TBOOL IsLocked() const { return m_pMesh != TNULL; }
    TINT GetMaxVertices() const TSTRIPPED;
    void SetIndex(TUINT16 a_uiIndex, TUINT16 a_uiIndexVal) TSTRIPPED;
    void SetPosition(TINT a_iVertIndex, const TVector4 &a_rcPosition, const TVector4 &a_rcOffset)
    {
        m_pPositions[a_iVertIndex].Add(a_rcPosition.AsVector3(), a_rcOffset.AsVector3());
    }

    void SetColour(TINT a_iVertIndex, TINT a_iColour) { m_pColours[a_iVertIndex] = a_iColour; }
    void SetUV(TINT a_iVertIndex, TFLOAT a_fU, TFLOAT a_fV) { m_pUVs[a_iVertIndex].Set(a_fU, a_fV); }

    ASysMesh *m_pMesh;           // 0x0
    TUINT16 m_uiUsedVerts;       // 0x4
    TUINT16 m_uiUsedIndices;     // 0x6
    ASysMesh::LockBuffer m_oLockBuffer; // 0x8
    Index *m_pIndices;           // 0x38
    TVector3 *m_pPositions;      // 0x3C
    TINT *m_pColours;            // 0x40
    TVector2 *m_pUVs;            // 0x44
};

inline TINT TParticleMesh::GetMaxVertices() const
{
    return m_pMesh->GetMaxVertices() - m_uiUsedVerts;
}

inline void TParticleMesh::SetIndex(TUINT16 a_uiIndex, TUINT16 a_uiIndexVal)
{
    m_pIndices[a_uiIndex].m_uiColour = m_uiUsedVerts + a_uiIndexVal;
    m_pIndices[a_uiIndex].m_uiPosition = m_uiUsedVerts + a_uiIndexVal;
    m_pIndices[a_uiIndex].m_uiUV = m_uiUsedVerts + a_uiIndexVal;
}

#endif
