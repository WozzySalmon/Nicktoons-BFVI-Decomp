#ifndef GAME_AENTITYDATA_H
#define GAME_AENTITYDATA_H

#include "toshi/TTRB.h"

// The level's table of entity types, with the files each one needs
// (8 bytes). Code in game/Unk7F0C4BA0.cpp.
class AEntityData {
public:
    // A type. Its files are named by the first strings; what they are for is
    // unknown.
    struct Entry {
        const TCHAR *m_szName;   // 0x0
        const TCHAR *m_szUnk04;
        const TCHAR *m_szUnk08;
        const TCHAR *m_szUnk0C;
        const TCHAR *m_szUnk10;
        const TCHAR *m_szUnk14;
        TTRB *m_pUnk18;          // m_szUnk04's file
        TTRB *m_pUnk1C;          // m_szUnk08's
        TTRB *m_pUnk20;          // m_szUnk0C's
        TTRB *m_pUnk24;          // m_szUnk10's
        TTRB *m_pUnk28;          // m_szUnk14's
    };

    struct Table {
        TINT m_iCount;
        Entry *m_pEntries;
    };

    AEntityData() __asm__("fn_7F0C4BA0");
    ~AEntityData();

    void Load(const TCHAR *a_szPath) __asm__("fn_7F0C4C50");
    void Unload() __asm__("fn_7F0C4E5C");
    // The type with this name; a path's folders are left out.
    Entry *Find(const TCHAR *a_szName) __asm__("fn_7F0C4F40");
    TTRB *Unk7F0C4FF8(const TCHAR *a_szName);
    TTRB *GetFXBreakpointData(const TCHAR *a_szName);
    TTRB *GetPoseMapData(const TCHAR *a_szName);
    TTRB *Unk7F0C5064(const TCHAR *a_szName);
    TTRB *GetStateData(const TCHAR *a_szName);

    static TTRB *LoadFile(const TCHAR *a_szName) __asm__("fn_7F0C4BE8");

    static AEntityData *ms_pSingleton __asm__("lbl_80135528");

    Table *m_pTable; // 0x0
    TTRB *m_pTRB;    // 0x4
};

#endif
