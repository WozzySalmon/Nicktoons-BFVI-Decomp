#ifndef GAME_AAIWAYPOINT_H
#define GAME_AAIWAYPOINT_H

#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

class AAINode;

// A waypoint of an AI path (OpenToshi's), 0x30 bytes. Code in
// game/Unk7F1537D0.cpp.
class AAIWaypoint : public T2DList<AAIWaypoint>::Node {
public:
    // m_uiFlags
    enum {
        FLAG_Unk1 = 0x1, // the path's optimisation doesn't cut it
        FLAG_Jump = 0x2
    };

    AAIWaypoint();
    virtual ~AAIWaypoint();

    // Makes 64 waypoints and puts them in the free list.
    static void FillFreeList();
    static AAIWaypoint *GetFreeWaypoint() TSTRIPPED;

    // The free waypoints (OpenToshi's).
    static T2DList<AAIWaypoint> sm_FreeList;

    TFLOAT m_fRadius;     // 0x8
    AAINode *m_pNode;     // 0xC
    TVector4 m_vPosition __attribute__((aligned(16))); // 0x10
    TUINT8 m_uiFlags;     // 0x20
    // 0x24: vtable
};

// Free functions: an inline member would be written out in
// game/Unk7F1537D0.cpp, which holds the class's vtable. The test is written
// with `== 0` and two returns, as in Nicktoons Unite!.
inline TBOOL AAIWaypointIsFlagSet(const AAIWaypoint *a_pWaypoint, TUINT8 a_uiFlag)
{
    if ((a_pWaypoint->m_uiFlags & a_uiFlag) == 0)
        return TFALSE;
    return TTRUE;
}

inline AAIWaypoint *AAIWaypoint::GetFreeWaypoint()
{
    if (sm_FreeList.IsEmpty())
        FillFreeList();
    AAIWaypoint *pWaypoint = sm_FreeList.PopBack();
    pWaypoint->m_uiFlags = 0;
    return pWaypoint;
}

#endif
