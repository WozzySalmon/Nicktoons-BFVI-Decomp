#ifndef GAME_AWORLDMATERIALHAL_H
#define GAME_AWORLDMATERIALHAL_H

#include "game/AWorldShader.h"

class TOrderTable;

// The GameCube version of the world shader's material (0x9C bytes). Code in
// game/AWorldShaderHAL.cpp.
class AWorldMaterialHAL : public AWorldMaterial {
    TDECLARE_CLASS();

public:
    // m_aiStageModes: how a texture is mixed with what is there. The names are ours;
    // STAGE_Decal goes by the texture's own alpha
    enum {
        STAGE_Default,
        STAGE_Modulate,
        STAGE_Additive,
        STAGE_Subtractive,
        STAGE_Decal,
        STAGE_TwoTextures,
        STAGE_Instanced
    };

    AWorldMaterialHAL();
    virtual void OnDestroy();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void PreRender();
    virtual void PostRender();
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage);
    virtual void DisableDepthTest(TINT a_iStage) { m_aiDepthTest[a_iStage] = 0; }

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnused);
    // The order table of a blended material, from its flags.
    void SetBlendOrderTable();
    void SetBlendOrderTable2();

    TBOOL IsFlag(TUINT32 a_uiFlag) const TSTRIPPED;
    void SetDepthFlags(TINT a_iFlags) TSTRIPPED;
    void ClearDepthFlags(TINT a_iFlags) TSTRIPPED;
    TBOOL IsDepthFlag(TINT a_iFlag) const TSTRIPPED;

    TOrderTable *m_pOrderTable; // 0x70
    TUINT8 m_auiUnused74[4];    // 0x74: 1 for each stage, never read
    TUINT8 m_uiAlphaReference;  // 0x78
    TUINT8 m_uiDepthFlags;      // 0x79: 1 tests the depth, 2 writes it
    TINT m_aiStageModes[4];          // 0x7C: how each stage is mixed
    TINT m_aiDepthTest[4];          // 0x8C
};

inline TBOOL AWorldMaterialHAL::IsFlag(TUINT32 a_uiFlag) const { return (m_eFlags & a_uiFlag) != 0; }
inline void AWorldMaterialHAL::SetDepthFlags(TINT a_iFlags) { m_uiDepthFlags |= a_iFlags; }
inline void AWorldMaterialHAL::ClearDepthFlags(TINT a_iFlags) { m_uiDepthFlags &= ~a_iFlags; }
inline TBOOL AWorldMaterialHAL::IsDepthFlag(TINT a_iFlag) const { return (m_uiDepthFlags & a_iFlag) != 0; }

#endif
