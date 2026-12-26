#ifndef GAME_GUISTYLES_H
#define GAME_GUISTYLES_H

#include "toshi/Defines.h"

// How the GUI's elements look. The game's are in the TRB of the GUI's manager
// (AGUIManagerData).

// How a text looks.
struct AGUITextStyle {
    TINT m_iFont;         // 0x0: of AFontManager::GetFont
    TFLOAT m_afColour[3]; // 0x4
    TFLOAT m_fWidth;      // 0x10: a part of the screen's, or -1 for what the text needs
    TFLOAT m_fScale;      // 0x14
};

// How the text of a button looks (0x3C bytes).
struct AGUIButtonStyle {
    TINT m_iFont;                    // 0x0: of AFontManager::GetFont
    TFLOAT m_afHighlightedColour[3]; // 0x4
    TFLOAT m_afPressedColour[3];     // 0x10
    TFLOAT m_afColour[3];            // 0x1C
    TFLOAT m_afSelectedColour[3];    // 0x28
    TFLOAT m_fMarginX;               // 0x34: between the text and the frame
    TFLOAT m_fMarginY;               // 0x38
};

// How a framed box looks (0x78 bytes).
struct AGUIFrameStyle {
    const TCHAR *m_aszSections[8];      // 0x0: the four sides and the four corners
    const TCHAR *m_aszSmallSections[4]; // 0x20: the sides of a box that isn't wide
    TINT m_aiAnchors[8];                // 0x30
    TFLOAT m_fOffsetX;                  // 0x50
    TFLOAT m_fOffsetY;                  // 0x54
    TFLOAT m_fBorder;                   // 0x58: the filling's distance from the edges
    TFLOAT m_afColour[3];               // 0x5C
    TFLOAT m_afFillColour[4];           // 0x68
};

// How the values one of which is chosen look (0x60 bytes).
struct AGUIValueListStyle {
    TINT m_iFont;                          // 0x0: of AFontManager::GetFont
    TFLOAT m_afHighlightedColour[3];       // 0x4: a value while the entry is selected,
    TFLOAT m_afColour[3];                  // 0x10: and while it isn't
    TFLOAT m_afChosenColour[3];            // 0x1C: the chosen value while it isn't,
    TFLOAT m_afSelectedChosenColour[3];    // 0x28: and while it is
    TFLOAT m_afSelectedDisabledColour[3];  // 0x34: a value that can't be chosen
    TFLOAT m_afDisabledColour[3];          // 0x40
    TFLOAT m_fMargin1;                     // 0x4C: before the first,
    TFLOAT m_fMargin2;                     // 0x50: after the last,
    TFLOAT m_fGap;                         // 0x54: and between them
    TFLOAT m_fWidth;                       // 0x58: or -1 for what they need
    TFLOAT m_fUnused5C;                    // 0x5C: -1 in all of them
};

// How one value looks (0x38 bytes). Nothing uses it: the values of the only one
// are those of an AGUIValueListStyle.
struct AGUIValueStyle {
    TINT m_iFont;                       // 0x0
    TFLOAT m_afHighlightedColour[3];    // 0x4
    TFLOAT m_afColour[3];               // 0x10
    TFLOAT m_afChosenColour[3];         // 0x1C
    TFLOAT m_afSelectedChosenColour[3]; // 0x28
    TFLOAT m_fWidth;                    // 0x34
};

// How an entry of a menu with a label looks (0x38 bytes).
struct AGUIMenuEntryStyle {
    TINT m_iFont;                    // 0x0
    TFLOAT m_afHighlightedColour[3]; // 0x4
    TFLOAT m_afDisabledColour[3];    // 0x10
    TFLOAT m_afSelectedColour[3];    // 0x1C
    TFLOAT m_fLabelWidth;            // 0x28
    TFLOAT m_fWidth;                 // 0x2C
    TFLOAT m_fMarginX;               // 0x30
    TFLOAT m_fMarginY;               // 0x34
};

// How a bar with a knob looks (0x14 bytes).
struct AGUISliderStyle {
    const TCHAR *m_szLeft;   // 0x0: its pictures
    const TCHAR *m_szMiddle; // 0x4
    const TCHAR *m_szRight;  // 0x8
    const TCHAR *m_szKnob;   // 0xC
    TFLOAT m_fWidth;         // 0x10: or -1 for the pictures'
};

// How the number next to it looks (8 bytes).
struct AGUIMenuSliderStyle {
    TINT m_iFont;    // 0x0
    TFLOAT m_fWidth; // 0x4
};

// How the elements of a menu are placed (0x10 bytes).
struct AGUIMenuStyle {
    TFLOAT m_fTop;    // 0x0: above the first,
    TFLOAT m_fBottom; // 0x4: below the last,
    TFLOAT m_fGap;    // 0x8: and between them
    TFLOAT m_fMargin; // 0xC: next to them, both sides together
};

#endif
