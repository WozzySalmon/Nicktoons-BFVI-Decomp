#ifndef TOSHI_TTEXTURERESOURCEHAL_H
#define TOSHI_TTEXTURERESOURCEHAL_H

#include "toshi/Defines.h"

// A texture's data for GX (0xA4 bytes): its format, size, mip levels and
// pixels, with GX's texture and palette objects.
class TTextureResourceHAL {
public:
    // m_uiFlags: Unlock makes the smaller pictures; the data is in tiles already; it
    // takes two of GX's textures; it isn't repeated; it has alpha; the data isn't its own
    enum {
        FLAG_MakeMipmaps = 4,
        FLAG_Tiled = 8,
        FLAG_TwoMaps = 16,
        FLAG_Clamp = 32,
        FLAG_Alpha = 64,
        FLAG_ForeignData = 0x8000000,
        FLAG_Mipmaps = 0x10000000,
        FLAG_Indexed = 0x20000000,
        FLAG_Locked = 0x40000000,
        FLAG_Unlocked = 0x80000000
    };

    TTextureResourceHAL(TUINT a_uiFormat, TUINT a_uiPaletteFormat, TUINT a_uiWidth, TUINT a_uiHeight, TUINT a_uiFlags,
                 TUINT a_uiNumMipLevels, void *a_pData, void *a_pPalette1, void *a_pPalette2);

    // Frees the pixels and palettes unless they were given to it.
    ~TTextureResourceHAL();
    void Delete();
    void SetWrap(TUINT a_uiWrapS, TUINT a_uiWrapT);

    TUINT GetBitsPerTexel(TINT a_iFormat) const;
    void AlignToTile(TUINT *a_pW, TUINT *a_pH, TUINT a_uiType);
    TINT Bind(TINT a_iMap, TINT a_iDualMode);
    void BindDual(TINT a_iMap);
    void BindToMap(TINT a_iMap);
    void SetupDualStages(TUINT a_uiMode);
    void TileData();
    void Tile4Bit();
    void Tile8Bit();
    void Tile16Bit();
    void Tile32Bit();

    void InitTexObjects();
    void SetFilter(TUINT a_uiMagFilter, TUINT a_uiMinFilter);
    void GenerateMipmaps();
    void *Lock();
    void Unlock();

    // It takes two of GX's textures.
    TBOOL NeedsTwoMaps() const
    {
        if (m_uiFlags & FLAG_TwoMaps)
            return TTRUE;
        return TFALSE;
    }
    bool HasAlpha() const { return (m_uiFlags & FLAG_Alpha) != 0; }
    TINT GetGXFormat() const { return m_iFormat; }
    TINT GetGXTlutFormat() const { return m_iPaletteFormat; }

    TUINT8 m_aObj00[0x20]; // 0x0
    TUINT8 m_aObj20[0x20]; // 0x20
    TUINT8 *m_pData;       // 0x40
    TUINT32 m_uiFlags;     // 0x44
    TUINT8 m_aObj48[0x0C]; // 0x48
    TUINT8 m_aObj54[0x0C]; // 0x54
    TUINT32 m_uiTlut;     // 0x60
    void *m_pPalette1;        // 0x64
    void *m_pPalette2;        // 0x68
    TUINT16 m_uiPaletteEntries;     // 0x6C
    TUINT32 m_iFormat;      // 0x70: the GX format
    TUINT32 m_iPaletteFormat;      // 0x74: the format of its palette
    TUINT32 m_uiWrapS;     // 0x78
    TUINT32 m_uiWrapT;     // 0x7C
    TUINT32 m_uiMaxAniso;     // 0x80
    TUINT32 m_uiMagFilter;     // 0x84
    TUINT32 m_uiMinFilter;     // 0x88
    TFLOAT m_fMinLOD;       // 0x8C
    TFLOAT m_fMaxLOD;       // 0x90
    TFLOAT m_fLODBias;       // 0x94
    union {
        TUINT32 m_uiUnused98;      // 0x98
        TUINT16 m_auiSize98[2]; // 0x98
    };
    TUINT32 m_uiNumMipLevels; // 0x9C
    TUINT32 m_uiSize;  // 0xA0
};

#endif
