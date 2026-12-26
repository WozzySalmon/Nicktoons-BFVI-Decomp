// Unit 0x7F0A103C-0x7F0A10D4: only a random number generator is left. The file
// name is from its place: the files are in the order of their names, and this
// one and the next are between TParticleInitInt32 and TParticleInitV4.

#include <new>
#include "toshi/TRandom.h"

TRandom g_oInitV2Random;

// Removed by the linker: only the constants of two TRandom::GetFloat calls
// are left.
static TSTRIPPED TFLOAT UnkStripped1() { return g_oInitV2Random.GetFloat(); }
static TSTRIPPED TFLOAT UnkStripped2() { return g_oInitV2Random.GetFloat(); }
