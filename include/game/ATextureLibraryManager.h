#ifndef GAME_ATEXTURELIBRARYMANAGER_H
#define GAME_ATEXTURELIBRARYMANAGER_H

#include "game/AMaterialLibraryManagerList.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/T2DList.h"
#include "toshi/TTRB.h"
#include "toshi/T2GenericDynamicStack.h"

// A texture of a loaded library (0x58 bytes). Code in game/AT2TextureNode.cpp.
class AT2TextureNode : public T2DList<AT2TextureNode>::Node {
public:
    AT2TextureNode() : m_pLoaded(TNULL), m_iUseCount(0), m_pTexture(TNULL), m_bShared(TFALSE) {}
    // Empty, but it gives DeleteAll's delete its null test.
    ~AT2TextureNode() {}

    // Makes the texture from a description of a library file.
    void Load(void *a_pDescription);
    // Uses the texture of a texture file (AMaterialLibraryManagerList), which keeps it.
    void Share(ATexture *a_pTexture);
    void Unload();
    void Print() TSTRIPPED;

    ATextureData *m_pLoaded;  // 0x8
    TCHAR m_szName[0x40];     // 0xC
    TINT m_iUseCount;         // 0x4C
    TTextureResourceHAL *m_pTexture; // 0x50
    TBOOL m_bShared;          // 0x54: the texture isn't freed with this
};

// A loaded library (0x34 bytes).
class ATextureLibrary : public T2DList<ATextureLibrary>::Node {
public:
    ATextureLibrary();

    T2DynamicStack<AT2TextureNode *> m_oTextures; // 0x8
    void *m_pFile;                                   // 0x2C: its TTRB, or the AMaterialLibrary
    TBOOL m_bShared;                                 // 0x30: a AMaterialLibrary
};

// The texture libraries (0x20 bytes; TUnk7F05A498 in Nicktoons Unite!), kept
// in lbl_80135140. The class's name is from its message. Code in
// game/ATextureLibraryManager.cpp.
class ATextureLibraryManager : public TUnkSingletonBase<ATextureLibraryManager> {
public:
    ATextureLibraryManager();
    ~ATextureLibraryManager();

    // The texture of that name, or whose name ends with it.
    AT2TextureNode *FindTexture(const TCHAR *a_szName);
    ATextureLibrary *Unk7F0313AC(TTRB *a_pTRB);
    ATextureLibrary *LoadLibrary(const TCHAR *a_szPath);
    // The textures of a texture file.
    ATextureLibrary *AddLibrary(AMaterialLibrary *a_pTextures);
    ATextureLibrary *CreateLibrary(TTRB *a_pTRB);
    void DestroyLibrary(ATextureLibrary *a_pLibrary);
    // Makes the unused textures.
    void Create();
    void Destroy();
    void Unk7F0317F8();
    // Puts the prefix in front of a symbol's name.
    static const TCHAR *GetSymbolName(const TCHAR *a_szName);

    static ATextureLibraryManager *ms_pSingleton __asm__("lbl_80135140");
    static const TCHAR *ms_szPrefix __asm__("lbl_80135144");

    T2DList<AT2TextureNode> m_lTextures;   // 0x4
    T2DList<AT2TextureNode> m_lFree;       // 0xC
    T2DList<ATextureLibrary> m_lLibraries; // 0x14
    TBOOL m_bUnk1C;                        // 0x1C
};

#endif
