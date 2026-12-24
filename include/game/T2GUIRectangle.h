#ifndef GAME_T2GUIRECTANGLE_H
#define GAME_T2GUIRECTANGLE_H

#include "toshi/TVector2.h"
#include "game/T2GUIElement.h"

class T2GUIMaterial;
struct T2GUITextureSection;

// A picture: a GUI element that draws one textured rectangle (0x78 bytes;
// TUnk7F2AE5C0 in Nicktoons Unite!). Code in game/T2GUIRectangle.cpp.
class T2GUIRectangle : public T2GUIElement {
public:
    T2GUIRectangle();
    virtual ~T2GUIRectangle();
    virtual void Render();

    void Create(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // Takes the material and the corners from a texture section, and its size
    // too if a_bSetSize.
    void SetMaterial(const T2GUITextureSection *a_pSection, TBOOL a_bSetSize);
    // Mirror the picture.
    void FlipU();
    void FlipV();

    T2GUIMaterial *m_pMaterial; // 0x54
    TVector2 m_aUV[4];          // 0x58: the corners, clockwise from the top left
};

#endif
