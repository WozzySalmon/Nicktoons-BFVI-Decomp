#ifndef GAME_ASOUNDLISTVIEWER_H
#define GAME_ASOUNDLISTVIEWER_H

#include "game/AConsoleVar.h"
#include "game/ASoundList.h"

// Shows the list of sounds. The linker left its constructor out. Code in
// game/ASoundDebugState.cpp.
class ASoundListViewer {
public:
    virtual ~ASoundListViewer();

    TUINT8 m_aUnk00[0x10];
    ASoundList m_oList;       // 0x10
    AConsoleVar m_cvShowSounds; // 0x6DEC
};

#endif
