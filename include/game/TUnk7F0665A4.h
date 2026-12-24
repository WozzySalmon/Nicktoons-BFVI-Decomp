#ifndef GAME_TUNK7F0665A4_H
#define GAME_TUNK7F0665A4_H

#include "toshi/Defines.h"

#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIRectangle.h"

class T2GUIFont;
class T2GUIElement;
class T2GUIPolygon;

// Small functions for the GUI's elements. Code in game/Unk7F0665A4.cpp.

// Colours are 0xRRGGBBAA, their parts here from 0 to 1.
void GetElementColour(T2GUIElement *a_pElement, TFLOAT &a_rfR, TFLOAT &a_rfG, TFLOAT &a_rfB, TFLOAT &a_rfA);
void UnpackColour(TUINT32 a_uiColour, TFLOAT &a_rfR, TFLOAT &a_rfG, TFLOAT &a_rfB, TFLOAT &a_rfA);
void SetElementRGB(T2GUIElement *a_pElement, TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB);
// The largest difference of the colours' parts.
TFLOAT GetColourDistance(TUINT32 a_uiColour1, TUINT32 a_uiColour2);
// Moves a_uiColour towards a_uiTarget; TTRUE when it is there.
TBOOL StepColour(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 &a_ruiOut, TBOOL a_bAlpha, TFLOAT a_fStep);
// Sets the scale and removes a rotation.
void SetElementScale(T2GUIElement *a_pElement, TFLOAT a_fScale);
void SetElementScale(T2GUIElement *a_pElement, TFLOAT a_fScaleX, TFLOAT a_fScaleY);
// Mirrors a picture.
void MirrorPicture(T2GUIPolygon *a_pPicture);
TBOOL IsPictureMirrored(T2GUIPolygon *a_pPicture);
// The width of the longest line of a text.
TFLOAT GetLongestLineWidth(const TWCHAR *a_wszText, T2GUIFont *a_pFont, TFLOAT a_fMaxWidth, TFLOAT a_fScale);
// Adds a_pChild on the right of what is in a_pParent, which grows.
void AddChildRight(T2GUIElement *a_pParent, T2GUIElement *a_pChild, TFLOAT a_fGap, TFLOAT a_fScale);

// Shows a texture section in its size.
inline void SetPictureSection(T2GUIRectangle *a_pPicture, const T2GUITextureSection *a_pSection)
{
    a_pPicture->Unk7F18DC94(a_pSection->GetWidth(), a_pSection->GetHeight());
    a_pPicture->Unk7F18DCA0(a_pSection, TFALSE);
}

inline TUINT32 PackColour(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB, TFLOAT a_fA)
{
    return ((TINT)(a_fR * 255.0f) << 24) | ((TINT)(a_fG * 255.0f) << 16) | ((TINT)(a_fB * 255.0f) << 8) | (TINT)(a_fA * 255.0f);
}

#endif
