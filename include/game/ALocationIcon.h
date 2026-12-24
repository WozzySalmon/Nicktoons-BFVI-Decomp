#ifndef GAME_ALOCATIONICON_H
#define GAME_ALOCATIONICON_H

#include "game/T2GUIElement.h"

class APlayerEntity;
class T2GUIPolygon;
class T2GUIRectangle;

// The location icon (0x7C bytes; TUnk7F21B410 in Nicktoons Unite!): a picture
// of a player with an arrow around it that points at where they are. It sits
// at the edge of the screen when they are off it. Code in
// game/ALocationIcon.cpp.
class ALocationIcon : public T2GUIElement {
public:
    ALocationIcon();
    virtual ~ALocationIcon();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void Render();

    // Loads the arrow (once) and the picture a_szName.
    void SetIcon(const TCHAR *a_szName);
    void SetOwner(APlayerEntity *a_pOwner);
    // Turns the arrow and fits the sizes to the scale.
    void UpdateShape(TFLOAT a_fAngle);
    void UpdatePosition();
    // Shows the pictures and places them.
    void UpdateShown(TFLOAT a_fDeltaTime);
    void UpdateHidden(TFLOAT a_fDeltaTime);
    void SetArrowColour(TUINT32 a_uiColour);
    void ShowPictures(TBOOL a_bVisible);

    T2GUIPolygon *m_pArrow;  // 0x54
    T2GUIRectangle *m_pIcon;   // 0x58
    TFLOAT m_fIconWidth;     // 0x5C
    TFLOAT m_fIconHeight;    // 0x60
    APlayerEntity *m_pOwner; // 0x64
    TFLOAT m_fSize;          // 0x68
    TFLOAT m_fScale;         // 0x6C
    TFLOAT m_fUnk70;         // 0x70
    TBOOL m_bCanBeSeen;          // 0x74: it can be seen
    TBOOL m_bHiddenFrame;          // 0x78: hidden for one frame
};

#endif
