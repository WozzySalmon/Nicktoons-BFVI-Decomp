// The fonts of the GUI.
#include <new>
#include "game/T2GUIFontManager.h"
#include "game/AFontManager.h"

T2GUIFont *lbl_80135214 = TNULL;
T2GUIFont *lbl_80135218 = TNULL;
T2GUIFont *lbl_8013521C = TNULL;
TBOOL lbl_80135220 = TFALSE; // they are loaded

void AFontManager::Create()
{
    lbl_80135214 = T2GUIFontManager::FindFont("Rekord_16");
    lbl_80135218 = T2GUIFontManager::FindFont("DebugFont");
    lbl_8013521C = T2GUIFontManager::FindFont("CCThatsAllFolks_18");
    lbl_80135220 = TTRUE;
}

void AFontManager::Destroy()
{
    T2GUIFontManager::ReleaseFont(lbl_80135214);
    lbl_80135214 = TNULL;
    T2GUIFontManager::ReleaseFont(lbl_80135218);
    lbl_80135218 = TNULL;
    T2GUIFontManager::ReleaseFont(lbl_8013521C);
    lbl_8013521C = TNULL;
    lbl_80135220 = TFALSE;
}

T2GUIFont *AFontManager::GetFont(TINT a_iFont)
{
    switch (a_iFont) {
    case 0:
        return lbl_80135214;
    case 1:
        return lbl_80135218;
    case 2:
        return lbl_8013521C;
    }
    return TNULL;
}
