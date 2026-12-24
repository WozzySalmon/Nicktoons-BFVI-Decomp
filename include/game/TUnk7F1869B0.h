#ifndef GAME_TUNK7F1869B0_H
#define GAME_TUNK7F1869B0_H

#include "game/TUnk7F18585C.h"

// Makes the texture data (one object, lbl_80135748), with two of its own: white
// and a chequerboard. Code in game/Unk7F185760.cpp.
class TUnk7F1869B0 {
public:
    TUnk7F1869B0();
    ~TUnk7F1869B0();
    TUnk7F18585C *CreateTexture(TUINT a_ui0, TUINT a_ui1, TUINT a_ui2, TUINT a_ui3, TUINT a_ui4,
                              TUINT a_ui5, void *a_pData, void *a_pUnk0, void *a_pUnk1);

    TUINT8 *m_pUnk00;           // 0x0
    TUnk7F18585C *m_pUnk04;     // 0x4
    TUnk7F18585C *m_pUnk08;     // 0x8
};

#endif
