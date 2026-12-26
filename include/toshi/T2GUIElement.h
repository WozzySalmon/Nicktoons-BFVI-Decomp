#ifndef TOSHI_T2GUIELEMENT_H
#define TOSHI_T2GUIELEMENT_H

#include "toshi/T2GUITransform.h"

// The GUI elements. Methods have OpenBarnyard's names (T2GUIElement); most
// keep address labels, because many files that aren't finished call them by
// those. Code in toshi/T2GUIElement.cpp.

// A node of a GUI list (0xC bytes; OpenBarnyard's T2GUIElementNode): an
// element, or the root of an element's children.
class T2GUIElementNode {
public:
    T2GUIElementNode();
    virtual ~T2GUIElementNode();

    // Link the node in after (LinkBefore) or before (LinkAfter) a_rNode.
    void LinkBefore(T2GUIElementNode &a_rNode);
    void LinkAfter(T2GUIElementNode &a_rNode);
    // Takes the node out of its list.
    void Unlink();

    T2GUIElementNode *m_pNext; // 0x0
    T2GUIElementNode *m_pPrev; // 0x4
};

// The points of an element that another one can hang on, or hang by
// (OpenBarnyard's names).
enum T2GUIATTACHMENT {
    T2GUIATTACHMENT_TOPLEFT,
    T2GUIATTACHMENT_TOPCENTER,
    T2GUIATTACHMENT_TOPRIGHT,
    T2GUIATTACHMENT_MIDDLELEFT,
    T2GUIATTACHMENT_MIDDLECENTER,
    T2GUIATTACHMENT_MIDDLERIGHT,
    T2GUIATTACHMENT_BOTTOMLEFT,
    T2GUIATTACHMENT_BOTTOMCENTER,
    T2GUIATTACHMENT_BOTTOMRIGHT
};

// A GUI element (0x54 bytes; OpenBarnyard's T2GUIElement).
class T2GUIElement : public T2GUIElementNode {
public:
    enum {
        FLAG_VISIBLE = 1,
        FLAG_FOCUSED = 2,
    };

    T2GUIElement();
    virtual ~T2GUIElement();

    // Ticks the children.
    virtual void Tick(TFLOAT a_fDeltaTime);
    // Pushes the element's transform.
    virtual void PreRender();
    // Draws the children that are visible.
    virtual void Render();
    // Pops the transform.
    virtual void PostRender();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual TFLOAT GetWidth();
    virtual TFLOAT GetHeight();
    virtual void SetWidth(TFLOAT a_fWidth);
    virtual void SetHeight(TFLOAT a_fHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
    // The corners of the element: half the size, negated and not.
    virtual void GetMins(TFLOAT &a_rfX, TFLOAT &a_rfY);
    virtual void GetMaxs(TFLOAT &a_rfX, TFLOAT &a_rfY);
    virtual void SetColour(TUINT32 a_uiColour);
    // The colour's last byte, from 0 to 1.
    virtual void SetAlpha(TFLOAT a_fAlpha);
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void SetFocus(TBOOL a_bFocused);
    virtual TBOOL IsPointInside(const TFLOAT *a_pfPoint);

    // Tick and Render go through the children backwards from the root's
    // previous node, so AddChildHead's children are drawn below the others.
    void AddChildHead(T2GUIElement *a_pChild);
    void AddChildTail(T2GUIElement *a_pChild);
    T2GUIElement *GetFirstChild();
    T2GUIElement *GetNextChild(T2GUIElement *a_pChild);
    void SetTransform(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fAngle);
    // Inline functions the original doesn't have in this class's own file:
    // marked TSTRIPPED, or the compiler would write them out there.
    void RemoveSelf() TSTRIPPED;
    void Hide() TSTRIPPED;
    void Show() TSTRIPPED;
    // Visible, and in one of the groups that are drawn now (g_iRenderMask).
    TBOOL IsVisible() const TSTRIPPED;
    // How it is placed in its parent.
    void SetAnchors(TINT a_iAnchor, TINT a_iPivot) TSTRIPPED;
    T2GUITransform &GetTransform() TSTRIPPED;
    void SetGroups(TINT a_iGroups) TSTRIPPED;

    T2GUIElement *m_pParent;      // 0xC
    T2GUITransform m_oTransform;  // 0x10
    T2GUIElementNode m_oChildren; // 0x28: the root of the children
    TINT m_iAnchor;               // 0x34: the point of the parent it hangs on: a T2GUIATTACHMENT
    TINT m_iPivot;                // 0x38: its own point that goes there
    TFLOAT m_fWidth;              // 0x3C
    TFLOAT m_fHeight;             // 0x40
    TUINT32 m_uiColour;           // 0x44
    TUINT32 m_uiFlags;            // 0x48
    void (*m_fnOnRender)();       // 0x4C: called after the children are drawn
    TINT m_iGroups;                // 0x50: the groups it is in
};

// The groups of elements that are drawn now.
extern TINT g_iRenderMask;

// Inline: they come after the static initialiser in the original, and calls on
// objects are inlined.
inline void T2GUIElement::SetColour(TUINT32 a_uiColour)
{
    m_uiColour = a_uiColour;
}

inline void T2GUIElement::SetVisible(TBOOL a_bVisible)
{
    if (a_bVisible == TTRUE)
        m_uiFlags |= FLAG_VISIBLE;
    else
        m_uiFlags &= ~FLAG_VISIBLE;
}

inline void T2GUIElement::SetWidth(TFLOAT a_fWidth)
{
    m_fWidth = a_fWidth;
}

inline void T2GUIElement::SetHeight(TFLOAT a_fHeight)
{
    m_fHeight = a_fHeight;
}

inline TFLOAT T2GUIElement::GetWidth()
{
    return m_fWidth;
}

inline TFLOAT T2GUIElement::GetHeight()
{
    return m_fHeight;
}

inline void T2GUIElement::RemoveSelf()
{
    Unlink();
    m_pParent = TNULL;
}

inline void T2GUIElement::Hide()
{
    m_uiFlags &= ~1u;
}

inline void T2GUIElement::Show()
{
    m_uiFlags |= 1;
}

inline void T2GUIElement::SetAnchors(TINT a_iAnchor, TINT a_iPivot)
{
    m_iAnchor = a_iAnchor;
    m_iPivot = a_iPivot;
}

inline T2GUITransform &T2GUIElement::GetTransform()
{
    return m_oTransform;
}

inline void T2GUIElement::SetGroups(TINT a_iGroups)
{
    m_iGroups = a_iGroups;
}

inline TBOOL T2GUIElement::IsVisible() const
{
    return (m_uiFlags & FLAG_VISIBLE) && (m_iGroups & g_iRenderMask);
}

#endif
