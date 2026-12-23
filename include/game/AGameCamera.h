#ifndef GAME_AGAMECAMERA_H
#define GAME_AGAMECAMERA_H

#include "game/ACamera.h"
#include "game/AConsoleVar.h"

class APlayerEntity;
class TTRB;

// The camera that follows the players (0x580 bytes). Code in
// game/Unk7F02A738.cpp.
class AGameCamera : public ACamera {
    TDECLARE_CLASS();

public:
    // A place where the camera is fixed or chosen by hand (0x68 bytes in the
    // level's file): a turned box.
    struct Region {
        TINT m_iID;               // 0x0
        TVector4 *m_pCentre;      // 0x4
        TVector4 *m_apAxes[3];    // 0x8
        TFLOAT m_afHalfSize[3];   // 0x14
        TINT m_iCamera;           // 0x20: always this one, or -1
        TINT m_iNumNeighbours;    // 0x24
        TINT m_aiNeighbours[16];  // 0x28: their cameras count too
    };

    // A camera placed in the level (0x40 bytes). The points aren't TVector4s,
    // which are aligned.
    struct Camera {
        enum TYPE {
            TYPE_Region = 2,
            TYPE_Unused = 3
        };

        TINT m_iType;        // 0x0
        TVector3 m_vFrom;    // 0x4
        TVector3 m_vAt;      // 0x10
        TVector3 m_vFrom2;   // 0x1C: closer; (0, 0, 0) for none
        TVector3 m_vAt2;     // 0x28
        TFLOAT m_fFOV;       // 0x34
        TINT m_iRegion;      // 0x38
        TINT m_iUnk3C;
    };

    // A box where the camera looks from the side (0x20 bytes).
    struct SideScroll {
        TVector4 *m_pCentre;    // 0x0
        TVector4 *m_apAxes[3];  // 0x4
        TFLOAT m_afHalfSize[3]; // 0x10
        TINT m_iUnk1C;
    };

    // A cylinder: the camera goes around it (0x28 bytes).
    struct Cylinder {
        const TVector4 &GetPosition() const { return *(const TVector4 *)&m_vPosition; }

        TINT m_iUnk0;
        TFLOAT m_fRadius;     // 0x4
        TFLOAT m_fHeight;     // 0x8
        TFLOAT m_fFOV;        // 0xC
        TFLOAT m_fDistance;   // 0x10
        TFLOAT m_fUp;         // 0x14
        TVector3 m_vPosition; // 0x18: the middle of its top
        const TCHAR *m_szType; // 0x24: "invert": seen from the inside
    };

    template <class T>
    struct List {
        TINT m_iNum;  // 0x0
        T *m_pItems;  // 0x4
    };

    struct RegionList {
        TUINT m_uiNum;     // 0x0
        Region *m_pItems; // 0x4
    };

    // How one of the placed cameras looks.
    struct View {
        View() : m_iCamera(-1) {}

        TINT m_iCamera;      // 0x0
        TVector4 m_vDirection; // 0x10
        TFLOAT m_fFOV;       // 0x20
        TFLOAT m_fDistance;  // 0x24
    };

    AGameCamera() __asm__("fn_7F02A7A8");
    virtual ~AGameCamera();
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F02B068");
    virtual void Unk7F029BF0(TBOOL a_bEnabled) { m_bEnabled = a_bEnabled; }
    virtual TBOOL Unk7F029BF4() { return m_bEnabled; }

