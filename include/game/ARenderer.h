#ifndef GAME_ARENDERER_H
#define GAME_ARENDERER_H

#include "game/AXYZViewportManager.h"
#include "toshi/TDList.h"
#include "toshi/TEvent.h"
#include "toshi/TQuaternion.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"

class ACamera;
class ARenderer;
class T2GUIRectangle;

template <> class TSingleton<ARenderer> {
public:
    TSingleton();
    ~TSingleton();

    static ARenderer *ms_pSingleton;
};

// The game's renderer (OpenToshi's ARenderer, 0x80 bytes). Code in game/ARenderer.cpp and game/ARendererGC.cpp.
class ARenderer : public TSingleton<ARenderer> {
public:
    // ConvertWorldToScreenClipped: the side of the screen that a point is behind
    enum {
        REGION_OnScreen,
        REGION_Left,
        REGION_Right,
        REGION_Top,
        REGION_Bottom,
        REGION_TopLeft,
        REGION_TopRight,
        REGION_BottomLeft,
        REGION_BottomRight,
        REGION_AtCamera
    };

    typedef void (*MainSceneCallback)(TFLOAT a_fDeltaTime);

    // A colour in the order of a TVector4.
    struct Colour {
        TFLOAT r;
        TFLOAT g;
        TFLOAT b;
        TFLOAT a;
    };

    ARenderer();
    virtual ~ARenderer();

    // Renders a frame.
    void Update(TFLOAT a_fDeltaTime);
    void RenderGUI(TBOOL a_bAllowBackgroundClear);
    // Darkens the world while a model is drawn on top of it.
    void RenderFade(TFLOAT a_fDeltaTime);
    // Gives the current camera to the viewport's camera object.
    void GetAppCamera();
    void InitialiseViewPort();
    TBOOL CreateInterface();
    TBOOL Create();
    void Destroy();
    void ThrowFrameEvent();
    void RenderLoadingScreen(TFLOAT a_fDeltaTime);
    void RenderMainScene(TFLOAT a_fDeltaTime, TViewport *a_pViewport, TCameraObject *a_pCameraObject, MainSceneCallback a_fnMainScene,
                         TBOOL a_bAllowBackgroundClear);
    void RenderMovie(TFLOAT a_fDeltaTime);
    void SetCameraObject(const TMatrix44 &a_rcMatrix, const ACamera *a_pCamera);

    // The screen position of a point seen from a camera; TFALSE when it isn't
    // between the near and the far plane.
    TBOOL ProjectToScreen(const ACamera *a_pCamera, const TVector4 &a_rcPosition, TVector2 &a_rvScreen);
    // Where a point of the world is on the screen, kept within the margins.
    // The result: 0 on the screen, 1 to 8 for the side or corner it is
    // behind, 9 when it is at the camera.
    TINT ConvertWorldToScreenClipped(const TVector4 &a_rcPosition, TVector2 &a_rvScreen, TFLOAT a_fLeft, TFLOAT a_fRight,
                                     TFLOAT a_fTop, TFLOAT a_fBottom);
    // The ray from a camera through a position on the screen.
    void GetScreenRay(ACamera *a_pCamera, const TVector2 &a_rcScreen, TVector3 &a_rvOrigin, TVector3 &a_rvDirection);
    void GetScreenRay(const TVector3 &a_rcPosition, const TQuaternion &a_rcRotation, const TVector2 &a_rcScreen,
                      TVector3 &a_rvOrigin, TVector3 &a_rvDirection);
    void SetBackgroundColour(TUINT8 a_uiRed, TUINT8 a_uiGreen, TUINT8 a_uiBlue);
    void CreateMainViewport();
    TViewport *GetCurrentViewport();

    // In game/ARendererGC.cpp.
    TBOOL CreateTRender();
    TBOOL CreateTRenderResources();

    // What is drawn in the world's viewport.
    static void MainScene(TFLOAT a_fDeltaTime);
    static void RenderFocusModel(TFLOAT a_fDeltaTime);
    static void RenderHUD(TFLOAT a_fDeltaTime);

    static TINT s_iCurrentCamera;

    TINT m_iUnused04;                           // 0x4
    TViewport *m_pViewport;                  // 0x8: the GUI's
    AXYZViewportManager *m_pViewportManager; // 0xC
    TViewport *m_pMainViewport;                     // 0x10
    TFLOAT m_fFar;                           // 0x14
    TINT m_iUnused18;                           // 0x18
    TINT m_iUnused1C;                           // 0x1C
    TINT m_iUnused20;                           // 0x20
    TINT m_iUnused24;                           // 0x24
    TINT m_iUnused28;                           // 0x28
    TINT m_iUnused2C;                           // 0x2C
    TINT m_iUnused30;                           // 0x30
    TGenericEmitter m_oFrameEmitter;         // 0x34
    TGenericDList m_oList;                   // 0x40
    TBOOL m_bRenderGUI;                      // 0x48
    TBOOL m_bShowViewports;                          // 0x4C
    TBOOL m_bIsLoadingScreen;                // 0x50
    TBOOL m_bWorldBehindMovie;                          // 0x54
    TUINT32 m_uiBackgroundColour;            // 0x58
    TINT m_iUnused5C;                           // 0x5C
    Colour m_oAmbientColour;                 // 0x60
    TINT m_iUnused70;                           // 0x70
    TBOOL m_bSkipFrame;                      // 0x74
    T2GUIRectangle *m_pRectangle;              // 0x78: black, for RenderFade
};

inline TSingleton<ARenderer>::TSingleton()
{
    ms_pSingleton = static_cast<ARenderer *>(this);
}

inline TSingleton<ARenderer>::~TSingleton()
{
    ms_pSingleton = TNULL;
}

#endif
