#ifndef GAME_ASKINMESHHAL_H
#define GAME_ASKINMESHHAL_H

#include "game/ASkinShader.h"

// A part of a skinned mesh (0x18 bytes).
class TUnkMeshEntry {
public:
    TUINT32 m_uiUnk00;
    TUINT32 m_uiUnk04;
    TUINT8 m_aUnk08[0x10];
};

// A "LOD%d_Mesh_%d" of a model file.
class TUnkMeshData {
public:
    TUINT8 m_aUnk00[0xC];
    TUnkMeshEntry *m_pEntries; // 0xC
    TINT m_iCount;             // 0x10
    const TCHAR *m_szMaterial; // 0x14
};

// The GameCube version of the skin shader's mesh (0x20 bytes). Code in
// game/Unk7F037D68.cpp.
class ASkinMeshHAL : public ASkinMesh {
    TDECLARE_CLASS();

public:
    ASkinMeshHAL();
    virtual TBOOL Render() __asm__("fn_7F038EE4");
    virtual void OnDestroy();

    TBOOL Unk7F0397D0(void *a_pData);

    TUnkMeshData *m_pUnk18;
    TUINT32 m_iUnk1C;
};

#endif
