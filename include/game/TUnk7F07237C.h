#ifndef GAME_TUNK7F07237C_H
#define GAME_TUNK7F07237C_H

#include "game/TUnk7F06B4D4.h"
#include "game/TUnk7F071B74.h"

// A menu with one text, for messages (0x268 bytes): the autosave text and the
// save and load messages. Code in game/Unk7F07237C.cpp.
class TUnk7F07237C : public TUnk7F06B4D4 {
public:
    TUnk7F07237C();
    virtual ~TUnk7F07237C();

    void SetText(const TWCHAR *a_wszText);
    void SetTextStyle(const TUnk7F071B74Style *a_pStyle);

    void SetTextAlign(TINT a_iAlign) TSTRIPPED;

    TUnk7F071B74 *m_pText; // 0x264
};

inline void TUnk7F07237C::SetTextAlign(TINT a_iAlign)
{
    m_pText->SetAlign(a_iAlign);
}

// A menu that goes away after a time (0x268 bytes). Its constructor isn't
// left in the game. Code in game/Unk7F072588.cpp.
class TUnk7F072588 : public TUnk7F06B4D4 {
public:
    virtual ~TUnk7F072588();
    virtual void Tick(TFLOAT a_fDeltaTime);

    TFLOAT m_fTimeLeft; // 0x264
};

#endif