    // Loads the settings that all levels share.
    void LoadSettings();
    // Loads the level's camera data.
    TBOOL Load(const TCHAR *a_szFileName);
    void Unload();

private:
    // The player dances: the enemies wait.
    void SetCelebrating(TBOOL a_bCelebrating) TSTRIPPED;
    // Whether there are two players.
    TBOOL UpdateTarget(TFLOAT a_fDeltaTime, TVector4 &a_rvTarget, TFLOAT &a_rfDistance, TVector4 &a_rvOffset, TVector4 &a_rvPlayers);
    void UpdateOneCamera(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iCamera, TBOOL a_bTwoPlayers, TFLOAT &a_rfFOV);
    void UpdateTwoCameras(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TFLOAT a_fBlend, TINT a_iCamera1, TINT a_iCamera2,
                          TBOOL a_bTwoPlayers, TFLOAT &a_rfFOV);
    void UpdateRegionCamera(TFLOAT a_fDeltaTime, TINT a_iRegion, TFLOAT &a_rfFOV);
    // Moves the camera and changes its field of view as fast as is allowed.
    void Smooth(TFLOAT a_fDeltaTime, TVector4 &a_rvPosition, TFLOAT &a_rfFOV);
    // The region with a camera of its own at a point, or -1.
    TINT FindRegion(const TVector4 &a_rcPosition);
    TBOOL IsInRegion(TINT a_iRegion, const TVector4 &a_rcPosition);
    TBOOL IsInSideScroll(const TVector4 &a_rcPosition);
    // A spring that pulls a_rvPosition towards a_rcTarget.
    void Spring(TFLOAT a_fDampXY, TFLOAT a_fDampZ, TFLOAT a_fDeltaTime, TVector4 &a_rvPosition, const TVector4 &a_rcTarget,
                TVector4 &a_rvVelocity);
    // The one or two placed cameras closest to a point; returns how many.
    TINT FindCameras(const TVector4 &a_rcPosition, TINT *a_piCameras, TFLOAT &a_rfBlend);
    void SetViews(TINT a_iCamera1, TINT a_iCamera2, TBOOL a_bTwoPlayers);
    void UpdateZoom(TFLOAT a_fDeltaTime, TBOOL a_bTwoPlayers, TFLOAT a_fDistance);
    Cylinder *FindCylinder(const TVector4 &a_rcPosition);
    void UpdateCylinder(TFLOAT &a_rfFOV, TFLOAT a_fDistance, TBOOL a_bTwoPlayers);
    // Behind the player who aims a catapult.
    void UpdateCatapult();

public:
    TBOOL m_bReset;              // 0x300: go straight to where it should be
    TVector4 m_vPosition;        // 0x310
    TVector4 m_vTarget;          // 0x320
    TVector4 m_vTargetVelocity;  // 0x330
    TINT m_iRegionCamera;        // 0x340
    TFLOAT m_fRegionBlend;       // 0x344: the part of the old view that is left
    TVector4 m_vBlendPosition;   // 0x350
    TVector4 m_vBlendTarget;     // 0x360
    TFLOAT m_fBlendFOV;          // 0x370
    TBOOL m_bSideScroll;         // 0x374
    TFLOAT m_fZoom;              // 0x378
    TBOOL m_bEnabled;            // 0x37C
    View m_oView2;               // 0x380
    View m_oView1;               // 0x3B0
    Cylinder *m_pCylinder;       // 0x3E0
    TBOOL m_bCatapult;           // 0x3E4
    TBOOL m_bCelebrating;        // 0x3E8
    TFLOAT m_fCelebrate;         // 0x3EC
    APlayerEntity *m_pCelebratingPlayer; // 0x3F0
    TFLOAT m_fCylinderBlend;     // 0x3F4
    Cylinder *m_pOldCylinder;    // 0x3F8
    TBOOL m_bInvert;             // 0x3FC
    AConsoleVar m_cvHeight;             // 0x400
    AConsoleVar m_cvSpeed;              // 0x40C
    AConsoleVar m_cvSideScrollSpeed;    // 0x418
    AConsoleVar m_cvOffset;             // 0x424
    AConsoleVar m_cvSideOffset;         // 0x430
    AConsoleVar m_cvWeight;             // 0x43C
    AConsoleVar m_cvDamp;               // 0x448
    AConsoleVar m_cvSideDamp;           // 0x454
    AConsoleVar m_cvCylDamp;            // 0x460
    AConsoleVar m_cvMax;                // 0x46C
    AConsoleVar m_cvZoomSpeed;          // 0x478
    AConsoleVar m_cvCylSpeed;           // 0x484
    AConsoleVar m_cvCataRear;           // 0x490
    AConsoleVar m_cvCataUp;             // 0x49C
    AConsoleVar m_cvCataSide;           // 0x4A8
    AConsoleVar m_cvCataFOV;            // 0x4B4
    AConsoleVar m_cvCataPitch;          // 0x4C0
    AConsoleVar m_cvVertDamp;           // 0x4CC
    AConsoleVar m_cvShow;               // 0x4D8
    AConsoleVar m_cvCylBlend;           // 0x4E4
    AConsoleVar m_cvCylMax;             // 0x4F0
    AConsoleVar m_cvForceMultiCam;      // 0x4FC
    AConsoleVar m_cvCelebrateZoomSpeed; // 0x508
    AConsoleVar m_cvCelebrateMinDistance; // 0x514
    AConsoleVar m_cvCelebrateReverse;   // 0x520
    AConsoleVar m_cvTestZ;              // 0x52C
    AConsoleVar m_cvInvertCyl;          // 0x538
    AConsoleVar m_cvTwoPlayCutoff;      // 0x544
    TTRB *m_pTRB;                // 0x550
    RegionList *m_pRegions;      // 0x554
    List<Camera> *m_pCameras;    // 0x558
    List<SideScroll> *m_pSideScrolls; // 0x55C
    List<Cylinder> *m_pCylinders; // 0x560
    TBOOL m_abInvert[5];         // 0x564: for the first cylinders
};

#endif
