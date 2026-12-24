#ifndef GAME_AGUIMESSAGEMENU_H
#define GAME_AGUIMESSAGEMENU_H

#include "game/AGUIMenu.h"
#include "game/AGUIText.h"

// A menu with one text, for messages (0x268 bytes): the autosave text and the
// save and load messages. Code in game/AGUIMessageMenu.cpp.
class AGUIMessageMenu : public AGUIMenu {
public:
    AGUIMessageMenu();
    virtual ~AGUIMessageMenu();

    void SetText(const TWCHAR *a_wszText);
    void SetTextStyle(const AGUITextStyle *a_pStyle);

    void SetTextAlign(TINT a_iAlign) TSTRIPPED;

    AGUIText *m_pText; // 0x264
};

inline void AGUIMessageMenu::SetTextAlign(TINT a_iAlign)
{
    m_pText->SetAlign(a_iAlign);
}

// A menu that goes away after a time (0x268 bytes). Its constructor isn't
// left in the game. Code in game/AGUITimedMenu.cpp.
class AGUITimedMenu : public AGUIMenu {
public:
    virtual ~AGUITimedMenu();
    virtual void Tick(TFLOAT a_fDeltaTime);

    TFLOAT m_fTimeLeft; // 0x264
};

#endif
