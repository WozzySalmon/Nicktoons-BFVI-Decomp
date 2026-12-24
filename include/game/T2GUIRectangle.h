#ifndef GAME_T2GUIRECTANGLE_H
#define GAME_T2GUIRECTANGLE_H

#include "toshi/TVector2.h"
#include "game/T2GUIElement.h"

class T2GUIMaterial;
struct T2GUITextureSection;

// A picture: a GUI element that draws one textured rectangle (0x78 bytes;
// TUnk7F2AE5C0 in Nicktoons Unite!). Code in game/Unk7F18DC14.cpp.
class T2GUIRectangle : public T2GUIElement {
public:
    T2GUIRectangle() __asm__("fn_7F18DC14");
    virtual ~T2GUIRectangle();
    virtual void Render();

    void Unk7F18DC94(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F18DC94");
    // Takes the material and the corners from a texture section, and its size
    // too if a_bSetSize.
    void Unk7F18DCA0(const T2GUITextureSection *a_pSection, TBOOL a_bSetSize) __asm__("fn_7F18DCA0");
    // Mirror the picture.
    void Unk7F18DE74() __asm__("fn_7F18DE74");
    void Unk7F18DE98() __asm__("fn_7F18DE98");

    T2GUIMaterial *m_pMaterial; // 0x54
    TVector2 m_aUV[4];          // 0x58: the corners, clockwise from the top left
};

#endif
