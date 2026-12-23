#ifndef GAME_TUNK80135080_H
#define GAME_TUNK80135080_H

#include "toshi/Defines.h"

struct TUnk7F005200;

class TUnk80135080 {
public:
    TUnk7F005200 *Unk7F005464(TINT a_iUnk) __asm__("fn_7F005464");
    void Unk7F005838(TUnk7F005200 *a_pUnk) __asm__("fn_7F005838");
    TBOOL Unk7F005708() __asm__("fn_7F005708");
    void Unk7F005490(TUnk7F005200 *a_pUnk) __asm__("fn_7F005490");
};

#endif
