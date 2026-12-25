#ifndef GAME_ASKINSHADERHAL_H
#define GAME_ASKINSHADERHAL_H

#include "game/ASkinShader.h"
#include "toshi/TOrderTable.h"

// The GameCube version of the skin shader (0x94 bytes). Code in
// game/ASkinShaderHAL.cpp.
class ASkinShaderHAL : public ASkinShader {
    TDECLARE_CLASS();

public:
    ASkinShaderHAL();
    virtual ~ASkinShaderHAL();
    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush();
    virtual void EndFlush();
    virtual TBOOL Create();
    virtual void Render(void *a_pRenderPacket);
    virtual ASkinMaterial *CreateMaterial(const TCHAR *a_szName);
    virtual ASkinMesh *CreateMesh(const TCHAR *a_szName);
    virtual TINT AddLight(const TVector3 &a_rPosition, TFLOAT a_fIntensity) { return -1; }
    virtual void SetLight(TINT a_iIndex, const TVector3 &a_rPosition, TFLOAT a_fIntensity) {}
    virtual void RemoveLight(TINT a_iIndex) {}
    virtual void Unk30() {}
    virtual TFLOAT Unk31() { return 0.0f; }

    TOrderTable *GetOrderTable(TINT a_iIndex);

    TINT m_iUnused20;
    TOrderTable m_oTable0;
    TOrderTable m_aTables[3];
    TOrderTable m_oTable4;
    TINT m_iUnused88;
    ASkinMaterial *m_pNoMaterial;
    struct ASkinMeshBoneTable *m_pBones; // 0x90: of the mesh that is drawn
};

#endif
