#ifndef GAME_ASUBTITLEMANAGER_H
#define GAME_ASUBTITLEMANAGER_H

#include "game/T2GUITextBox.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2SList.h"
#include "toshi/TTRB.h"

// The subtitles.

// A line of a voice or film.
struct ASubtitleLine {
    TINT m_iStart;           // 0x0: in ms
    TINT m_iEnd;             // 0x4
    const TWCHAR *m_wszText; // 0x8
};

struct ASubtitleSubHeader {
    TINT m_iCount;
    ASubtitleLine m_aItems[1];
};

// The subtitles of one voice or film (0x98 bytes). Code in
// game/ASubtitle.cpp.
class ASubtitle : public T2GenericSList::Node {
public:
    ASubtitle();
    virtual ~ASubtitle();

    // Forgets the lines.
    void Reset();
    // Shows these lines from now on.
    void Start(ASubtitleSubHeader *a_pData);
    // Fits them into a_fLength seconds.
    void SetLength(TFLOAT a_fLength);
    void SetTime(TFLOAT a_fTime);
    // Returns TFALSE when there is no line now.
    TBOOL Update(TFLOAT a_fDeltaTime);
    // Adds the text to the GUI.
    void Show();

    T2GUITextBox &GetText() TSTRIPPED;

    ASubtitleSubHeader *m_pData; // 0x4
    TINT m_iItem;              // 0x8: the line that is shown
    TFLOAT m_fTime;            // 0xC
    const TWCHAR *m_wszText;   // 0x10
    T2GUITextBox m_oText;      // 0x14
    TFLOAT m_fScale;           // 0x90: of the lines' times
};

inline T2GUITextBox &ASubtitle::GetText() { return m_oText; }

// Their file, and the ones that are shown (0x160 bytes). Code in
// game/ASubtitleManager.cpp.
class ASubtitleManager : public TStaticSingleton<ASubtitleManager> {
public:
    enum {
        MAX_SUBTITLES = 10,
        BUFFER_SIZE = 0x21000
    };

    ASubtitleManager();
    virtual ~ASubtitleManager();

    TBOOL Update(TFLOAT a_fDeltaTime);
    // Loads the file of the language.
    TBOOL Load(TINT a_iLanguage);
    void *FindSubtitles(const TCHAR *a_szName);
    // Starts the subtitles with this name; a_iMask has a bit for each setting
    // they are shown with. a_fLength is how long they take, or -1.0f. Those
    // with a_bUpdate go on by themselves.
    ASubtitle *Start(const TCHAR *a_szName, TINT a_iMask, TFLOAT a_fLength, TBOOL a_bUpdate);
    // Ends them.
    void Stop(ASubtitle *a_pSubtitles);
    // The file is loaded into m_pBuffer.
    void *Alloc(TUINT32 a_uiSize);
    static void *TRBAlloc(TTRB::AllocType a_eType, TUINT32 a_uiSize, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);
    static void TRBFree(TTRB::AllocType a_eType, void *a_pMem, TINT16 a_iAlignment, TUINT32 a_uiUnk, void *a_pUserData);

    // Whether there are any now.
    TBOOL HasSubtitles() const TSTRIPPED;

    static ASubtitleManager *ms_pSingleton __asm__("lbl_801354F8");

    T2SList<ASubtitle> m_oUpdated; // 0x4: those with a_bUpdate
    T2SList<ASubtitle> m_oShown;   // 0x8: the others
    T2SList<ASubtitle> m_oFree;    // 0xC
    TBOOL m_bPaused;           // 0x10
    TTRB m_oTRB;               // 0x14
    TUINT8 *m_pBuffer;         // 0x154
    TUINT8 *m_pBufferPos;      // 0x158
};

inline TBOOL ASubtitleManager::HasSubtitles() const { return !m_oUpdated.IsEmpty() || !m_oShown.IsEmpty(); }

#endif
