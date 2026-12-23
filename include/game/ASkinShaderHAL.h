#ifndef GAME_ASKINSHADERHAL_H
#define GAME_ASKINSHADERHAL_H

#include "game/ASkinShader.h"
#include "toshi/TOrderTable.h"

// The GameCube version of the skin shader (0x94 bytes). Code in
// game/Unk7F037D68.cpp.
class ASkinShaderHAL : public ASkinShader {
    TDECLARE_CLASS();

public:
    ASkinShaderHAL();
    virtual ~ASkinShaderHAL();
    virtual void OnDestroy() __asm__("fn_7F038094");
    virtual void Flush() __asm__("fn_7F03813C");
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket) __asm__("fn_7F039050");
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) __asm__("fn_7F039A68");
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) __asm__("fn_7F039A70");
    virtual void RemoveLight(TINT a_iIndex) __asm__("fn_7F039A74");
    virtual void Unk30() __asm__("fn_7F039A78");
    virtual TFLOAT Unk31() __asm__("fn_7F039A7C");

    TOrderTable *GetOrderTable(TINT a_iIndex) __asm__("GetOrderTable__14ASkinShaderHALi");

    TINT m_iUnk20;
    TOrderTable m_oTable0;
    TOrderTable m_aTables[3];
    TOrderTable m_oTable4;
    TINT m_iUnk88;
    ASkinMaterial *m_pUnk8C;
    TINT m_iUnk90;
};

#endif
