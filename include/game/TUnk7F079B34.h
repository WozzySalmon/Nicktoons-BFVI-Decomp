#ifndef GAME_TUNK7F079B34_H
#define GAME_TUNK7F079B34_H

#include "game/T2GUIRectangle.h"
#include "game/T2GUITextBox.h"

class T2GUIFont;

// The time left in a bonus level: a picture, a turning spiral and the seconds
// (0x1DC bytes). Code in game/Unk7F079B34.cpp.
class TUnk7F079B34 : public T2GUIElement {
public:
    TUnk7F079B34();
    virtual ~TUnk7F079B34();

    void Init();
    void Deinit();
    // Shows the time, in another colour once it is below a_fLowTime, or with
    // a_bCountsDown TFALSE above it.
    void Update(TFLOAT a_fTime, TBOOL a_bCountsDown, TFLOAT a_fDeltaTime, TFLOAT a_fLowTime);
    // Shows the time.
    void SetTime(TFLOAT a_fTime);

    T2GUIRectangle m_oPicture; // 0x54
    T2GUIRectangle m_oSpiral;  // 0xCC
    TWCHAR m_wszTime[4];     // 0x144
    T2GUITextBox m_oText;    // 0x14C
    TBOOL m_bFlash;          // 0x1C8: the other colour is on
    TFLOAT m_fFlashTime;     // 0x1CC: until it changes
    TFLOAT m_fAngle;         // 0x1D0
    TBOOL m_bCreated;        // 0x1D4
    T2GUIFont *m_pFont;      // 0x1D8
};

#endif
