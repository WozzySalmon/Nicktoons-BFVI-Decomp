#ifndef GAME_SAVELOADJOBS_H
#define GAME_SAVELOADJOBS_H

#include "game/GCSaveLoadState.h"

// The memory-card jobs (GCSaveLoadState), each in its own file
// (game/Unk7F0A9044.cpp to game/Unk7F0ACA44.cpp). The names are the addresses
// of their constructors; Nicktoons Unite! has them all but TUnk7F0AA8D4.

// The first job of every operation (0x1368 bytes): checks the card in slot A
// and mounts it, then starts the job for SaveLoadSKU's mode.
class TUnk7F0A9044 : public GCSaveLoadState {
public:
    TUnk7F0A9044();
    virtual ~TUnk7F0A9044();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    TUINT64 m_uiSerial; // 0x1358: the card's serial number
    TINT m_iStep;       // 0x1360: 5 when the reset button was pressed
};

// Looks for the save file and the free space on the card, then starts the
// job for the mode.
class TUnk7F0AA100 : public GCSaveLoadState {
public:
    TUnk7F0AA100();
    virtual ~TUnk7F0AA100();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
};

// Shows a message with one answer, then ends the operation.
class TUnk7F0AA8D4 : public GCSaveLoadState {
public:
    TUnk7F0AA8D4(TINT a_iText);
    virtual ~TUnk7F0AA8D4();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
};

// Asks whether to delete a save file that can't be read, and deletes it
// (0x1358 bytes). It clears the three save slots first.
class TUnk7F0AA9D4 : public GCSaveLoadState {
public:
    TUnk7F0AA9D4();
    virtual ~TUnk7F0AA9D4();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    // 1 asks, 2 deletes, 3 says it failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep; // 0x1354: 4 when the reset button was pressed
};

// Asks whether to format the card, and formats it (0x1360 bytes).
class TUnk7F0AAF6C : public GCSaveLoadState {
public:
    TUnk7F0AAF6C(TINT a_iUnk1, TBOOL a_bMessage);
    virtual ~TUnk7F0AAF6C();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    // 1 asks, 2 asks again, 3 formats, 4 says it failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep;     // 0x1354: 5 when the reset button was pressed
    TINT m_iUnk1358;  // 0x1358: 1: the result of a "no" is -3
    TBOOL m_bMessage; // 0x135C: say that autosave is off after a "no"
};

// A memory-card file's handle (Nintendo's CARDFileInfo).
struct TUnkCardFile {
    TINT m_iChannel;   // 0x0
    TINT m_iFileNo;    // 0x4
    TINT m_iOffset;    // 0x8
    TINT m_iLength;    // 0xC
    TUINT16 m_uiBlock; // 0x10
};

// A memory-card file's status (Nintendo's CARDStat, 0x6C bytes).
struct TUnkCardStat {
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
class TUnk7F0AB6AC : public GCSaveLoadState {
public:
    TUnk7F0AB6AC();
    virtual ~TUnk7F0AB6AC();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    TINT m_iStep;        // 0x1354: 3 when the reset button was pressed
    TUnkCardFile m_oFile; // 0x1358
    TBOOL m_bWrongGame;  // 0x136C: the file is another game's
};

// The end of an operation (0x1360 bytes): with a_bSucceeded it shows a
// message for 1.5 seconds, else it asks whether to retry.
class TUnk7F0ABB1C : public GCSaveLoadState {
public:
    TUnk7F0ABB1C(TBOOL a_bSucceeded, TBOOL a_bMessage);
    // Removed by the linker (its constants are still there).
    TSTRIPPED TUnk7F0ABB1C();
    virtual ~TUnk7F0ABB1C();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TBOOL m_bSucceeded; // 0x1354
    TBOOL m_bMessage;   // 0x1358: say that autosave is off after the second answer
    TFLOAT m_fTime;     // 0x135C: how long the message has been shown
};

// Shows the text a_iText with two or three answers (0x1364 bytes).
class TUnk7F0ABE3C : public GCSaveLoadState {
public:
    TUnk7F0ABE3C(TINT a_iText, TBOOL a_bCanQuit, TINT a_iUnk2, TINT a_iUnk3, TBOOL a_bMessage);
    virtual ~TUnk7F0ABE3C();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TINT m_iUnk1354;  // 0x1354: a_iUnk2: the first answer's result is -6
    TBOOL m_bCanQuit; // 0x1358: the third answer quits to the console's menu
    TINT m_iUnk135C;  // 0x135C: a_iUnk3: the second answer ends the operation, the third retries
    TBOOL m_bMessage; // 0x1360: say that autosave is off
};

// A question whose constructor no code calls (it was removed, so the class
// has the address of its destructor): while the card stays unmounted the
// first answer saves and the second ends with -6; once it is back the
// operation starts again.
class TUnk7F0AC1E4 : public GCSaveLoadState {
public:
    TSTRIPPED TUnk7F0AC1E4();
    virtual ~TUnk7F0AC1E4();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
};

// Saves (0x13E4 bytes): opens the save file or creates it, writes the save
// data, closes it and sets its icon and comment.
class TUnk7F0AC32C : public GCSaveLoadState {
public:
    TUnk7F0AC32C(TINT a_iUnk);
    virtual ~TUnk7F0AC32C();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    virtual void Cancel();

