#ifndef GAME_AAIPATHFINDER_H
#define GAME_AAIPATHFINDER_H

#include "game/AEntityComponent.h"
#include "toshi/TVector4.h"

class AAINode;
class AAIPath;
class TObject;

// The AI network nodes closest to a position (OpenToshi's), refreshed by
// AAIPathFinder::GetClosestReachableNode when the position moves.
struct AAINodeCache {
    AAINodeCache() : m_iFilledSize(0) {}

    AAINode *m_apNodes[3];                             // 0x00
    TVector4 m_vPosition; // 0x10: what the nodes were found for
    TINT m_iFilledSize;                                // 0x20
};

// Finds the path of an AI character (OpenToshi's), 0x70 bytes: a direct move
// the probes allow (walk, jump, fly; around the obstruction with
// Triangulate) or a route through the AI network. Code in
// game/AAIPathFinder.cpp.
class AAIPathFinder : public AEntityComponent {
public:
    // The moves of PathFindLocal_Imp
    enum MOVEKIND {
        MOVEKIND_Ground,
        MOVEKIND_Jump,
        MOVEKIND_Fly,
        MOVEKIND_Climb
    };

    AAIPathFinder(ABaseEntity *a_pEntity);
    virtual ~AAIPathFinder();
    virtual void ResetComponent(); // OpenToshi's ResetComponent

    // Always TFALSE here; Nicktoons Unite!'s tests if the obstruction, an AI
    // character, has room to step aside.
    TBOOL Unk7F147758(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TObject *a_pObstruction);
    // 1: a_pPath leads to the goal, 2: already there, else no path (-2:
    // blocked by an object).
    TINT PathFindLocal(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius);
    TINT PathFindLocal_Imp(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius,
                           TINT a_eMoveKind);
    // The route between two nodes of the same segment as waypoints of a_pPath.
    TINT PathFindNetwork(AAINode *a_pStart, AAINode *a_pEnd, AAIPath *a_pPath);
    // 1: a_pPath leads through the AI network to the goal.
    TINT PathFindNetwork(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, AAIPath *a_pPath, TFLOAT a_fRadius);
    // The first node of a_rCache (refreshed for a_rvPosition) that a move
    // reaches (to the node, or from it if a_bFromNode), with its MOVEKIND in
    // a_rMoveKind; TNULL if none.
    AAINode *GetClosestReachableNode(const TVector4 &a_rvPosition, AAINodeCache &a_rCache, TINT &a_rMoveKind,
                                     TBOOL a_bFromNode, TUINT32 a_uiProbeFlags);
    // A point beside the line to a_rvGoal that the ground moves reach both
    // ends from; only for MOVEKIND_Ground.
    TBOOL Triangulate(const TVector4 &a_rvStart, const TVector4 &a_rvGoal, TVector4 &a_rvOutApex, TFLOAT a_fDistance,
                      TINT a_eMoveKind);
    // Does a probe result block the move?
    TBOOL IsBlocked(TINT a_eProbeResult);

    TINT GetStaleFlags() const TSTRIPPED;

private:
    ABaseEntity *GetEntity() const TSTRIPPED;

    TINT m_iStaleFlags;         // 0xC: for AAINetwork::FindPath
    AAINodeCache m_oStartCache; // 0x10
    AAINodeCache m_oEndCache;   // 0x40
};

inline TINT AAIPathFinder::GetStaleFlags() const { return m_iStaleFlags; }

inline ABaseEntity *AAIPathFinder::GetEntity() const
{
    return (ABaseEntity *)m_pOwner;
}

#endif
