#ifndef GAME_ASOUNDBANK_H
#define GAME_ASOUNDBANK_H

#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/T2Map.h"

// A sound of a bank while the bank is loaded (0xC bytes).
struct ASoundBankEntry {
    ASoundBankEntry() : m_uiFlags(0), m_iHandle(0), m_iIndex(-1) {}

    TUINT32 m_uiFlags; // 0x0 (1: from memory, 2: streamed, 0xC: loaded)
    TINT m_iHandle;    // 0x4: the FMOD sample or stream
    TINT m_iIndex;     // 0x8
};

// Orders numbers, and C strings by their characters.
struct ASoundBankIndexComparator {
    static TINT Compare(TINT a_iA, TINT a_iB) { return a_iA - a_iB; }
};
struct ASoundBankNameComparator {
    static TINT Compare(const TCHAR *a_szA, const TCHAR *a_szB) { return TStringManager::String8Compare(a_szA, a_szB, -1); }
};
struct ASoundBankSoundComparator {
    static TINT Compare(const TCHAR *a_szA, const TCHAR *a_szB) { return TStringManager::String8Compare(a_szA, a_szB, -1); }
};

// A sound bank (0x58 bytes), as in Nicktoons Unite!, but the sounds are
// described in the game's sound data (game/ASoundManager.h) and a bank is known
// by its number there. Its subclasses load it from an .fsb file.
// Code in game/ASoundBank.cpp.
class ASoundBank {
public:
    typedef T2Map<TINT, ASoundBank *, ASoundBankIndexComparator> BankMap;
    typedef T2Map<const TCHAR *, TINT, ASoundBankNameComparator> BankNameMap;
    typedef T2Map<const TCHAR *, TINT, ASoundBankSoundComparator> NameMap;

    ASoundBank(TINT a_iBank, const TCHAR *a_szPath, TINT a_iStream);
    virtual TINT LoadSounds(const TCHAR *a_szPath);
    virtual TINT UnloadSounds();
    virtual TINT GetHandle(TINT a_iIndex, TINT a_iUnused);
    virtual void Release(TINT a_iIndex) {}
    // Called while the bank loads.
    virtual void UpdateLoad();
    virtual ~ASoundBank();

    // Creates the bank a_iBank of the sound data (without loading it).
    static ASoundBank *LoadBank(TINT a_iBank, TBOOL a_bUnused);
    static void Destroy(ASoundBank *a_pBank);
    static void DestroyAll();
    static ASoundBank *Find(const TCHAR *a_szName);
    static ASoundBank *Find(TINT a_iBank);
    static ASoundBank *Create(TINT a_iBank, const TCHAR *a_szLibrary, const TCHAR *a_szType, const TCHAR *a_szPath);

    TINT GetRawHandle(TINT a_iIndex);
    // The handle, from the virtual GetHandle when there is none.
    TINT LoadHandle(TINT a_iIndex, TINT a_iUnused);
    TINT GetIndex(TINT a_iIndex);
    void SetMemory(TINT a_iIndex);
    void SetStream(TINT a_iIndex);
    ASoundBankEntry &GetEntry(TINT a_iIndex);
    void ReadEntries(TINT a_iBank, TBOOL a_bUnused);
    TString8 GetPath() const;
    const TCHAR *GetName(TINT a_iIndex);

    static TString8 ms_strExtension;
    static BankMap ms_oBanks;
    static BankNameMap ms_oBankNames;

    TINT m_iLoading;               // 0x0: 1 while it loads
    TINT m_iBank;                // 0x4
    TString8 m_strName;          // 0x8
    TString8 m_strPath;          // 0x14
    TString8 m_strExtension;     // 0x20
    TINT m_iStream;              // 0x2C
    ASoundBankEntry *m_pEntries; // 0x30
    TINT m_iFSB;                 // 0x34: the FMOD sound bank file
    NameMap m_oNames;            // 0x38
    TBOOL m_bLoaded;             // 0x50
};

#endif
