#ifndef GAME_AINPUTMANAGER2_H
#define GAME_AINPUTMANAGER2_H

#include "game/AInputMap.h"
#include "game/TStaticSingleton.h"
#include "toshi/T2Vector.h"

class TInputDevice;
class TVector2;

// One of the input manager's controllers: the device and its index. Made as
// nobody's.
struct AInputDeviceHandle {
    AInputDeviceHandle() : m_pDevice(TNULL), m_iIndex(0) {}

    void Clear()
    {
        m_pDevice = TNULL;
        m_iIndex = 0;
    }
    TBOOL IsUsed() const { return m_pDevice != TNULL; }
    TBOOL IsValid() const
    {
        TBOOL bValid = TTRUE;
        if (m_pDevice == TNULL)
            bValid = TFALSE;
        return bValid;
    }
    void *GetPointer() const { return m_pDevice; }
    TINT GetIndex() const { return m_iIndex; }
    // The same device.
    TBOOL operator==(const AInputDeviceHandle &a_rcOther) const { return m_pDevice == a_rcOther.m_pDevice; }

    void *m_pDevice;
    TINT m_iIndex;
};

// No controller.
extern AInputDeviceHandle g_oNoController __asm__("lbl_8013618C");

// The controllers that somebody has taken.
typedef T2Vector<AInputDeviceHandle, 2> TUnk801350A0;
template <> TBOOL TUnk801350A0::IsEmpty() const;

// The input manager (0x154 bytes), kept in lbl_80135098: it has the pads and
// the control modes. Code in game/AInputManager2.cpp and game/AInputManager2GC.cpp.
class AInputManager2 : public TStaticSingleton<AInputManager2> {
public:
    enum {
        NUM_CONTROLLERS = 2,
        MODE_None = 11
    };

    AInputManager2();
    virtual ~AInputManager2();

    void Update(TFLOAT a_fDeltaTime);
    // Takes a controller and gives it back.
    void AddInGameController(const AInputDeviceHandle &a_rcController);
    void RemoveInGameController(const AInputDeviceHandle &a_rcController);
    // How many pads there are.
    TINT GetNumPads();
    // Whether the pads vibrate, for the game's settings too.
    void LoadDeviceButtonConfigFromSave(TINT a_iValue);
    TBOOL Unk7F00A9E4();
    void GetCursorXY(TINT *a_pOut1, TINT *a_pOut2);
    AInputDeviceHandle *GetControllerHandle(TINT a_iIndex);
    void GetCameraAimAxis(TVector2 *a_pOut, AInputDeviceHandle *a_pSlot);
    void GetCameraMoveAxis(TVector2 *a_pOut, AInputDeviceHandle *a_pSlot);
    // The number of controllers in use.
    TINT GetConnectedDeviceCount();
    // Finds the pads.
    void UpdateControllers();
    // Whether a button of an action is down, on any controller.
    TBOOL GetButtonDown(TINT a_iAction);
    // The port of a device, or 0 when it isn't a pad.
    static TINT GetDevicePort(TInputDevice *a_pDevice);
    // Whether any button is down.
    TBOOL IsAnyButtonPressed();
    void SetContext(TINT a_iUnk);
    void SetDeviceButtonConfig(TINT a_iValue);
    // The one with this device, or TNULL.
    AInputDeviceHandle *GetDeviceHandle(void *a_pDevice);
    void SetPerDeviceButtonConfig(TINT a_iIndex, TINT a_iValue);
    TINT GetPerDeviceButtonConfig(TINT a_iIndex);
    AInputDeviceHandle *GetDeviceHandle(TINT a_iIndex);
    void ResetPerDeviceButtonConfig();
    void RemoveAllInGameControllers();

    // The stick of a controller, and whether a button of an action is down.
    void GetStick(TVector2 *a_pOut, const AInputDeviceHandle &a_rcController);
    TBOOL GetButtonDown(TINT a_iAction, const AInputDeviceHandle &a_rcController);
    TBOOL CheckIfValidDevice(const AInputDeviceHandle *a_pController);
    TBOOL GetButtonDown(TINT a_iAction, AInputMap::ActionMap *a_pActions, void *a_pController);

    static AInputManager2 *ms_pSingleton __asm__("lbl_80135098");

    AInputDeviceHandle m_aControllers[NUM_CONTROLLERS]; // 0x4
    TUnk801350A0 m_oInGameControllers;                     // 0x14
    AInputMap m_oActions;                   // 0x28
    TINT m_iContext;                            // 0x134: the control mode
    AInputDeviceHandle m_oActiveDevice;                         // 0x138: the only one that counts, if any
    void *m_pLastController;                   // 0x140: whose button was found last
    TINT m_iVibration;                            // 0x144: whether the pads vibrate
    TINT m_aiVibration[NUM_CONTROLLERS];           // 0x148
};

#endif
