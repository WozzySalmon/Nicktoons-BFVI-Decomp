#ifndef GAME_GUICOMMON_H
#define GAME_GUICOMMON_H

#include "toshi/Defines.h"

// Nearly every file of the GUI has an empty string before its other constants.
// It must come from a function that the linker removed, in a header all of
// them include; only the string is left of it (ATrophyMedals uses the same
// copy for its last medal, which has no items).
static TSTRIPPED const TCHAR *GUICommon_Stripped() { return ""; }

#endif
