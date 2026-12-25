#ifndef GAME_ACLEAREDOBJECT_H
#define GAME_ACLEAREDOBJECT_H

#include "toshi/Defines.h"

// A global object of 0xCC bytes (g_oClearedObject), cleared by its constructor.
// Not identified yet, as in Nicktoons Unite (TUnk8012EF50).
class AClearedObject {
public:
    AClearedObject();
    ~AClearedObject();

    TINT m_iUnused00;         // 0x0
    TUINT8 m_aUnk04[0xC8]; // 0x4
};

extern AClearedObject g_oClearedObject;

#endif
