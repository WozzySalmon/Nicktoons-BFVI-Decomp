#ifndef GAME_AINGAMEDISABLEAUTOSAVESTATE_H
#define GAME_AINGAMEDISABLEAUTOSAVESTATE_H

#include "toshi/TObject.h"

class AInGameDisableAutosaveState : public TObject {
public:
    AInGameDisableAutosaveState() __asm__("fn_7F065428");

    TUINT8 m_aUnk[0x15CC];
};

#endif
