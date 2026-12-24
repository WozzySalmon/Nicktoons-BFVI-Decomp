#ifndef GAME_AWORLDSHADERHAL_H
#define GAME_AWORLDSHADERHAL_H

#include "game/AWorldShader.h"
#include "toshi/TOrderTable.h"
#include "toshi/TVector4.h"

// The GameCube version of the world shader (0x110 bytes). Code in
// game/AWorldShaderHAL.cpp.
class AWorldShaderHAL : public AWorldShader {
    TDECLARE_CLASS();

public:
    AWorldShaderHAL();
    virtual ~AWorldShaderHAL();
    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);
    virtual AWorldMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual AWorldMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT Unk22() { return -1; }
    virtual void Unk23() {}
    virtual void Unk24() {}

    // The tables of the blended materials, by the material's order.
    TOrderTable *GetOrderTable(TINT a_iIndex);
    TOrderTable *GetOrderTable2(TINT a_iIndex);

    // Removed by the linker: only its 0.0f and 1.0f are left.
    void ResetUnkE0() TSTRIPPED;

    TINT m_iUnk1C;               // 0x1C
    TOrderTable m_oUnk20;        // 0x20
    TOrderTable m_aUnk34[3];     // 0x34
    TOrderTable m_oUnk70;        // 0x70
    TOrderTable m_aUnk84[3];     // 0x84
    TOrderTable m_oUnkC0;        // 0xC0
    TINT m_iUnkD4;               // 0xD4
    AWorldMaterial *m_pNoMaterial;    // 0xD8: the "no_mat" material
    TVector4 m_vUnkE0;           // 0xE0
    TVector4 m_vUnkF0;           // 0xF0
    TBOOL m_bUnk100;             // 0x100
};

#endif
