#ifndef GAME_TUNK7F0664BC_H
#define GAME_TUNK7F0664BC_H

#include "toshi/Defines.h"

class T2GUIFont;

// The GUI's three fonts. Code in game/Unk7F0664BC.cpp.
extern T2GUIFont *lbl_80135214 __asm__("lbl_80135214"); // Rekord_16
extern T2GUIFont *lbl_80135218 __asm__("lbl_80135218"); // DebugFont
extern T2GUIFont *lbl_8013521C __asm__("lbl_8013521C"); // CCThatsAllFolks_18
extern TBOOL lbl_80135220 __asm__("lbl_80135220");

// Take the fonts from the font manager, and give them back.
void Unk7F0664BC();
void Unk7F066510();
T2GUIFont *Unk7F066560(TINT a_iFont);

#endif
