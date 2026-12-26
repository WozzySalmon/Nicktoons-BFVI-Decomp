#ifndef GAME_SAVELOADJOBS_H
#define GAME_SAVELOADJOBS_H

#include "game/GCSaveLoadState.h"

// The memory-card jobs (GCSaveLoadState), each in its own file
// (game/GCCheckCardState.cpp to game/GCSaveFinishedState.cpp). The names are ours;
// Nicktoons Unite! has them all but GCMessageState.

// The first job of every operation (0x1368 bytes): checks the card in slot A
// and mounts it, then starts the job for SaveLoadSKU's mode.
class GCCheckCardState : public GCSaveLoadState {
public:
    // m_iStep; the last: the reset button was pressed
    enum {
        STEP_Probe,
        STEP_Mounting,
        STEP_Serial,
        STEP_Checking,
        STEP_Finish,
        STEP_Reset
    };

    GCCheckCardState();
    virtual ~GCCheckCardState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    TUINT64 m_uiSerial; // 0x1358: the card's serial number
    TINT m_iStep;       // 0x1360

    static TUINT8 ms_aWorkArea[]; // the memory-card library's
};

// Looks for the save file and the free space on the card, then starts the
// job for the mode.
class GCFindFileState : public GCSaveLoadState {
public:
    GCFindFileState();
    virtual ~GCFindFileState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
};

// Shows a message with one answer, then ends the operation.
class GCMessageState : public GCSaveLoadState {
public:
    GCMessageState(TINT a_iText);
    virtual ~GCMessageState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
};

// Asks whether to delete a save file that can't be read, and deletes it
// (0x1358 bytes). It clears the three save slots first.
class GCDeleteFileState : public GCSaveLoadState {
public:
    // m_iChoice. The question before a new game has "Cancel" as the third answer
    enum {
        ANSWER_Continue = 1,
        ANSWER_Retry,
        ANSWER_CancelOrDelete,
        ANSWER_Delete
    };

    // m_iStep; the last: the reset button was pressed
    enum {
        STEP_None,
        STEP_Ask,
        STEP_Deleting,
        STEP_Failed,
        STEP_Reset
    };

    GCDeleteFileState();
    virtual ~GCDeleteFileState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    // 1 asks, 2 deletes, 3 says it failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep; // 0x1354
};

// Asks whether to format the card, and formats it (0x1360 bytes).
class GCFormatCardState : public GCSaveLoadState {
public:
    // m_iChoice. The question before a new game has "Cancel" as the third answer
    enum {
        ANSWER_Continue = 1,
        ANSWER_Retry,
        ANSWER_CancelOrFormat,
        ANSWER_Format,
        ANSWER_Yes = 1,
        ANSWER_No
    };

    // m_iStep; the last: the reset button was pressed
    enum {
        STEP_None,
        STEP_Ask,
        STEP_Confirm,
        STEP_Formatting,
        STEP_Failed,
        STEP_Reset
    };

    GCFormatCardState(TINT a_iNoIsUnusable, TBOOL a_bMessage);
    virtual ~GCFormatCardState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    // 1 asks, 2 asks again, 3 formats, 4 says it failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep;     // 0x1354
    TINT m_iNoIsUnusable;  // 0x1358: 1: the result of a "no" is RESULT_FileUnusable
    TBOOL m_bMessage; // 0x135C: say that autosave is off after a "no"
};

// A memory-card file's handle (Nintendo's CARDFileInfo).
struct CARDFileInfo {
    TINT m_iChannel;   // 0x0
    TINT m_iFileNo;    // 0x4
    TINT m_iOffset;    // 0x8
    TINT m_iLength;    // 0xC
    TUINT16 m_uiBlock; // 0x10
};

// A memory-card file's status (Nintendo's CARDStat, 0x6C bytes).
struct CARDStat {
    TCHAR m_szFileName[32];  // 0x00
    TUINT m_uiLength;        // 0x20
    TUINT m_uiTime;          // 0x24
    TCHAR m_acGameName[4];   // 0x28
    TCHAR m_acCompany[2];    // 0x2C
    TUINT8 m_uiBannerFormat; // 0x2E: bits 0-1 the banner's format, bit 2 the icon's animation
    TUINT8 m_uiPad2F;        // 0x2F
    TUINT m_uiIconAddr;      // 0x30
    TUINT16 m_uiIconFormat;  // 0x34: 2 bits per icon frame
    TUINT16 m_uiIconSpeed;   // 0x36: 2 bits per icon frame
    TUINT m_uiCommentAddr;   // 0x38
    TUINT m_uiOffsets[12];   // 0x3C
};

// Loads the save file (0x1370 bytes): checks that it is this game's, reads it
// into the save data and checks that.
class GCLoadFileState : public GCSaveLoadState {
public:
    // m_iStep; the last: the reset button was pressed
    enum {
        STEP_Open,
        STEP_Reading,
        STEP_Finish,
        STEP_Reset
    };

    GCLoadFileState();
    virtual ~GCLoadFileState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    TINT m_iStep;        // 0x1354
    CARDFileInfo m_oFile; // 0x1358
    TBOOL m_bWrongGame;  // 0x136C: the file is another game's
};

// The end of an operation (0x1360 bytes): with a_bSucceeded it shows a
// message for 1.5 seconds, else it asks whether to retry.
class GCFinishedState : public GCSaveLoadState {
public:
    // m_iChoice
    enum {
        ANSWER_Retry = 1,
        ANSWER_Continue,
        ANSWER_Cancel
    };

