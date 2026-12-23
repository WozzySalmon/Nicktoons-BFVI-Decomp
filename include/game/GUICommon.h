#ifndef GAME_GUICOMMON_H
#define GAME_GUICOMMON_H

#include "toshi/Defines.h"

// Nearly every file of the GUI has the number 0.0 before its other numbers.
// It must come from a function that the linker removed, in a header all of
// them include; only this number is left of it.
static TSTRIPPED TFLOAT GUICommon_Stripped() { return 0.0f; }

#endif
