#ifndef GAME_T2GUI_H
#define GAME_T2GUI_H

#include "toshi/Defines.h"
#include "toshi/T2GUIRenderer.h"
#include "game/T2GUIElement.h"

class T2GUI;

// The GUI's root (0x54 bytes): only an element, 640 by 480. It has no vtable
// of its own and calls the element's functions directly, so the element is a
// member.
class T2GUIContext {
public:
    T2GUIContext(T2GUI *a_pGUI) __asm__("fn_7F18BB70");
    ~T2GUIContext();

    void Tick(TFLOAT a_fDeltaTime);
    void Render();

    T2GUIElement m_oElement; // 0x0
};

// The GUI (0xC bytes; OpenBarnyard's T2GUI), kept in lbl_80135760. Code in
// game/Unk7F18B994.cpp.
class T2GUI {
public:
    T2GUI() __asm__("fn_7F18B994");
    ~T2GUI();

    static T2GUI *CreateSingleton();
    static void DestroySingleton();

    void SetRenderer(T2GUIRenderer *a_pRenderer);
    T2GUIRenderer *Unk7F18BAC4() const __asm__("fn_7F18BAC4");
    void Tick(TFLOAT a_fDeltaTime);
    void Render();

    // The element the others are added to.
    T2GUIElement *GetRootElement() const { return &m_pRoot->m_oElement; }

    T2GUIRenderer *m_pRenderer;  // 0x0
    T2GUIContext *m_pRoot;       // 0x4
    T2GUIContext *m_pDefaultRoot; // 0x8: the one the constructor makes
};

extern T2GUI *lbl_80135760 __asm__("lbl_80135760");

// Which of the root's elements are drawn (made from their T2GUIElement::m_iUnk50).
extern TINT lbl_80135764 __asm__("lbl_80135764");
void Unk7F18C6E4(TINT a_iMask) __asm__("fn_7F18C6E4");

#endif
