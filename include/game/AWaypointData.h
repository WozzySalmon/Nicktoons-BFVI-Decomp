#ifndef GAME_AWAYPOINTDATA_H
#define GAME_AWAYPOINTDATA_H

#pragma interface

#include "toshi/TVector4.h"

// A path in the level's data: points with the numbers of the next ones.
class TTRB;
class ATRBLoaderJob;

struct AWaypointDataNode {
    TVector4 m_avAxes[3]; // 0x0: the rest of its matrix, not read: a point has no rotation
    TVector4 m_vPosition; // 0x30: its position
};

struct AWaypointDataPoint {
    TBOOL IsMarked() const TSTRIPPED;
    // OpenToshi's.
    void ToggleFlag() TSTRIPPED;

    TUINT32 m_uiFlags;
    TFLOAT m_fWaitTime; // 0x4: how long a platform waits there; negative: until it gets a packet
    AWaypointDataNode *m_pNode;
    TINT m_iNumNext;
    // The points after it.
    struct Next {
        TINT16 m_iPoint; // its number
        TINT16 m_iFlags;
    };
    Next *m_pNext;
};

struct AWaypointDataPath {
    // The first marked point, or the first one.
    TINT FindStart() const TSTRIPPED;
    AWaypointDataPoint &GetPoint(TINT a_iIndex) const TSTRIPPED;
    // The same, but never inlined: its one copy is in game/APropPlatform.cpp.
    AWaypointDataPoint *GetPointPointer(TINT a_iIndex);

    TINT m_iCount;
    AWaypointDataPoint *m_pPoints;
};

struct AWaypointDataFile {
    TINT m_iNumPaths; // 0x0: not read
    AWaypointDataPath *m_pPaths;
};

// Loads the paths of a level and keeps them (0x10 bytes). Code in
// game/AWaypointData.cpp.
struct AWaypointData {
    AWaypointData(const TCHAR *a_szFileName);
    ~AWaypointData();

    // Whether the file is loaded now.
    TBOOL Update();

    AWaypointDataPath &GetPath(TINT a_iIndex) const TSTRIPPED;
    void ToggleFlag(TINT a_iPoint, TINT a_iPath) TSTRIPPED;

    TUINT8 m_aUnk00[0x4];
    ATRBLoaderJob *m_pJob;       // 0x4: while it is loading
    AWaypointDataFile *m_pFile;
    TTRB *m_pTRB;               // 0xC
};

inline TBOOL AWaypointDataPoint::IsMarked() const
{
    TBOOL bMarked = TFALSE;
    if (m_uiFlags & 1)
        bMarked = TTRUE;
    return bMarked;
}

inline void AWaypointDataPoint::ToggleFlag()
{
    if (!IsMarked())
        m_uiFlags |= 1;
    else
        m_uiFlags &= ~1;
}

inline TINT AWaypointDataPath::FindStart() const
{
    for (TINT i = 0; i < m_iCount; i++) {
        if (m_pPoints[i].m_uiFlags & 2)
            return i;
    }
    return 0;
}

inline AWaypointDataPoint &AWaypointDataPath::GetPoint(TINT a_iIndex) const { return m_pPoints[a_iIndex]; }
inline AWaypointDataPath &AWaypointData::GetPath(TINT a_iIndex) const { return m_pFile->m_pPaths[a_iIndex]; }
inline void AWaypointData::ToggleFlag(TINT a_iPoint, TINT a_iPath) { GetPath(a_iPath).GetPoint(a_iPoint).ToggleFlag(); }

extern AWaypointData *g_pWaypointData;

#endif
