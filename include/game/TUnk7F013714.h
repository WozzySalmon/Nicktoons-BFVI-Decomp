#ifndef GAME_TUNK7F013714_H
#define GAME_TUNK7F013714_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/THashTable.h"

class TTRB;
class ATRBLoaderJob;

// The sounds of the debris, from data/sound/DebrisSoundData.trb: a list of
// names with one sound for each bonus level.
class TUnk7F013714 : public TUnkSingletonBase<TUnk7F013714> {
public:
    struct Entry {
        const TCHAR *m_szName;    // 0x0
        TINT m_iNumSounds;        // 0x4
        const TCHAR **m_pszSounds; // 0x8
    };

    struct Data {
        TINT m_iCount;     // 0x0
        Entry *m_pEntries; // 0x4
    };

    TUnk7F013714() __asm__("fn_7F013714");
    virtual ~TUnk7F013714();

    // Starts loading the file.
    void Load() __asm__("fn_7F0137D4");
    // Whether it has loaded; it then takes the data over.
    TBOOL IsLoaded() __asm__("fn_7F013870");
    void Unload() __asm__("fn_7F013900");
    // The name of the sound for the debris a_szName, or "".
    const TCHAR *GetSound(const TCHAR *a_szName) __asm__("fn_7F013948");
    void CreateTable() __asm__("fn_7F0139CC");
    static TBOOL CompareNames(void *a_pName1, void *a_pName2, TINT a_iSize) __asm__("fn_7F013A68");

    static TUnk7F013714 *ms_pSingleton __asm__("lbl_801350C8");

    ATRBLoaderJob *m_pLoadJob; // 0x4
    TTRB *m_pTRB;             // 0x8
    Data *m_pData;            // 0xC
    THashTable m_oNames;      // 0x10
};

#endif