    // 1 opens, 2 creates, 3 writes, 4 closes, 5 sets the status, 6 ends.
    void SetStep(TINT a_iStep);

    TINT m_iStep;         // 0x1354: 7 when the reset button was pressed
    TINT m_iFileNo;       // 0x1358
    TUnkCardFile m_oFile; // 0x135C
    TUnkCardStat m_oStat; // 0x1370
    TINT m_iUnk13DC;      // 0x13DC: a_iUnk
    TFLOAT m_fTime;       // 0x13E0: the time since the save began
};

// The end of a save (0x135C bytes): with a_bSucceeded it shows a message for
// 1.5 seconds, else it asks whether to retry.
class TUnk7F0ACA44 : public GCSaveLoadState {
public:
    TUnk7F0ACA44(TBOOL a_bSucceeded, TINT a_iUnk);
    virtual ~TUnk7F0ACA44();
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);

    TBOOL m_bSucceeded; // 0x1354
    TFLOAT m_fTime;     // 0x1358: how long the message has been shown
};

// The memory-card library (Nintendo's SDK). The names are the SDK's, chosen by
// the arguments and the order of the calls; the code isn't in this project.
extern "C" {
TINT CARDProbeEx(TINT a_iChannel, TINT *a_piMemSize, TINT *a_piSectorSize) __asm__("fn_800343C0");
TINT CARDMountAsync(TINT a_iChannel, void *a_pWorkArea, void (*a_fnDetach)(), void (*a_fnAttach)(TINT, TINT)) __asm__("fn_80034AC8");
TINT CARDCheckAsync(TINT a_iChannel, void *a_pCallback) __asm__("fn_800342CC");
TINT CARDGetResultCode(TINT a_iChannel) __asm__("fn_80032B64");
TINT CARDGetSerialNo(TINT a_iChannel, TUINT64 *a_puiSerial) __asm__("fn_80036C34");
TINT CARDFreeBlocks(TINT a_iChannel, TINT *a_piBytesFree, TINT *a_piFilesFree) __asm__("fn_80032B94");
TINT CARDFormatAsync(TINT a_iChannel, void *a_pCallback) __asm__("fn_8003554C");
TINT CARDOpen(TINT a_iChannel, const TCHAR *a_szFileName, TUnkCardFile *a_pFile) __asm__("fn_800359BC");
TINT CARDFastOpen(TINT a_iChannel, TINT a_iFileNo, TUnkCardFile *a_pFile) __asm__("fn_800358B8");
TINT CARDClose(TUnkCardFile *a_pFile) __asm__("fn_80035AD8");
TINT CARDCreateAsync(TINT a_iChannel, const TCHAR *a_szFileName, TUINT a_uiSize, TUnkCardFile *a_pFile, void *a_pCallback) __asm__("fn_80035C64");
TINT CARDFastDeleteAsync(TINT a_iChannel, TINT a_iFileNo, void *a_pCallback) __asm__("fn_80036688");
TINT CARDReadAsync(TUnkCardFile *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback) __asm__("fn_8003616C");
TINT CARDWriteAsync(TUnkCardFile *a_pFile, void *a_pBuffer, TINT a_iLength, TINT a_iOffset, void *a_pCallback) __asm__("fn_800364D0");
TINT CARDGetStatus(TINT a_iChannel, TINT a_iFileNo, TUnkCardStat *a_pStat) __asm__("fn_800369AC");
TINT CARDSetStatusAsync(TINT a_iChannel, TINT a_iFileNo, TUnkCardStat *a_pStat, void *a_pCallback) __asm__("fn_80036AC0");
}

#endif
