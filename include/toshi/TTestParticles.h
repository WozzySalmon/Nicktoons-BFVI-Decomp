#ifndef TOSHI_TTESTPARTICLES_H
#define TOSHI_TTESTPARTICLES_H

#include "toshi/TParticles.h"

// A particle that is a square facing the camera for three seconds
// (0x40 bytes). Code in toshi/TTestParticles.cpp.
class TTestParticles : public TParticles {
public:
    TTestParticles();
    virtual ~TTestParticles();
    virtual void Initialise();
    virtual void Deinitialise();
    virtual TINT GetVertsPerNumParticles(TINT a_iNumParticles);
    virtual TBOOL Update(TFLOAT a_fDeltaTime);
    virtual void Render();

    static void SetPosition(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetUV(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);
    static void SetColour(TParticleMesh *a_pMesh, TINT a_iVertIndex, TINT a_iParticle, TParticles *a_pParticles);

    TFLOAT m_fTime; // 0x30: its age
};

#endif
