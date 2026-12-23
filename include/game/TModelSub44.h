#ifndef GAME_TMODELSUB44_H
#define GAME_TMODELSUB44_H

#include "toshi/Defines.h"

class TUnk7F081788;

// What a model instance's m_pUnk44 points at.
class TModelSub44 {
public:
    TUINT8 m_aUnk00[0x2C];
    TUnk7F081788 *m_pUnk2C; // 0x2C: the model's collision meshes
    TUINT8 m_aUnk30[4];
    TUINT8 m_uiUnk34;       // 0x34
};

#endif
