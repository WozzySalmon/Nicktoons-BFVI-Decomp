#ifndef GAME_ACHARACTERLOADER_H
#define GAME_ACHARACTERLOADER_H

#include "game/AMainThreadJob.h"
#include "game/ACharacterFile.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TStack.h"
#include "toshi/TTRB.h"

class AModelInstance;
class TRenderInterface;

template <> void T2DynamicVector<ACharacterFile>::Clear();

// The files of one character (0x2C bytes): its animations, its textures and
// the models that use them.
class ACharacterFiles {
public:
    ACharacterFiles();
    ~ACharacterFiles() {}

    ACharacterFile m_oKeyLibrary;             // 0x0: .tkl
    ACharacterFile m_oTextures;               // 0x8: .ttl
    T2DynamicVector<ACharacterFile> m_aModels; // 0x10: .trb
    TINT m_iNumModels;                      // 0x28
};

template <> void T2DynamicVector<ACharacterFiles>::Clear();

// Loads the characters' files that a folder lists in its FileList.txt (0x1574
// bytes). There is one for the level (lbl_80135084) and one for what is always
// there (lbl_80135088). Code in game/ACharacterFiles.cpp.
class ACharacterLoader {
public:
    ACharacterLoader(TBOOL a_bCommon);
    virtual ~ACharacterLoader();

    void LoadFileList(const TCHAR *a_szFolder);
    // Starts loading everything, or only the files of one model.
    TBOOL Load();
    TBOOL LoadModel(const TCHAR *a_szModel);
    // Lets go of all of them.
    void ReleaseAll();
    // Whether it is still loading.
    TBOOL IsLoading(TFLOAT a_fDeltaTime);

private:
    // What a file is, by the end of its name.
    TBOOL IsKeyLibrary(const TCHAR *a_szFile);
    TBOOL IsTextures(const TCHAR *a_szFile);
    TBOOL IsModel(const TCHAR *a_szFile);
    TBOOL IsSameModel(const TCHAR *a_szModel, const TCHAR *a_szFile);
    // Whether it is in the list already.
    TBOOL HasModel(const TCHAR *a_szFile);
    TBOOL HasTextures(const TCHAR *a_szFile);
    TBOOL HasKeyLibrary(const TCHAR *a_szFile);

    TStack<AKeyLibLoaderJob *, 256> m_oKeyLibraryJobs; // 0x0
    TStack<AMatLibLoaderJob *, 256> m_oTextureJobs; // 0x404
    TStack<TKeyframeLibrary *, 256> m_oKeyLibraries; // 0x808
    TStack<ATextureLibrary *, 256> m_oTextures;     // 0xC0C
    TStack<AModelInstance *, 256> m_oModels;        // 0x1010
    TTRB m_oTRB;                                    // 0x1414
    T2DynamicVector<ACharacterFiles> m_aCharacters;    // 0x1554
    TINT m_iNumCharacters;                          // 0x156C
};

// Whether a file belongs to a character that the player can be.
TBOOL IsPlayerFile(const TCHAR *a_szFile);

extern ACharacterLoader *lbl_80135084 __asm__("lbl_80135084");
extern ACharacterLoader *lbl_80135088 __asm__("lbl_80135088");

#endif
