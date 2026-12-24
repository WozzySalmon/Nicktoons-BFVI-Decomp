#ifndef GAME_AFOLLOWPOSITIONS_H
#define GAME_AFOLLOWPOSITIONS_H

#include "toshi/T2Vector.h"
#include "toshi/TVector4.h"

class ABaseEntity;
class APlayer;

// The places behind a player for those that follow it (0x80 bytes): each
// follower has one, on a part of a circle. Code in game/AFollowPositions.cpp.
class AFollowPositions {
public:
    enum {
        MAX_FOLLOWERS = 3
    };

    // The base class isn't known by name; that there is one shows in how
    // Follower's constructor is called.
    struct FollowerBase {
        FollowerBase();

        ABaseEntity *m_pEntity; // 0x00
        TVector4 m_vPosition;   // 0x10: where it goes, VEC_ZERO for nowhere
    };
    struct Follower : public FollowerBase {};

    typedef T2Vector<Follower, MAX_FOLLOWERS> Followers;

    AFollowPositions(APlayer *a_pPlayer);
    ~AFollowPositions();

    void Add(ABaseEntity *a_pEntity);
    const TVector4 &GetPosition(ABaseEntity *a_pEntity);
    void Remove(ABaseEntity *a_pEntity);
    void Clear();
    TBOOL Contains(ABaseEntity *a_pEntity);
    // Works out the places.
    void Update();
    // The place in a direction from a_pLeader: in the direction comes in, the
    // place out.
    void FindPlace(ABaseEntity *a_pLeader, ABaseEntity *a_pFollower, TVector4 &a_rvPlace);
    void Unk7F10D020(); // empty

private:
    Followers m_oFollowers;         // 0x00
    APlayer *m_pPlayer; // 0x70
};

template <> TINT AFollowPositions::Followers::Size() const;

#endif
