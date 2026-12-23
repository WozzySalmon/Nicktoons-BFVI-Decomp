#ifndef GAME_TUNK80135550_H
#define GAME_TUNK80135550_H

#include "game/TUnkSingletonBase.h"
#include "toshi/TStack.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"

// A data file that stays loaded while something uses it (0x16C bytes).
class TUnk7F0CB69C {
public:
    virtual ~TUnk7F0CB69C();
    // What the file's name ends with.
    virtual const TCHAR *GetFileName();

    void Load() __asm__("fn_7F0CB69C");
    // The symbol with this name, or else the file's main one.
    void *GetData(const TCHAR *a_szName) __asm__("fn_7F0CB75C");

    TINT m_iUsers;      // 0x0
    TString8 m_strName; // 0x4
    TString8 m_strPath; // 0x10
    TTRB m_oTRB;        // 0x1C
    TBOOL m_bLoaded;    // 0x15C
    void *m_pMain;      // 0x160
    TINT m_iUnk164;     // 0x164
};

// Those files, by name (0x20C bytes).
class TUnk80135550 : public TUnkSingletonBase<TUnk80135550> {
public:
    typedef TStack<TUnk7F0CB69C *, 128> Files;

    TUnk80135550() __asm__("fn_7F0CB4CC");
    virtual ~TUnk80135550();

    // The file with this name, loaded, or TNULL.
    TUnk7F0CB69C *Find(const TCHAR *a_szName) __asm__("fn_7F0CB598");
    // One user less: without any it is closed.
    void Release(TUnk7F0CB69C *a_pFile) __asm__("fn_7F0CB650");

    static TUnk80135550 *ms_pSingleton __asm__("lbl_80135550");

    Files m_oFiles; // 0x4
};

#endif
