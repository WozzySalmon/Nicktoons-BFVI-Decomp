#ifndef TOSHI_TEMPTYNAME_H
#define TOSHI_TEMPTYNAME_H

#include "toshi/Defines.h"

// Many of the original's files have an unused "" right after "bad_alloc" in
// their .rodata: an inline function of a header they include has it (GCC writes
// an inline function's strings even when it never emits the function). In most
// of them two more strings follow (toshi/TTextureNames.h); the particle
// system's files have this one alone. Include this right after <new>.
static inline const TCHAR *TTextureNames_Empty() { return ""; }

#endif
