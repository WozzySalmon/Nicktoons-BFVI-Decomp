#ifndef TOSHI_TTEXTURENAMES_H
#define TOSHI_TTEXTURENAMES_H

#include "toshi/Defines.h"

// 176 of the game's 731 source files start their .rodata with "bad_alloc",
// "", "TTextureFactoryHAL" and "TTextureResourceHAL", and no code uses them:
// a header those files include has inline functions with these strings (GCC
// writes an inline function's strings even when it never emits the function).
// What they did is unknown; these stand-ins are never emitted either.
// Include this right after <new> in a unit whose original has the strings.
static inline const TCHAR *TTextureNames_Empty() { return ""; }
static inline const TCHAR *TTextureFactory_HALName() { return "TTextureFactoryHAL"; }
static inline const TCHAR *TTextureResource_HALName() { return "TTextureResourceHAL"; }

#endif
