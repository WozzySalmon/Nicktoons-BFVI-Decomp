#ifndef GAME_ATRBRESOURCE_H
#define GAME_ATRBRESOURCE_H

#pragma interface

// A file with a second copy of its table (game/AModelFXBreakpointComponent.cpp) doesn't write
// the destructor again.
#ifdef ATRBRESOURCE_SECOND_COPY
#define ATRBRESOURCE_INLINE TSTRIPPED
#else
#define ATRBRESOURCE_INLINE
#endif

#include "toshi/TString8.h"
#include "toshi/TTRB.h"

// Counts the users of something.
class ATRBResourceUsers {
public:
    ATRBResourceUsers() TSTRIPPED;
    ~ATRBResourceUsers() TSTRIPPED;

    TINT m_iUsers; // 0x0
};

inline ATRBResourceUsers::ATRBResourceUsers() : m_iUsers(0) {}
inline ATRBResourceUsers::~ATRBResourceUsers() { m_iUsers = -1; }

// A TRB file that stays loaded while something uses it (OpenToshi's; 0x16C
// bytes), kept by ATRBResourceFactory. Code in game/ATRBResource.cpp.
class ATRBResource : public ATRBResourceUsers {
public:
    ATRBResource(const TCHAR *a_szName, const TCHAR *a_szPath) TSTRIPPED;
    virtual ~ATRBResource() ATRBRESOURCE_INLINE;
    // What the file's name ends with.
    virtual const TCHAR *GetExtension() = 0;

    void Reload();
    // The symbol with this name, or else the file's main one.
    void *GetTRBData(const TCHAR *a_szSymbol);

    TString8 m_strName; // 0x4
    TString8 m_strPath; // 0x10
    TTRB m_oTRB;        // 0x1C
    TBOOL m_bLoaded;    // 0x15C
    void *m_pMain;      // 0x160: the "Main" symbol
    TINT m_iUnused164;     // 0x164
};

inline ATRBResource::ATRBResource(const TCHAR *a_szName, const TCHAR *a_szPath) : m_strName(a_szName), m_strPath(a_szPath), m_bLoaded(TFALSE), m_pMain(TNULL), m_iUnused164(0) {}

inline ATRBResource::~ATRBResource()
{
    if (m_bLoaded)
        m_oTRB.Close();
}

#endif
