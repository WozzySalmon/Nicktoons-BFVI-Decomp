#ifndef GAME_TUNK7F0785C0_H
#define GAME_TUNK7F0785C0_H

#include "game/TUnk7F18BD34.h"

class APlayerEntity;
class TUnk7F18D968;
class TUnk7F18DC14;

// The location icon (0x7C bytes; TUnk7F21B410 in Nicktoons Unite!): a picture
// of a player with an arrow around it that points at where they are. It sits
// at the edge of the screen when they are off it. Code in
// game/Unk7F0785C0.cpp.
class TUnk7F0785C0 : public TUnk7F18BD34 {
public:
    TUnk7F0785C0();
    virtual ~TUnk7F0785C0();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    // Loads the arrow (once) and the picture a_szName.
    void SetIcon(const TCHAR *a_szName);
    void SetOwner(APlayerEntity *a_pOwner);
    // Turns the arrow and fits the sizes to the scale.
    void UpdateShape(TFLOAT a_fAngle);
    void UpdatePosition();
    // Shows the pictures and places them.
    void Unk7F078E60(TFLOAT a_fDeltaTime);
    void Unk7F078E98(TFLOAT a_fDeltaTime);
    void SetArrowColour(TUINT32 a_uiColour);
    void ShowPictures(TBOOL a_bVisible);

    TUnk7F18D968 *m_pArrow;  // 0x54
    TUnk7F18DC14 *m_pIcon;   // 0x58
    TFLOAT m_fIconWidth;     // 0x5C
    TFLOAT m_fIconHeight;    // 0x60
    APlayerEntity *m_pOwner; // 0x64
    TFLOAT m_fSize;          // 0x68
    TFLOAT m_fScale;         // 0x6C
    TFLOAT m_fUnk70;         // 0x70
    TBOOL m_bUnk74;          // 0x74: it can be seen
    TBOOL m_bUnk78;          // 0x78: hidden for one frame
};

#endif
