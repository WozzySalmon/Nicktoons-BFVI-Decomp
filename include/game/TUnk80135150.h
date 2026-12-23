#ifndef GAME_TUNK80135150_H
#define GAME_TUNK80135150_H

#include "toshi/TVector4.h"

// The world's own lighting.
struct TUnk80135150 {
    struct TUnk140 {
        TUINT8 m_aUnk00[0x4];
        TFLOAT *m_pColour; // 0x4: red, green, blue
    };

    TUINT8 m_aUnk000[0x140];
    TUnk140 *m_pUnk140;    // 0x140
    TUINT8 m_aUnk144[0xC];
    TVector4 m_vDirection; // 0x150
    TUINT32 m_uiColour;    // 0x160
};

extern TUnk80135150 *lbl_80135150 __asm__("lbl_80135150");

#endif
