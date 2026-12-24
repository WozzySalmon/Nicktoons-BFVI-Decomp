#ifndef GAME_AENTITYDATA_H
#define GAME_AENTITYDATA_H

#include "toshi/TTRB.h"

// The level's table of entity types, with the files each one needs
// (8 bytes). Code in game/AEntityData.cpp.
class AEntityData {
public:
    // A type. Its files are named by the first strings; what they are for is
    // unknown.
    struct Entry {
        const TCHAR *m_szName;   // 0x0
        const TCHAR *m_szEntityFile;
        const TCHAR *m_szPoseMapFile;
        const TCHAR *m_szPoseFile;
        const TCHAR *m_szStateFile;
        const TCHAR *m_szFXBreakpointFile;
        TTRB *m_pEntityTRB;          // m_szEntityFile's file
        TTRB *m_pPoseMapTRB;          // m_szPoseMapFile's
        TTRB *m_pPoseTRB;          // m_szPoseFile's
        TTRB *m_pStateTRB;          // m_szStateFile's
        TTRB *m_pFXBreakpointTRB;          // m_szFXBreakpointFile's
    };

    struct Table {
        TINT m_iCount;
        Entry *m_pEntries;
    };

    AEntityData();
    ~AEntityData();

    void Load(const TCHAR *a_szPath);
    void Unload();
    // The type with this name; a path's folders are left out.
    Entry *Find(const TCHAR *a_szName);
    TTRB *GetEntityData(const TCHAR *a_szName);
    TTRB *GetFXBreakpointData(const TCHAR *a_szName);
    TTRB *GetPoseMapData(const TCHAR *a_szName);
    TTRB *GetPoseData(const TCHAR *a_szName);
    TTRB *GetStateData(const TCHAR *a_szName);

    static TTRB *LoadFile(const TCHAR *a_szName);

    static AEntityData *ms_pSingleton __asm__("lbl_80135528");

    Table *m_pTable; // 0x0
    TTRB *m_pTRB;    // 0x4
};

#endif
