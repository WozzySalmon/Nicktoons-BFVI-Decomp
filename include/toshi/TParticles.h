#ifndef TOSHI_TPARTICLES_H
#define TOSHI_TPARTICLES_H

#include "toshi/TQuaternion.h"
#include "toshi/TSharedBuffer.h"
#include "toshi/TVector4.h"

class TParticleMesh;
class TParticleMaterial;

// The shared buffers of the particles.
typedef TSharedBuffer<TVector4, 32> TParticleV4Buffer;
typedef TSharedBuffer<TFLOAT, 32> TParticleFloatBuffer;
typedef TSharedBuffer<TUINT32, 32> TParticleUIntBuffer;
typedef TSharedBuffer<TUINT8, 32> TParticleUCharBuffer;
typedef TSharedBuffer<TQuaternion, 32> TParticleQuatBuffer;

// The base of the particles of a particle system (0x30 bytes), as in
// OpenToshi, where the bounding sphere is a TSphere and the vtable comes
// first. Code in game/Unk7F0A2F8C.cpp.
class TParticles {
public:
    // Writes the vertices of a particle to the locked mesh.
    typedef void (*t_SetVertsFn)(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    // Writes the indices of a_iNumParticles particles and returns their number.
    typedef TINT (*t_SetIndicesFn)(TParticleMesh *a_pMesh, TINT a_iNumParticles, TParticles *a_pParticles);

    TParticles();
    virtual ~TParticles();
    virtual void Initialise() = 0;
    virtual void Deinitialise();
    virtual TINT GetVertsPerNumParticles(TINT a_iNumParticles) { return a_iNumParticles * 4; }
    virtual TINT GetMaxNumParticles() { return m_iNumParticles; }
    virtual void SetNumRenderingParticles(TINT a_iNumParticles) { m_iNumRenderingParticles = a_iNumParticles; }
    virtual void SetNumParticles(TINT a_iNumParticles);
    virtual TBOOL IsVisible();
    // TFALSE when the particles are finished.
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    virtual void Render() = 0;

    TINT GetNumParticles() const TSTRIPPED;
    TINT GetNumRenderingParticles() const TSTRIPPED;

    // Whether the sphere is in the particle system's world planes.
    TBOOL IsSphereVisible(const TVector4 &a_rcCentre, TFLOAT a_fRadius);

    void RenderVerts(t_SetVertsFn a_fnSetPosition, t_SetVertsFn a_fnSetUV, t_SetVertsFn a_fnSetColour, t_SetIndicesFn a_fnSetIndices, TParticles *a_pParticles);
    // The default index writer.
    static TINT SetQuadIndices(TParticleMesh *a_pMesh, TINT a_iNumParticles, TParticles *a_pParticles);

    TVector4 m_oBoundingSphere __attribute__((aligned(16))); // 0x0: the centre and the radius
    TINT m_iNumParticles;                                    // 0x10
    TINT m_iNumRenderingParticles;                           // 0x14
    TINT m_iMaterial;                                        // 0x18: the material's number, or -1
    TFLOAT m_fLODDistanceScale;                              // 0x1C: 1/(LOD distance)^2
    TINT m_iMinNumParticles;                                 // 0x20
    // 0x24: vtable
};

inline TINT TParticles::GetNumParticles() const { return m_iNumParticles; }
inline TINT TParticles::GetNumRenderingParticles() const { return m_iNumRenderingParticles; }

#endif
