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

    void SetAmbientColour(const TVector3 &a_rcColour) { m_oUnk58 = a_rcColour; }
    void SetLightColour(const TVector3 &a_rcColour) { m_oUnk64 = a_rcColour; }
    void SetLightDirection(const TVector3 &a_rcDirection) { m_oUnk70 = a_rcDirection; }
    void SetAlpha(TFLOAT a_fAlpha) { m_auiUnk7C = (TUINT8)(a_fAlpha * 255.0f); }

    TRenderPacket *m_pNextPacket; // 0x0
    TUINT8 m_aUnk04[0x4];         // 0x4
    TMesh *m_pMesh;               // 0x8
    TUINT8 m_aUnk0C[0x4];         // 0xC..0xF
    TMatrix44 m_oModelViewMatrix; // 0x10
    TUINT32 m_uiUnk50;            // 0x50
    TMaterial *m_pUnk54;          // 0x54
    TVector3 m_oUnk58;            // 0x58
    TVector3 m_oUnk64;            // 0x64
    TVector3 m_oUnk70;            // 0x70
    TUINT8 m_auiUnk7C;            // 0x7C
    TUINT8 m_aUnk7D[0x13];        // 0x7D..0x8F (sizeof == 0x90)
};

#endif
