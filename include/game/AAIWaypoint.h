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
        FLAG_Jump = 0x2,
        FLAG_Fly = 0x4,
        FLAG_Climb = 0x8,
        FLAG_Steer = 0x10 // a temporary one (AAISteer)
    };

    AAIWaypoint();
    virtual ~AAIWaypoint();

    // Makes 64 waypoints and puts them in the free list.
    static void FillFreeList();
    static AAIWaypoint *GetFreeWaypoint() TSTRIPPED;
    // Gives a waypoint back to the free list.
    static void FreeWaypoint(AAIWaypoint *a_pWaypoint) TSTRIPPED;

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

// The same without the branches (AAINavigator::SetGoalWaypoint has both
// kinds: they give other registers).
inline TBOOL AAIWaypointIsFlagged(const AAIWaypoint *a_pWaypoint, TUINT8 a_uiFlag)
{
    return (a_pWaypoint->m_uiFlags & a_uiFlag) != 0;
}

inline void AAIWaypointSetFlag(AAIWaypoint *a_pWaypoint, TUINT8 a_uiFlag)
{
    a_pWaypoint->m_uiFlags |= a_uiFlag;
}

// Sets up a new waypoint.
inline void AAIWaypointInit(AAIWaypoint *a_pWaypoint, const TVector4 &a_rvPosition, TFLOAT a_fRadius)
{
    a_pWaypoint->m_vPosition = a_rvPosition;
    a_pWaypoint->m_fRadius = a_fRadius;
    a_pWaypoint->m_pNode = TNULL;
    a_pWaypoint->m_uiFlags = 0;
}

inline AAIWaypoint *AAIWaypoint::GetFreeWaypoint()
{
    if (sm_FreeList.IsEmpty())
        FillFreeList();
    AAIWaypoint *pWaypoint = sm_FreeList.PopBack();
    pWaypoint->m_uiFlags = 0;
    return pWaypoint;
}

inline void AAIWaypoint::FreeWaypoint(AAIWaypoint *a_pWaypoint)
{
    sm_FreeList.PushBack(a_pWaypoint);
}

#endif
