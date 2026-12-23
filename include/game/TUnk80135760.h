#ifndef GAME_TUNK80135760_H
#define GAME_TUNK80135760_H

#include "toshi/Defines.h"

class TUnk7F18BD34;

// The object at lbl_80135760: the GUI.
struct TUnk80135760 {
    TUINT32 m_uiUnk00;
    TUnk7F18BD34 *m_pRoot; // 0x4: the element the others are added to
};

extern TUnk80135760 *lbl_80135760 __asm__("lbl_80135760");

// Which of the root's elements are drawn (made from their TUnk7F18BD34::m_iUnk50).
extern TINT lbl_80135764 __asm__("lbl_80135764");
void Unk7F18C6E4(TINT a_iMask) __asm__("fn_7F18C6E4");

#endif
