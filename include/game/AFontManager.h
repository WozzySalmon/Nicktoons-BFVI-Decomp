#ifndef GAME_AFONTMANAGER_H
#define GAME_AFONTMANAGER_H

#include "toshi/Defines.h"

class T2GUIFont;

// The GUI's three fonts. Code in game/AFontManager.cpp.
extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214"); // Rekord_16
extern T2GUIFont *lbl_80135218 __asm__("lbl_80135218"); // DebugFont
extern T2GUIFont *lbl_8013521C __asm__("lbl_8013521C"); // CCThatsAllFolks_18
extern TBOOL lbl_80135220 __asm__("lbl_80135220");

// OpenToshi's class of this name does the same with its three fonts.
class AFontManager {
public:
    // Take the fonts from the font manager, and give them back.
    static void Create();
    static void Destroy();
    static T2GUIFont *GetFont(TINT a_iFont);
};

#endif
