#ifndef TOSHI_TRENDERPACKET_H
#define TOSHI_TRENDERPACKET_H

#include "toshi/TMatrix44.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class TMesh;
class TMaterial;

class TRenderPacket {
public:
    ~TRenderPacket();
    TRenderPacket *SetNextPacket(TRenderPacket *a_pNextPacket);
    void SetMesh(TMesh *a_pMesh);
    void SetModelViewMatrix(const TMatrix44 &a_rMatrix);

    TRenderPacket *GetNextPacket() const { return m_pNextPacket; }
    TMesh *GetMesh() const { return m_pMesh; }

    void SetAmbientColour(const TVector3 &a_rcColour) { m_vAmbientColour = a_rcColour; }
    void SetLightColour(const TVector3 &a_rcColour) { m_vLightColour = a_rcColour; }
    void SetLightDirection(const TVector3 &a_rcDirection) { m_vLightDirection = a_rcDirection; }
    void SetAlpha(TFLOAT a_fAlpha) { m_uiAlpha = (TUINT8)(a_fAlpha * 255.0f); }
    void SetShadeCoefficient(TFLOAT a_fCoefficient) { m_uiShadeCoefficient = (TUINT8)(a_fCoefficient * 255.0f); }

    TRenderPacket *m_pNextPacket; // 0x0
    void *m_pUserData;            // 0x4: OpenBarnyard's; not used here
    TMesh *m_pMesh;               // 0x8
    TMatrix44 m_oModelViewMatrix; // 0x10
    TUINT32 m_uiSkeletonInstance;            // 0x50
    TMaterial *m_pMaterial;          // 0x54
    TVector3 m_vAmbientColour;            // 0x58
    TVector3 m_vLightColour;            // 0x64
    TVector3 m_vLightDirection;            // 0x70
    TUINT8 m_uiAlpha;            // 0x7C
    TUINT8 m_uiShadeCoefficient;             // 0x7D
    TFLOAT m_fUnused80;          // 0x80: OpenBarnyard has m_fAlpha here. Something is: the packet is 0x90 bytes
};

#endif
