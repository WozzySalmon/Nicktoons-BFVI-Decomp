#ifndef GAME_TTEXTURERESOURCEHAL_H
#define GAME_TTEXTURERESOURCEHAL_H

#include "toshi/Defines.h"

// A texture's data for GX (0xA4 bytes): its format, size, mip levels and
// pixels, with GX's texture and palette objects.
class TTextureResourceHAL {
public:
    TTextureResourceHAL(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                 TUINT a_ui5, void *a_pData, void *a_pUnk0, void *a_pUnk1);

    // Frees the pixels and palettes unless they were given to it.
    ~TTextureResourceHAL();
    void Delete();
    void SetWrap(TUINT a_ui0, TUINT a_ui1);

    TUINT GetBitsPerTexel(TINT a_iFormat) const;
    void AlignToTile(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType);
    TINT Bind(TINT a_iUnk0, TINT a_iUnk1);
    void BindDual(TINT a_iUnk0);
    void BindToMap(TINT a_iUnk0);
    void SetupDualStages(TUINT a_ui0);
    void TileData();
    void Tile4Bit();
    void Tile8Bit();
    void Tile16Bit();
    void Tile32Bit();

    void InitTexObjects();
    void SetFilter(TUINT a_ui0, TUINT a_ui1);
    void GenerateMipmaps();
    void *Lock();
    void Unlock();

    // It takes two of GX's textures.
    TBOOL IsUnk10() const
    {
        if (m_uiFlags & 0x10)
            return TTRUE;
        return TFALSE;
    }
    bool IsUnk40() const { return (m_uiFlags & 0x40) != 0; }
    TINT GetGXFormat() const { return m_iFormat; }
    TINT GetGXTlutFormat() const { return m_iPaletteFormat; }

    TUINT8 m_aObj00[0x20]; // 0x0
    TUINT8 m_aObj20[0x20]; // 0x20
    TUINT8 *m_pData;       // 0x40
    TUINT32 m_uiFlags;     // 0x44
    TUINT8 m_aObj48[0x0C]; // 0x48
    TUINT8 m_aObj54[0x0C]; // 0x54
    TUINT32 m_uiUnk60;     // 0x60
    void *m_pUnk64;        // 0x64
    void *m_pUnk68;        // 0x68
    TUINT16 m_uiUnk6C;     // 0x6C
    TUINT32 m_iFormat;      // 0x70: the GX format
    TUINT32 m_iPaletteFormat;      // 0x74: the format of its palette
    TUINT32 m_uiUnk78;     // 0x78
    TUINT32 m_uiUnk7C;     // 0x7C
    TUINT32 m_uiUnk80;     // 0x80
    TUINT32 m_uiUnk84;     // 0x84
    TUINT32 m_uiUnk88;     // 0x88
    TFLOAT m_fUnk8C;       // 0x8C
    TFLOAT m_fUnk90;       // 0x90
    TFLOAT m_fUnk94;       // 0x94
    union {
        TUINT32 m_uiUnk98;      // 0x98
        TUINT16 m_auiSize98[2]; // 0x98
    };
    TUINT32 m_uiUnk9C; // 0x9C
    TUINT32 m_uiSize;  // 0xA0
};

#endif
