// Constants of the characters' movement and the AI's network that other files
// use. The file has no code: only "bad_alloc", between game/AAIPath and
// game/AAIWaypoint, and these. None of the files around it has their values in its
// code, as the file that defines a constant would. The names are ours.
#include <new>
#include "toshi/Defines.h"

extern const TFLOAT g_fNetworkGridSize = 4.0f;
extern const TFLOAT g_fMaxWalkSq = 16.0f;
extern const TFLOAT g_fNodeRange = 4.0f;
extern const TFLOAT g_fLocalRangeSq = 16.0f;
extern const TFLOAT g_fPlaceNodeRange = 1.25f;
extern const TFLOAT g_fGroundCos = 0.64278764f; // of 50 degrees
extern const TFLOAT g_fProbeSkin = 0.05f;
