#ifndef GAME_AMATERIALLIBRARYMANAGERLIST_H
#define GAME_AMATERIALLIBRARYMANAGERLIST_H

#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

class TUnk7F18585C;

// A texture in a texture file or library (0x34 bytes).
struct TTextureDescription {
    TUINT m_uiFormat;       // 0x0
    const TCHAR *m_szName;  // 0x4
    TUINT m_uiWidth;        // 0x8
    TUINT m_uiHeight;       // 0xC
    TINT m_iUnk10;
    void *m_pData;          // 0x14
    TINT m_iUnk18;
    void *m_pUnk1C;         // 0x1C
    void *m_pUnk20;         // 0x20
    TUINT8 m_aUnk24[8];
    TUINT m_uiUnk2C;        // 0x2C
    TINT m_iUnk30;
};

// A texture made from a texture file's description (Unite's TUnk7F060D94).
// Code in game/AMaterialLibrary.cpp.
class TUnk7F087060 {
public:
    TUnk7F087060();
    ~TUnk7F087060();

    // Makes the texture from a description of the file.
    TBOOL Unk7F08709C(void *a_pDescription);
    // Frees it.
    void Unk7F087230();

    TINT m_iUnk00;            // 0x0
    TUnk7F18585C *m_pTexture; // 0x4
};

// A texture, by name (0x14 bytes).
struct ATexture {
    TUnk7F087060 m_oUnk00; // 0x0
    TString8 m_oName;      // 0x8
};

// The textures of a file: a pointer into the array and their number.
struct TUnk7F087270Textures {
    TUnk7F087270Textures() : m_pData(TNULL), m_iCount(0) {}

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
    TUnk7F087270Textures m_oTextures; // 0x18
    TTRB m_oUnk20;                    // 0x20
};

// The loaded texture files (0xC bytes). Code in game/AMaterialLibraryManagerList.cpp.
class AMaterialLibraryManagerList : public TUnkSingletonBase<AMaterialLibraryManagerList> {
public:
    AMaterialLibraryManagerList();
    ~AMaterialLibraryManagerList();

    void Unk7F086DB0();
    // Adds the textures of a TRB; TNULL when it has none.
    AMaterialLibrary *CreateLibraryFromTRB(TTRB *a_pTRB, const TCHAR *a_szName);
    // Removes and deletes them.
    void DestroyLibrary(AMaterialLibrary *a_pTextures);
    // The first file's texture of that name; also gives the file and the
    // texture's number in it.
    ATexture *FindTexture(const TCHAR *a_szName, AMaterialLibrary **a_ppFile, TINT *a_piIndex);

    static AMaterialLibraryManagerList *ms_pSingleton __asm__("lbl_801352B8");
    // 1: a file's textures that an earlier one has are skipped.
    static TINT ms_iUnk801352BC __asm__("lbl_801352BC");

    T2DList<AMaterialLibrary> m_oFiles; // 0x4
};

#endif
