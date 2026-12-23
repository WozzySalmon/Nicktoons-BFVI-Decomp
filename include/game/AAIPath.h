#ifndef GAME_AAIPATH_H
#define GAME_AAIPATH_H

#include "game/AAIWaypoint.h"
#include "game/AEntityComponent.h"

// An AI character's path (OpenToshi's), 0x14 bytes. Code in
// game/Unk7F152F7C.cpp.
class AAIPath : public AEntityComponent {
public:
    struct OptimiseParams {
        TFLOAT m_fShortcutDistance;  // 0x0
        TFLOAT m_fLookAheadDistance; // 0x4
        TFLOAT m_fStep;              // 0x8
        TINT m_iMaxSteps;            // 0xC
    };

    AAIPath(ABaseEntity *a_pOwner);
    virtual ~AAIPath();

    void ClearPath();
    TFLOAT DistanceTo(const TVector4 &a_rcPosition, AAIWaypoint *a_pWaypoint) const;
    void RemoveWaypoints(AAIWaypoint *a_pStart, AAIWaypoint *a_pEnd);
    // Replaces the waypoints a_pStart to a_pTarget by one at a_rcPosition.
    AAIWaypoint *ShortcutPath(AAIWaypoint *a_pStart, AAIWaypoint *a_pTarget, const TVector4 &a_rcPosition);
    TBOOL LookAheadOptimise(const OptimiseParams &a_rcParams, AAIWaypoint *a_pWaypoint, AAIWaypoint *&a_rpNewWaypoint);
    TBOOL LookAheadOptimiseRecursive(AAIWaypoint *a_pWaypoint, const TVector4 &a_rcPosition, const OptimiseParams &a_rcParams, TBOOL a_bCanShortcut, TFLOAT &a_rfDistanceLeft, TINT &a_riSteps, AAIWaypoint *a_pStartWaypoint, AAIWaypoint *&a_rpNewWaypoint);
    TBOOL CanShortcut(const TVector4 &a_rcPosition) const;
    TBOOL CanOptimise(AAIWaypoint *a_pWaypoint) const;
    AAIWaypoint *OptimisePath(AAIWaypoint *a_pStartWaypoint);
    // The linker left it out; only its constants are there.
    static TFLOAT UnkStripped(TINT a_iUnk) TSTRIPPED;

    static OptimiseParams ms_oOptimiseParams;

    T2DList<AAIWaypoint> m_oPath; // 0xC
};

#endif
