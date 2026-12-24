#ifndef GAME_ACHARACTERSTREAMER_H
#define GAME_ACHARACTERSTREAMER_H

#include "game/AMainThreadJob.h"
#include "toshi/TString8.h"

// The files of one character (0xC28 bytes): its animations, its textures and
// the models that use them.
struct ACharacterStreamerFiles {
    TString8 m_strKeyLibrary;        // 0x0: .tkl
    TString8 m_strTextures;          // 0xC: .ttl
    TString8 m_astrModels[256];      // 0x18: .trb
    TINT m_iNumModels;               // 0xC18
    TTRB *m_pTRB;                    // 0xC1C: with all of them
    ATextureLibrary *m_pTextures;    // 0xC20
    TKeyframeLibrary *m_pKeyLibrary; // 0xC24
};

// Loads the characters that a folder lists in its FileList.txt, one after the
// other (0x30E1C bytes). There is one for what is always there (lbl_80135090)
// and one for the level (lbl_8013508C). Code in game/ACharacterStreamer.cpp.
class ACharacterStreamer {
public:
    enum { MAX_CHARACTERS = 64 };

    enum STATE {
        STATE_None,
        STATE_StartKeyLibrary,
        STATE_LoadKeyLibrary,
        STATE_StartTRB,
        STATE_LoadTRB,
        STATE_Create,
        STATE_Done
    };

    ACharacterStreamer(TBOOL a_bCommon);
    virtual ~ACharacterStreamer();

    // The folder with the files.
    void ReadFileList(const TCHAR *a_szFolder);
    // Starts loading.
    TBOOL StartLoading();
    void Unload();
    // Whether it is still loading.
    TBOOL UpdateLoading(TFLOAT a_fDeltaTime);

private:
    // A file's name without its folder and its end, in small letters.
    static const TCHAR *GetName(const TCHAR *a_szFile);
    // What a file is, by the end of its name.
    TBOOL IsKeyLibrary(const TCHAR *a_szFile);
    TBOOL IsTextures(const TCHAR *a_szFile);
    TBOOL IsModel(const TCHAR *a_szFile);
    // Whether it is in the list already.
    TBOOL HasModel(const TCHAR *a_szFile);
    TBOOL HasTextures(const TCHAR *a_szFile);
    TBOOL HasKeyLibrary(const TCHAR *a_szFile);

    AKeyLibLoaderJob *m_pKeyLibraryJob; // 0x0
    ATRBLoaderJob *m_pTRBJob;       // 0x4
    TINT m_iUnk8;                   // 0x8
    TUINT8 m_aUnkC[0x400];
    ACharacterStreamerFiles m_aCharacters[MAX_CHARACTERS]; // 0x40C
    TINT m_iNumCharacters;                               // 0x30E0C
    TINT m_iCurrent;                                     // 0x30E10
    STATE m_eState;                                      // 0x30E14
};

extern ACharacterStreamer *lbl_80135090 __asm__("lbl_80135090");
extern ACharacterStreamer *lbl_8013508C __asm__("lbl_8013508C");

#endif
