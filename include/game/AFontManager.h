#ifndef GAME_AFONTMANAGER_H
#define GAME_AFONTMANAGER_H

#include "toshi/Defines.h"

class T2GUIFont;

// The GUI's three fonts. Code in game/AFontManager.cpp.
extern T2GUIFont *g_pRekordFont; // Rekord_16
extern T2GUIFont *g_pDebugFont; // DebugFont
extern T2GUIFont *g_pCartoonFont; // CCThatsAllFolks_18
extern TBOOL g_bFontsLoaded;

// OpenToshi's class of this name does the same with its three fonts.
class AFontManager {
public:
    // GetFont
    enum {
        FONT_Rekord,
        FONT_Debug,
        FONT_Cartoon
    };

    // Take the fonts from the font manager, and give them back.
    static void Create();
    static void Destroy();
    static T2GUIFont *GetFont(TINT a_iFont);
};

#endif
