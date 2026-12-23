#ifndef GAME_TUNK7F18BD34_H
#define GAME_TUNK7F18BD34_H

#include "toshi/T2GUITransform.h"

// The GUI elements. Methods have OpenBarnyard's names (T2GUIElement); most
// keep address labels, because many files that aren't finished call them by
// those. Code in game/Unk7F18BC70.cpp.

// A node of a GUI list (0xC bytes; OpenBarnyard's T2GUIElementNode): an
// element, or the root of an element's children.
class TUnk7F18BD34Node {
public:
    TUnk7F18BD34Node() __asm__("fn_7F18BC70");
    virtual ~TUnk7F18BD34Node();

    // Link the node in after (LinkBefore) or before (LinkAfter) a_rNode.
    void LinkBefore(TUnk7F18BD34Node &a_rNode) __asm__("fn_7F18BCD8");
    void LinkAfter(TUnk7F18BD34Node &a_rNode) __asm__("fn_7F18BCF4");
    // Takes the node out of its list.
    void Unlink() __asm__("fn_7F18BD10");

    TUnk7F18BD34Node *m_pNext; // 0x0
    TUnk7F18BD34Node *m_pPrev; // 0x4
};

// A GUI element (0x54 bytes; OpenBarnyard's T2GUIElement).
class TUnk7F18BD34 : public TUnk7F18BD34Node {
public:
    enum {
        FLAG_VISIBLE = 1,
        FLAG_FOCUSED = 2,
    };

    TUnk7F18BD34() __asm__("fn_7F18BD34");
    virtual ~TUnk7F18BD34();

    // Ticks the children.
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F18BED0");
    // Pushes the element's transform.
    virtual void PreRender() __asm__("fn_7F18BF44");
    // Draws the children that are visible.
    virtual void Render() __asm__("fn_7F18C320");
    // Pops the transform.
    virtual void PostRender() __asm__("fn_7F18C3F0");
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight) __asm__("fn_7F18C4A8");
    virtual TFLOAT GetWidth() __asm__("fn_7F18C750");
    virtual TFLOAT GetHeight() __asm__("fn_7F18C758");
    virtual void SetWidth(TFLOAT a_fWidth) __asm__("fn_7F18C740");
    virtual void SetHeight(TFLOAT a_fHeight) __asm__("fn_7F18C748");
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight) __asm__("fn_7F18C4BC");
    // The corners of the element: half the size, negated and not.
    virtual void GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY) __asm__("fn_7F18C4C8");
    virtual void GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY) __asm__("fn_7F18C534");
    virtual void SetColour(TUINT32 a_uiColour) __asm__("fn_7F18C710");
    // The colour's last byte, from 0 to 1.
    virtual void SetAlpha(TFLOAT a_fAlpha) __asm__("fn_7F18C67C");
    virtual void SetVisible(TBOOL a_bVisible) __asm__("fn_7F18C718");
    virtual void SetFocus(TBOOL a_bFocused) __asm__("fn_7F18C654");
    virtual TBOOL IsPointInside(const TFLOAT *a_pfPoint) __asm__("fn_7F18C5A0");

    // Tick and Render go through the children backwards from the root's
    // previous node, so AddChildHead's children are drawn below the others.
    void AddChildHead(TUnk7F18BD34 *a_pChild) __asm__("fn_7F18BE0C");
    void AddChildTail(TUnk7F18BD34 *a_pChild) __asm__("fn_7F18BE50");
    TUnk7F18BD34 *GetFirstChild() __asm__("fn_7F18BE94");
    TUnk7F18BD34 *GetNextChild(TUnk7F18BD34 *a_pChild) __asm__("fn_7F18BEB4");
    void SetTransform(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fAngle) __asm__("fn_7F18C42C");
    // Inline functions the original doesn't have in this class's own file:
    // marked TSTRIPPED, or the compiler would write them out there.
    void RemoveSelf() TSTRIPPED;
    void Hide() TSTRIPPED;
    void Show() TSTRIPPED;
    // Visible, and in one of the groups that are drawn now (lbl_80135764).
    TBOOL IsVisible() const TSTRIPPED;
    // How it is placed in its parent.
    void SetAnchors(TINT a_iAnchor, TINT a_iPivot) TSTRIPPED;
    T2GUITransform &GetTransform() TSTRIPPED;
    void SetUnk50(TINT a_iUnk) TSTRIPPED;

    TUnk7F18BD34 *m_pParent;      // 0xC
    T2GUITransform m_oTransform;  // 0x10
    TUnk7F18BD34Node m_oChildren; // 0x28: the root of the children
    TINT m_iAnchor;               // 0x34: the point of the parent it hangs on (0-8, 4 = centre)
    TINT m_iPivot;                // 0x38: its own point that goes there
    TFLOAT m_fWidth;              // 0x3C
    TFLOAT m_fHeight;             // 0x40
    TUINT32 m_uiColour;           // 0x44
    TUINT32 m_uiFlags;            // 0x48
    void (*m_fnOnRender)();       // 0x4C: called after the children are drawn
    TINT m_iUnk50;                // 0x50: the groups it is in
};

// The groups of elements that are drawn now.
extern TINT lbl_80135764 __asm__("lbl_80135764");

// Inline: they come after the static initialiser in the original, and calls on
// objects are inlined.
inline void TUnk7F18BD34::SetColour(TUINT32 a_uiColour)
{
    m_uiColour = a_uiColour;
}

inline void TUnk7F18BD34::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible == TTRUE)
        m_uiFlags |= FLAG_VISIBLE;
    else
        m_uiFlags &= ~FLAG_VISIBLE;
}

inline void TUnk7F18BD34::SetWidth(TFLOAT a_fWidth)
{
    m_fWidth = a_fWidth;
}

inline void TUnk7F18BD34::SetHeight(TFLOAT a_fHeight)
{
    m_fHeight = a_fHeight;
}

inline TFLOAT TUnk7F18BD34::GetWidth()
{
    return m_fWidth;
}

inline TFLOAT TUnk7F18BD34::GetHeight()
{
    return m_fHeight;
}

inline void TUnk7F18BD34::RemoveSelf()
{
    Unlink();
    m_pParent = TNULL;
}

inline void TUnk7F18BD34::Hide()
{
    m_uiFlags &= ~1u;
}

inline void TUnk7F18BD34::Show()
{
    m_uiFlags |= 1;
}

inline void TUnk7F18BD34::SetAnchors(TINT a_iAnchor, TINT a_iPivot)
{
    m_iAnchor = a_iAnchor;
    m_iPivot = a_iPivot;
}

inline T2GUITransform &TUnk7F18BD34::GetTransform()
{
    return m_oTransform;
}

inline void TUnk7F18BD34::SetUnk50(TINT a_iUnk)
{
    m_iUnk50 = a_iUnk;
}

inline TBOOL TUnk7F18BD34::IsVisible() const
{
    return (m_uiFlags & FLAG_VISIBLE) && (m_iUnk50 & lbl_80135764);
}

#endif
