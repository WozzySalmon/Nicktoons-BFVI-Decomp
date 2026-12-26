#ifndef GAME_AMATERIALLIBRARYMANAGERLIST_H
#define GAME_AMATERIALLIBRARYMANAGERLIST_H

#include "toshi/TStaticSingleton.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class TTextureResourceHAL;

// A texture in a texture file or library (0x34 bytes).
struct TTextureDescription {
    // m_uiFormat, with the names of AT2TextureNode::Print as far as it has them
    enum {
        FORMAT_INTENSITY4 = 0x301,
        FORMAT_INTENSITY4A,
        FORMAT_INTENSITY8,
        FORMAT_INTENSITY8A,
        FORMAT_RGB565,
        FORMAT_RGB5A3,
        FORMAT_RGBA8,
        FORMAT_CMPR,
        FORMAT_Z8,
        FORMAT_Z16,
        FORMAT_Z24X8,
        FORMAT_INDEX4,
        FORMAT_INDEX4A,
        FORMAT_INDEX8,
        FORMAT_INDEX8A,
        FORMAT_INDEX8DUAL
    };

    TUINT m_uiFormat;       // 0x0
    const TCHAR *m_szName;  // 0x4
    TUINT m_uiWidth;        // 0x8
    TUINT m_uiHeight;       // 0xC
    TINT m_iUnused10;       // 0x10: 0 in every texture
    void *m_pData;          // 0x14
    TUINT m_uiAllocatedSize; // 0x18: at least m_uiDataSize; not read
    void *m_pPalette1;         // 0x1C
    void *m_pPalette2;         // 0x20
    TUINT m_uiPaletteEntries; // 0x24: 0, 16 or 256,
    TUINT m_uiPaletteFormat; // 0x28: and their format; the game always takes 2
    TUINT m_uiNumMipLevels;        // 0x2C
    TUINT m_uiDataSize;     // 0x30: with its mip levels; not read
};

// A texture made from a texture file's description (Unite's ATexture).
// Code in game/AMaterialLibrary.cpp.
class ATextureData {
public:
    ATextureData();
    ~ATextureData();

    // Makes the texture from a description of the file.
    TBOOL Create(void *a_pDescription);
    // Frees it.
    void Destroy();

    TINT m_iUnused00;            // 0x0
    TTextureResourceHAL *m_pTexture; // 0x4
};

// A texture, by name (0x14 bytes).
struct ATexture {
    ATextureData m_oData; // 0x0
    TString8 m_oName;      // 0x8
};

// The textures of a file: a pointer into the array and their number.
struct ATextureArray {
    ATextureArray() : m_pData(TNULL), m_iCount(0) {}

    TINT Size() const { return m_iCount; }

    ATexture *m_pData; // 0x0
    TINT m_iCount;                // 0x4
};

// The textures of a TRB file (".ttl", 0x160 bytes). Code in
// game/AMaterialLibrary.cpp.
class AMaterialLibrary : public T2DList<AMaterialLibrary>::Node {
public:
    AMaterialLibrary();
    ~AMaterialLibrary();

    void DestroyTextures();
    TBOOL LoadTRBFile(TTRB *a_pTRB);
    TBOOL LoadTTLData(void *a_pTextures);
    ATexture *GetTexture(TINT a_iIndex);
    // -1 when it has none of that name.
    TINT FindTextureIndex(const TCHAR *a_szName);

    TString8 m_oStr08;                // 0x8
    ATexture *m_pBlock;    // 0x14: the array with its count in front
    ATextureArray m_oTextures; // 0x18
    TTRB m_oUnused20;                    // 0x20
};

// The loaded texture files (0xC bytes). Code in game/AMaterialLibraryManagerList.cpp.
class AMaterialLibraryManagerList : public TStaticSingleton<AMaterialLibraryManagerList> {
public:
    AMaterialLibraryManagerList();
    ~AMaterialLibraryManagerList();

    void DeleteFiles();
    // Adds the textures of a TRB; TNULL when it has none.
    AMaterialLibrary *CreateLibraryFromTRB(TTRB *a_pTRB, const TCHAR *a_szName);
    // Removes and deletes them.
    void DestroyLibrary(AMaterialLibrary *a_pTextures);
    // The first file's texture of that name; also gives the file and the
    // texture's number in it.
    ATexture *FindTexture(const TCHAR *a_szName, AMaterialLibrary **a_ppFile, TINT *a_piIndex);

    static AMaterialLibraryManagerList *ms_pSingleton;
    // 1: a file's textures that an earlier one has are skipped.
    static TINT ms_iSkipLoadedTextures;

    T2DList<AMaterialLibrary> m_oFiles; // 0x4
};

#endif
