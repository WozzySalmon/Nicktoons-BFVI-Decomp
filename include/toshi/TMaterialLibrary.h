#ifndef TOSHI_TMATERIALLIBRARY_H
#define TOSHI_TMATERIALLIBRARY_H

#include "toshi/Defines.h"

// The settings of one texture stage (0x28 bytes).
struct TMaterialTableEntry {
    // m_eAnimation
    enum {
        Animation_None,
        Animation_Offset,
        Animation_Sprite,
        Animation_RandomSprite
    };

    // m_iUFunction and m_iVFunction
    enum {
        UVFunction_None,
        UVFunction_Sawtooth,
        UVFunction_Sine,
        UVFunction_Triangle,
        UVFunction_Square
    };

    // m_eBlendMode; the names of AMaterialManager::GetBlendModeName
    enum {
        BlendMode_Opaque,
        BlendMode_Modulate,
        BlendMode_Additive,
        BlendMode_Subtractive,
        BlendMode_ZPass,
        BlendMode_NoZWrite,
        BlendMode_NoZWriteAlpha,
        BlendMode_Translucent
    };

    TINT m_iUnused00;          // 0x0
    TINT m_eBlendMode;      // 0x4: names in AMaterialManager::GetBlendModeName
    const TCHAR *m_szTexture; // 0x8
    TINT m_eAnimation;      // 0xC: 1 moves, 2 and 3 go through pictures (3 at random)
    TINT m_iUFunction;      // 0x10: or the number of columns
    TINT m_iVFunction;      // 0x14: or the number of rows
    TFLOAT m_fUParam1;      // 0x18: or the pictures a second
    TFLOAT m_fUParam2;      // 0x1C
    TFLOAT m_fVParam1;      // 0x20
    TFLOAT m_fVParam2;      // 0x24
};

// The settings of a material (0x14 bytes), from data/materials.trb. Code in
// toshi/TMaterialLibrary.cpp.
class TMaterialLibrary {
public:
    // m_eCullMode; the names of AMaterialManager::GetCullModeName
    enum {
        CullMode_Default,
        CullMode_Back,
        CullMode_Front,
        CullMode_None
    };

    // m_eOrderTable; the names of AMaterialManager::GetOrderTableName
    enum {
        OrderTable_First,
        OrderTable_Second,
        OrderTable_Third
    };

    // The name of a stage's texture.
    const TCHAR *GetTextureName(TINT a_iIndex);
    TMaterialTableEntry &GetEntry(TINT a_iIndex);

    const TCHAR *m_szName;           // 0x0
    TINT m_eOrderTable;              // 0x4: AMaterialManager::GetOrderTableName
    TINT m_eCullMode;                // 0x8: AMaterialManager::GetCullModeName
    TMaterialTableEntry *m_pEntries; // 0xC
    TINT m_iNumEntries;              // 0x10
};

#endif
