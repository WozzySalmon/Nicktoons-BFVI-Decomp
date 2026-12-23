#ifndef GAME_TUNK80135760_H
#define GAME_TUNK80135760_H

#include "toshi/Defines.h"
#include "toshi/T2GUIRenderer.h"
#include "game/TUnk7F18BD34.h"

class TUnk80135760;

// The GUI's root (0x54 bytes): only an element, 640 by 480. It has no vtable
// of its own and calls the element's functions directly, so the element is a
// member.
class TUnk7F18BB70 {
public:
    TUnk7F18BB70(TUnk80135760 *a_pGUI) __asm__("fn_7F18BB70");
    ~TUnk7F18BB70();

    void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F18BC14");
    void Render() __asm__("fn_7F18BC34");

    TUnk7F18BD34 m_oElement; // 0x0
};

// The GUI (0xC bytes; OpenBarnyard's T2GUI), kept in lbl_80135760. Code in
// game/Unk7F18B994.cpp.
class TUnk80135760 {
public:
    TUnk80135760() __asm__("fn_7F18B994");
    ~TUnk80135760();

    static TUnk80135760 *CreateSingleton() __asm__("fn_7F18BA48");
    static void DestroySingleton() __asm__("fn_7F18BA84");

    void SetRenderer(T2GUIRenderer *a_pRenderer) __asm__("fn_7F18BABC");
    T2GUIRenderer *Unk7F18BAC4() const __asm__("fn_7F18BAC4");
    void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F18BACC");
    void Render() __asm__("fn_7F18BAF8");

    // The element the others are added to.
    TUnk7F18BD34 *GetRootElement() const { return &m_pRoot->m_oElement; }

    T2GUIRenderer *m_pRenderer;  // 0x0
    TUnk7F18BB70 *m_pRoot;       // 0x4
    TUnk7F18BB70 *m_pDefaultRoot; // 0x8: the one the constructor makes
};

extern TUnk80135760 *lbl_80135760 __asm__("lbl_80135760");

// Which of the root's elements are drawn (made from their TUnk7F18BD34::m_iUnk50).
extern TINT lbl_80135764 __asm__("lbl_80135764");
void Unk7F18C6E4(TINT a_iMask) __asm__("fn_7F18C6E4");

#endif
