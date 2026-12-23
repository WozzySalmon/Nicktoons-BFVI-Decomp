#ifndef GAME_AXYZVIEWPORTMANAGER_H
#define GAME_AXYZVIEWPORTMANAGER_H

#include "toshi/TCameraObject.h"
#include "toshi/TViewport.h"

// The four viewports of the world: the quarters of the screen, or one of them
// on all of it (OpenToshi's AXYZViewportManager, 0x34 bytes). Code in
// game/AXYZViewportManager.cpp.
class AXYZViewportManager {
public:
    enum VIEWPORT {
        VIEWPORT_NONE = -1,
        VIEWPORT_TopLeft,
        VIEWPORT_TopRight,
        VIEWPORT_BottomLeft,
        VIEWPORT_BottomRight,
        VIEWPORT_Count
    };

    AXYZViewportManager();
    ~AXYZViewportManager();

    TViewport *CreateViewport(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fWidth, TFLOAT a_fHeight);

    // Puts the current viewport on the full screen, or each in its quarter.
    void SetFullScreen(TBOOL a_bFullScreen);
    // The display without the margins.
    void GetScreenRect(TFLOAT &a_rfX, TFLOAT &a_rfY, TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    // The first viewport with that position of the screen in it.
    VIEWPORT GetViewportAt(TINT a_iX, TINT a_iY) const TSTRIPPED;
    // The direction from a viewport's camera through it.
    void GetScreenRay(VIEWPORT a_eViewport, TINT a_iX, TINT a_iY, TVector4 &a_rvDirection) const TSTRIPPED;
    void SetMargins(TINT a_iLeft, TINT a_iRight, TINT a_iTop, TINT a_iBottom);

    TViewport *GetViewport(TINT a_iIndex) const { return m_apViewports[a_iIndex]; }
    TViewport *GetCurrentViewport() const { return m_apViewports[m_uiCurrentViewport]; }
    TCameraObject *GetCurrentCameraObject() const { return m_apCameraObjects[m_uiCurrentViewport]; }

    TViewport *m_apViewports[VIEWPORT_Count];         // 0x0
    TCameraObject *m_apCameraObjects[VIEWPORT_Count]; // 0x10
    TINT m_uiCurrentViewport;                         // 0x20
    TINT m_iMarginLeft;                               // 0x24
    TINT m_iMarginRight;                              // 0x28
    TINT m_iMarginTop;                                // 0x2C
    TINT m_iMarginBottom;                             // 0x30
};

#endif
