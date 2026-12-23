#ifndef GAME_TUNK7F07347C_H
#define GAME_TUNK7F07347C_H

#include "game/TUnk7F18BD34.h"

class TUnk7F18D968;
struct T2GUITextureSection;

// How a framed box looks (0x78 bytes).
struct TUnk7F07347CStyle {
    const TCHAR *m_aszSections[8];      // 0x0: the four sides and the four corners
    const TCHAR *m_aszSmallSections[4]; // 0x20: the sides of a box that isn't wide
    TINT m_aiAnchors[8];                // 0x30
    TFLOAT m_fOffsetX;                  // 0x50
    TFLOAT m_fOffsetY;                  // 0x54
    TFLOAT m_fBorder;                   // 0x58: the filling's distance from the edges
    TFLOAT m_afColour[3];               // 0x5C
    TFLOAT m_afFillColour[4];           // 0x68
};

// A box with a frame (0xD8 bytes; TUnk7F21A4EC in Nicktoons Unite!). Code in
// game/Unk7F07347C.cpp.
class TUnk7F07347C : public TUnk7F18BD34 {
public:
    // The pictures of the frame.
    enum {
        PICTURE_Top,
        PICTURE_Bottom,
        PICTURE_Left,
        PICTURE_Right,
        PICTURE_TopLeft,
        PICTURE_TopRight,
        PICTURE_BottomLeft,
        PICTURE_BottomRight,
        NUM_PICTURES
    };

    TUnk7F07347C(TBOOL a_bSlanted, TBOOL a_bFillParent, const TUnk7F07347CStyle *a_pStyle);
    virtual ~TUnk7F07347C();
    virtual void Render();
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual void SetAlpha(TFLOAT a_fAlpha);
    virtual void SetStyle(const TUnk7F07347CStyle *a_pStyle);
    // For the entries of menus (TUnk7F0683D0).
    virtual void Select() {}
    virtual void Deselect() {}
    virtual void SetEnabled(TBOOL a_bEnabled) { m_bEnabled = a_bEnabled; }
    virtual TBOOL IsPressed() { return TFALSE; }
    virtual void Release() {}
    virtual void SetLocked(TBOOL a_bLocked) {}

    void ShowFrame(TBOOL a_bShow);
    // Lay out a horizontal side, a vertical one and a corner.
    void UpdateHorizontal(TINT a_iPicture, TINT a_iLeft, TINT a_iRight, TBOOL a_bTop, TBOOL a_bSlanted, TFLOAT a_fWidth);
    void UpdateVertical(TINT a_iPicture, TINT a_iTop, TINT a_iBottom, TBOOL a_bLeft, TBOOL a_bSlanted, TFLOAT a_fHeight);
    void UpdateCorner(TINT a_iPicture, TBOOL a_bLeft, TBOOL a_bTop, TBOOL a_bMirrorX, TBOOL a_bMirrorY, TBOOL a_bSlanted);
    void GetCornerSize(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);

    TUINT8 m_aUnk54[4];
    TUnk7F18D968 *m_apPictures[NUM_PICTURES];        // 0x58
    T2GUITextureSection *m_apSections[NUM_PICTURES]; // 0x78
    T2GUITextureSection *m_apSmallSections[4];       // 0x98
    TUnk7F18D968 *m_pFill;                           // 0xA8
    TBOOL m_bSlanted;                                // 0xAC
    TUnk7F18BD34 *m_pContent;                        // 0xB0: what is inside the frame
    TBOOL m_bFillParent;                             // 0xB4
    const TUnk7F07347CStyle *m_pStyle;               // 0xB8
    TFLOAT m_fSlant;                                 // 0xBC
    TBOOL m_bFrameShown;                             // 0xC0
    TINT m_iUnkC4;                                   // 0xC4
    TBOOL m_bEnabled;                                // 0xC8
    TBOOL m_bUseSmallSections;                       // 0xCC
    TBOOL m_bSmallSections;                          // 0xD0: they are shown now
    TBOOL m_bClipContent;                            // 0xD4
};

#endif
