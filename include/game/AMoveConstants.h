#ifndef GAME_AMOVECONSTANTS_H
#define GAME_AMOVECONSTANTS_H

#include "toshi/Defines.h"

// How the characters move. IsOnGround takes these as times: how long the fall to
// the ground may still take.
extern const TFLOAT g_fOnGroundTime; // stands on it (game/AGndMotorComponent.cpp)
extern const TFLOAT g_fNearGround;   // game/APlayerEntity.cpp
extern const TFLOAT g_fLanded;
extern const TFLOAT g_fMinSpeed;     // slower than this is standing still (game/APlayer.cpp)

// game/AAIConstants.cpp
extern const TFLOAT g_fGroundCos;       // ground is less steep than 50 degrees
extern const TFLOAT g_fProbeSkin;       // the move probe stays this far from things
extern const TFLOAT g_fNetworkGridSize; // the cells of the AI's node hash
extern const TFLOAT g_fMaxWalkSq;       // the longest walk between two nodes, squared
extern const TFLOAT g_fNodeRange;       // how far the path finder looks for a node
extern const TFLOAT g_fLocalRangeSq;    // this near, it walks without the network
extern const TFLOAT g_fPlaceNodeRange;  // two nodes aren't placed nearer than this

#endif