    GCFinishedState(TBOOL a_bSucceeded, TBOOL a_bMessage);
    // Removed by the linker (its constants are still there).
    TSTRIPPED GCFinishedState();
    virtual ~GCFinishedState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TBOOL m_bSucceeded; // 0x1354
    TBOOL m_bMessage;   // 0x1358: say that autosave is off after the second answer
    TFLOAT m_fTime;     // 0x135C: how long the message has been shown
};

// Shows the text a_iText with two or three answers (0x1364 bytes).
class GCQuestionState : public GCSaveLoadState {
public:
    GCQuestionState(TINT a_iText, TBOOL a_bCanQuit, TINT a_iFirstIsCancel, TINT a_iCanRetry, TBOOL a_bMessage);
    virtual ~GCQuestionState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TINT m_iFirstIsCancel;  // 0x1354: the first answer is "Cancel"
    TBOOL m_bCanQuit; // 0x1358: the third answer quits to the console's menu
    TINT m_iCanRetry;  // 0x135C: the second answer ends the operation, the third retries
    TBOOL m_bMessage; // 0x1360: say that autosave is off
};

// A question whose constructor no code calls (it was removed):
// while the card stays unmounted the first answer saves and the second ends
// with -6; once it is back the operation starts again.
class GCCardRemovedState : public GCSaveLoadState {
public:
    // m_iChoice
    enum {
        ANSWER_Save = 1,
        ANSWER_Cancel
    };

    TSTRIPPED GCCardRemovedState();
    virtual ~GCCardRemovedState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
};

// Saves (0x13E4 bytes): opens the save file or creates it, writes the save
// data, closes it and sets its icon and comment.
class GCSaveFileState : public GCSaveLoadState {
public:
    // m_iStep; the last: the reset button was pressed
    enum {
        STEP_Start,
        STEP_Open,
        STEP_Creating,
        STEP_Writing,
        STEP_Close,
        STEP_SettingStatus,
        STEP_Finish,
        STEP_Reset
    };

    GCSaveFileState(TINT a_iShowSaved);
    virtual ~GCSaveFileState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    // 1 opens, 2 creates, 3 writes, 4 closes, 5 sets the status, 6 ends.
    void SetStep(TINT a_iStep);

    TINT m_iStep;         // 0x1354
    TINT m_iFileNo;       // 0x1358
    CARDFileInfo m_oFile; // 0x135C
    CARDStat m_oStat; // 0x1370
    TINT m_iShowSaved;      // 0x13DC: a_iUnk
    TFLOAT m_fTime;       // 0x13E0: the time since the save began
};

// The end of a save (0x135C bytes): with a_bSucceeded it shows a message for
// 1.5 seconds, else it asks whether to retry.
class GCSaveFinishedState : public GCSaveLoadState {
public:
    // m_iChoice
    enum {
        ANSWER_Retry = 1,
        ANSWER_Continue
    };

    GCSaveFinishedState(TBOOL a_bSucceeded, TINT a_iShowSaved);
    virtual ~GCSaveFinishedState();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TBOOL m_bSucceeded; // 0x1354
    TFLOAT m_fTime;     // 0x1358: how long the message has been shown
};

// The memory-card library (Nintendo's SDK). The names are the SDK's, chosen by
// the arguments and the order of the calls; the code isn't in this project.
extern "C" {
TINT CARDProbeEx(TINT a_iChannel, TINT *a_piMemSize, TINT *a_piSectorSize) __asm__("CARDProbeEx");
TINT CARDMountAsync(TINT a_iChannel, void *a_pWorkArea, void (*a_fnDetach)(), void (*a_fnAttach)(TINT, TINT)) __asm__("CARDMountAsync");
TINT CARDCheckAsync(TINT a_iChannel, void *a_pCallback) __asm__("CARDCheckAsync");
TINT CARDGetResultCode(TINT a_iChannel) __asm__("CARDGetResultCode");
TINT CARDGetSerialNo(TINT a_iChannel, TUINT64 *a_puiSerial) __asm__("CARDGetSerialNo");
TINT CARDFreeBlocks(TINT a_iChannel, TINT *a_piBytesFree, TINT *a_piFilesFree) __asm__("CARDFreeBlocks");
TINT CARDFormatAsync(TINT a_iChannel, void *a_pCallback) __asm__("CARDFormatAsync");
TINT CARDOpen(TINT a_iChannel, const TCHAR *a_szFileName, CARDFileInfo *a_pFile) __asm__("CARDOpen");
TINT CARDFastOpen(TINT a_iChannel, TINT a_iFileNo, CARDFileInfo *a_pFile) __asm__("CARDFastOpen");
TINT CARDClose(CARDFileInfo *a_pFile) __asm__("CARDClose");
TINT CARDCreateAsync(TINT a_iChannel, const TCHAR *a_szFileName, TUINT a_uiSize, CARDFileInfo *a_pFile, void *a_pCallback) __asm__("CARDCreateAsync");
TINT CARDFastDeleteAsync(TINT a_iChannel, TINT a_iFileNo, void *a_pCallback) __asm__("CARDFastDeleteAsync");
TINT CARDReadAsync(CARDFileInfo *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback) __asm__("CARDReadAsync");
TINT CARDWriteAsync(CARDFileInfo *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback) __asm__("CARDWriteAsync");
TINT CARDGetStatus(TINT a_iChannel, TINT a_iFileNo, CARDStat *a_pStat) __asm__("CARDGetStatus");
TINT CARDSetStatusAsync(TINT a_iChannel, TINT a_iFileNo, CARDStat *a_pStat, void *a_pCallback) __asm__("CARDSetStatusAsync");
}

#endif
