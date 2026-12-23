#ifndef GAME_AWORLDMATERIALHAL_H
#define GAME_AWORLDMATERIALHAL_H

#include "game/AWorldShader.h"

class TOrderTable;

// The GameCube version of the world shader's material (0x9C bytes). Code in
// game/Unk7F03A040.cpp.
class AWorldMaterialHAL : public AWorldMaterial {
    TDECLARE_CLASS();

public:
    AWorldMaterialHAL();
    virtual void OnDestroy();
    virtual TBOOL Create(BLENDMODE a_eBlendMode);
    virtual void PreRender();
    virtual void PostRender();
    virtual void SetBlendMode(BLENDMODE a_eBlendMode, TINT a_iStage);
    virtual void Unk7F039FC4(TINT a_iStage) { m_aiUnk8C[a_iStage] = 0; }

    void SetOrderTable(TOrderTable *a_pOrderTable, TINT a_iUnk);
    void Unk7F03A8F4();
    void Unk7F03A998();

    TOrderTable *m_pOrderTable; // 0x70
    TUINT8 m_auiUnk74[4];       // 0x74
    TUINT8 m_uiAlphaReference;  // 0x78
    TUINT8 m_uiUnk79;           // 0x79
    TINT m_aiUnk7C[4];          // 0x7C: how each stage is mixed
    TINT m_aiUnk8C[4];          // 0x8C
};

#endif
