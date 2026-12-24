#ifndef GAME_ADEBRISSOUNDDATA_H
#define GAME_ADEBRISSOUNDDATA_H

#include "toshi/Defines.h"
#include "game/TUnkSingletonBase.h"
#include "toshi/THashTable.h"

class TTRB;
class ATRBLoaderJob;

// The sounds of the debris, from data/sound/DebrisSoundData.trb: a list of
// names with one sound for each bonus level.
class ADebrisSoundData : public TUnkSingletonBase<ADebrisSoundData> {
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

    ADebrisSoundData() ;
    virtual ~ADebrisSoundData();

    // Starts loading the file.
    void Load();
    // Whether it has loaded; it then takes the data over.
    TBOOL IsLoaded();
    void Unload();
    // The name of the sound for the debris a_szName, or "".
    const TCHAR *GetSound(const TCHAR *a_szName);
    void CreateTable();
    static TBOOL CompareNames(void *a_pName1, void *a_pName2, TINT a_iSize);

    static ADebrisSoundData *ms_pSingleton __asm__("lbl_801350C8");

    ATRBLoaderJob *m_pLoadJob; // 0x4
    TTRB *m_pTRB;             // 0x8
    Data *m_pData;            // 0xC
    THashTable m_oNames;      // 0x10
};

#endif
