// Stub written by tools/gen_class_stubs.py: only the registration of
// class TInputGCDeviceController: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

struct PADStatus {
    TUINT16 button;     // 0x0
    TINT8 stickX;       // 0x2
    TINT8 stickY;       // 0x3
    TINT8 substickX;    // 0x4
    TINT8 substickY;    // 0x5
    TUINT8 triggerLeft; // 0x6
    TUINT8 triggerRight; // 0x7
    TUINT8 analogA;     // 0x8
    TUINT8 analogB;     // 0x9
    TINT8 err;          // 0xA
};

class TInputDevice : public TObject {
public:
    TUINT8 m_aUnk0[0x34];
    TBOOL m_bIsAcquired; // 0x38
    TUINT8 m_aUnk1[0x4];
};

class TInputDeviceController : public TInputDevice {
public:
    static TClass ms_oClass;
    TUINT8 m_aUnk[0x18];
};

class TInputGCDeviceController : public TInputDeviceController {
    TDECLARE_CLASS();

public:
    typedef TINT Doodad;

    TInputGCDeviceController() __asm__("fn_7F18A8B4");

    virtual TBOOL Acquire();
    virtual TBOOL Unacquire();
    virtual void Release() {}
    virtual TINT GetButtonCount() const { return 12; }
    virtual TINT GetAxisCount() const { return 4; }
    virtual TBOOL IsForceFeedbackDevice() { return TTRUE; }
    virtual TINT GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const;
    virtual TINT GetPortIndex() { return m_iPort; }
    virtual TBOOL Unknown2();
    virtual TBOOL IsEnabled() const;

    TINT m_iPort;       // 0x58
    TUINT8 m_aUnk2[0x3C];

    static PADStatus ms_aPadStatus[4] __asm__("lbl_8011F7E0");
};

inline TBOOL TInputGCDeviceController::Unknown2()
{
    return ms_aPadStatus[m_iPort].err == 0;
}

inline TBOOL TInputGCDeviceController::IsEnabled() const
{
    return ms_aPadStatus[m_iPort].err == 0;
}

TClass *TInputGCDeviceController::GetClass() const { return &ms_oClass; }
TObject *TInputGCDeviceController::CreateTObject() { return (TObject *)new TInputGCDeviceController(); }
TObject *TInputGCDeviceController::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TInputGCDeviceController(); }
void TInputGCDeviceController::InitialiseClass() {}
void TInputGCDeviceController::DeinitialiseClass() {}
TClass TInputGCDeviceController::ms_oClass("TInputGCDeviceController", &TInputDeviceController::ms_oClass, TInputGCDeviceController::CreateTObject, TInputGCDeviceController::CreateTObjectInPlace,
                       TInputGCDeviceController::InitialiseClass, TInputGCDeviceController::DeinitialiseClass, 0x10000,
                       sizeof(TInputGCDeviceController), 4);

TBOOL TInputGCDeviceController::Acquire()
{
    m_bIsAcquired = TTRUE;
    return TTRUE;
}

TBOOL TInputGCDeviceController::Unacquire()
{
    m_bIsAcquired = TFALSE;
    return TTRUE;
}

TINT TInputGCDeviceController::GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const
{
    return 0;
}
