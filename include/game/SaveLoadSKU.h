#ifndef GAME_SAVELOADSKU_H
#define GAME_SAVELOADSKU_H

#include "game/GCSaveLoadState.h"
#include "game/SaveLoad.h"
#include "game/TUnk7F07237C.h"

class TUnk7F0A7C60;

// The GameCube's save/load state (0x2D4 bytes; Nicktoons Unite! has it too):
// it shows the save messages and runs the memory-card jobs. Its virtual
// functions after SaveLoad's each start one operation. Code in
// game/Unk7F0A83A0.cpp.
class SaveLoadSKU : public SaveLoad {
    TDECLARE_CLASS();

public:
    // m_iMode, by the function that starts it
    enum MODE {
        MODE_Load = 0,       // StartLoad
        MODE_Unk1 = 1,       // StartNewGameLoad
        MODE_Unk2 = 2,       // StartLoadGameLoad
        MODE_Unk3 = 3,       // StartNewGameSave
        MODE_Unk4 = 4,       // StartSettingsSave
        MODE_Unk5 = 5,       // StartEndLevelSave
        MODE_Unk6 = 6,       // Unk19
        MODE_Autosave = 7,   // StartAutosave: shows nothing
        MODE_Unk8 = 8,       // StartAutosaveCheck
        MODE_Unk9 = 9,       // Unk25
        MODE_None = 10
    };

    SaveLoadSKU(TUnk7F0A7C60 *a_pSaveData, TBOOL a_bUnk);
    virtual ~SaveLoadSKU();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual void StartLoad();
    virtual void StartSettingsSave();
    virtual void StartEndLevelSave();
    virtual void Unk19();
    virtual void StartAutosave();
    virtual void StartAutosaveCheck();
    virtual void StartLoadGameLoad();
    virtual void StartNewGameLoad();
    virtual void StartNewGameSave();
    virtual void Unk25();
    // The operation's result.
    virtual TINT GetResult() { return m_iResult; }

    // Loads the memory card file's icon and banner pictures, and frees them.
    static void LoadIcons();
    static void FreeIcons();
    // Loads a whole file into an aligned buffer.
    static void LoadFile(const TCHAR *a_szFileName, void **a_ppData, TUINT *a_puiSize);

    // Cancels and deletes the job.
    void CancelJob();
    // Shows a message for a_fTime seconds (TNULL hides it).
    void ShowText(const TWCHAR *a_wszText, TFLOAT a_fTime, TINT a_iUnk = 1);
    // Fills the save file's comment and its icon and banner pictures.
    void FillFileHeader();
    // Unmounts the card if the callbacks said so.
    void UnmountIfNeeded();
    void SetTextVisible(TBOOL a_bVisible);
    void SetTextTime(TFLOAT a_fTime);
    TINT GetMode() const TSTRIPPED;

    // The memory-card library's callbacks: they ask for the card to be
    // unmounted, or not any more.
    static void OnCardMounted(TINT a_iChannel, TINT a_iResult);
    static void OnCardRemoved();

    TINT m_iMode;                // 0x30
    GCSaveLoadState *m_pJob;     // 0x34
    TUnk7F07237C m_oText;        // 0x38
    TUINT8 m_aUnk2A0[0x4];       // 0x2A0
    TFLOAT m_fTextWidth;         // 0x2A4
    TFLOAT m_fTextTime;          // 0x2A8
    TUnk7F0A7C60 *m_pSaveData;   // 0x2AC
    TINT m_iResult;              // 0x2B0
    TBOOL m_bUnmount;            // 0x2B4
    TINT m_iCardResult;          // 0x2B8: the memory-card library's last result
    TINT m_iCardSize;            // 0x2BC
    TINT m_iSectorSize;          // 0x2C0
    TINT m_iFileNo;              // 0x2C4: the save file, or -1
    TINT m_iBytesFree;           // 0x2C8
    TINT m_iFilesFree;           // 0x2CC
    TUINT8 m_aUnk2D0[0x4];       // 0x2D0

    static SaveLoadSKU *ms_pSingleton;
    static const TCHAR *ms_szFileName; // the save file's name
    static void *ms_pIcon;
    static void *ms_pBanner;
};

inline TINT SaveLoadSKU::GetMode() const
{
    return m_iMode;
}

#endif
