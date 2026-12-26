// The fonts of the GUI.
#include <new>
#include "toshi/T2GUIFontManager.h"
#include "game/AFontManager.h"

T2GUIFont *g_pRekordFont = TNULL;
T2GUIFont *g_pDebugFont = TNULL;
T2GUIFont *g_pCartoonFont = TNULL;
TBOOL g_bFontsLoaded = TFALSE; // they are loaded

void AFontManager::Create()
{
    g_pRekordFont = T2GUIFontManager::FindFont("Rekord_16");
    g_pDebugFont = T2GUIFontManager::FindFont("DebugFont");
    g_pCartoonFont = T2GUIFontManager::FindFont("CCThatsAllFolks_18");
    g_bFontsLoaded = TTRUE;
}

void AFontManager::Destroy()
{
    T2GUIFontManager::ReleaseFont(g_pRekordFont);
    g_pRekordFont = TNULL;
    T2GUIFontManager::ReleaseFont(g_pDebugFont);
    g_pDebugFont = TNULL;
    T2GUIFontManager::ReleaseFont(g_pCartoonFont);
    g_pCartoonFont = TNULL;
    g_bFontsLoaded = TFALSE;
}

T2GUIFont *AFontManager::GetFont(TINT a_iFont)
{
    switch (a_iFont) {
    case FONT_Rekord:
        return g_pRekordFont;
    case FONT_Debug:
        return g_pDebugFont;
    case FONT_Cartoon:
        return g_pCartoonFont;
    }
    return TNULL;
}
