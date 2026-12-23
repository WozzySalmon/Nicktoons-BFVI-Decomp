#ifndef GAME_AWORLDSHADERHAL_H
#define GAME_AWORLDSHADERHAL_H

#include "game/AWorldShader.h"
#include "toshi/TOrderTable.h"
#include "toshi/TVector4.h"

// The GameCube version of the world shader (0x110 bytes). Code in
// game/Unk7F03A040.cpp.
class AWorldShaderHAL : public AWorldShader {
    TDECLARE_CLASS();

public:
    AWorldShaderHAL();
    virtual ~AWorldShaderHAL();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual void Render(void *a_pRenderPacket);
    virtual AWorldMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual AWorldMesh *CreateMesh(const TCHAR *a_szName);

    TINT m_iUnk1C;               // 0x1C
    TOrderTable m_oUnk20;        // 0x20
    TOrderTable m_aUnk34[3];     // 0x34
    TOrderTable m_oUnk70;        // 0x70
    TOrderTable m_aUnk84[3];     // 0x84
    TOrderTable m_oUnkC0;        // 0xC0
    TINT m_iUnkD4;               // 0xD4
    TVector4 m_vUnkE0;           // 0xE0
    TVector4 m_vUnkF0;           // 0xF0
    TUINT8 m_aUnk100[0x10];      // 0x100
};

#endif
