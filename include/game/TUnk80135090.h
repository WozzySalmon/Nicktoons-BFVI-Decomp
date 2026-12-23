#ifndef GAME_TUNK80135090_H
#define GAME_TUNK80135090_H

#include "toshi/Defines.h"

// Loads a level's files a bit at a time (0x30E1C bytes; the object at
// lbl_80135090). Code in game/Unk7F005200.cpp.
class TUnk80135090 {
public:
    TUnk80135090(TINT a_iUnk) __asm__("fn_7F0079CC");

    // The folder with the files.
    void Unk7F007B9C(const TCHAR *a_szPath) __asm__("fn_7F007B9C");
    // Starts loading.
    TBOOL Unk7F007DF8() __asm__("fn_7F007DF8");
    // Whether it is still loading.
    TBOOL Unk7F007FEC(TFLOAT a_fDeltaTime) __asm__("fn_7F007FEC");

    TUINT8 m_aUnk[0x30E1C];
};

extern TUnk80135090 *lbl_80135090 __asm__("lbl_80135090");

#endif
