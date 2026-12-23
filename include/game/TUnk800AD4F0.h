#ifndef GAME_TUNK800AD4F0_H
#define GAME_TUNK800AD4F0_H

#include "toshi/Defines.h"

// The state of the C functions that show the picture (0x58 bytes, main.dol).
struct TUnk800AD4F0 {
    // Nintendo's GXRenderModeObj.
    struct Mode {
        TUINT32 m_uiTVMode;     // 0x0
        TUINT16 m_uiWidth;      // 0x4
        TUINT16 m_uiHeight;     // 0x6
        TUINT16 m_uiXfbHeight;  // 0x8
        TUINT8 m_aUnk0A[0x32];
    };

    TUINT8 m_aUnk00[0x8];
    void *m_pFrameBuffer; // 0x8
    TUINT8 m_aUnk0C[0x8];
    Mode m_oMode;         // 0x14
    TINT m_iUnk50;        // 0x50: how far into the frame buffer the picture starts
    TUINT8 m_bUnk54;      // 0x54
};

extern TUnk800AD4F0 lbl_800AD4F0;

#endif
