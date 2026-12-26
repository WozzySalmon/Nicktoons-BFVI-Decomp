#ifndef GAME_ASKINMATERIALHAL_H
#define GAME_ASKINMATERIALHAL_H

#include "game/ASkinShader.h"

class TOrderTable;

// The GameCube version of the skin shader's material (0x90 bytes). Code in
// game/ASkinShaderHAL.cpp.
class ASkinMaterialHAL : public ASkinMaterial {
    TDECLARE_CLASS();

public:
    // m_aiStageModes, as in AWorldMaterialHAL
    enum {
        STAGE_Default,
        STAGE_Modulate,
        STAGE_Additive,
        STAGE_Subtractive,
        STAGE_Decal
    };

    ASkinMaterialHAL();
    virtual void OnDestroy();
    virtual void PreRender();
    virtual void PostRender();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage);
    virtual void EnableEnvMap(TINT a_iUnused, TINT a_iIndex) { m_abEnvMaps[a_iIndex] = 1; }

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnused);
    // The order table of a blended material, from its flags.
    void SetBlendOrderTable();

    TBOOL IsFlag(TUINT32 a_uiFlag) const TSTRIPPED;

    TFLOAT m_afOffsetU[4];         // 0x54
    TFLOAT m_afOffsetV[4];         // 0x64
    TUINT8 m_uiAlphaReference;  // 0x74
    TUINT8 m_abEnvMaps[4];      // 0x75: whether each stage reflects its surroundings
    TOrderTable *m_pOrderTable; // 0x7C
    TINT m_aiStageModes[4];          // 0x80: how each stage is mixed
};

inline TBOOL ASkinMaterialHAL::IsFlag(TUINT32 a_uiFlag) const { return (m_eFlags & a_uiFlag) != 0; }

#endif
