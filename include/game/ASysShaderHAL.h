#ifndef GAME_ASYSSHADERHAL_H
#define GAME_ASYSSHADERHAL_H

#include "game/ASysShader.h"
#include "toshi/TOrderTable.h"

// The GameCube version of the system shader (0x60 bytes). Code in
// game/ASysShaderHAL.cpp.
class ASysShaderHAL : public ASysShader {
    TDECLARE_CLASS();

public:
    ASysShaderHAL();
    virtual ~ASysShaderHAL();

    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual void Render(void *a_pRenderPacket);
    virtual ASysMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASysMesh *CreateMesh(const TCHAR *a_szName);

    TOrderTable m_oOrderTable0; // 0x10
    TOrderTable m_oOrderTable1; // 0x24
    TOrderTable m_oOrderTable2; // 0x38
    TOrderTable m_oOrderTable3; // 0x4c
};

#endif
