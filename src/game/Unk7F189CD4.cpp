// Stub written by tools/gen_class_stubs.py: only the registration of
// class TInputDeviceMouse: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TInputDevice : public TObject {
public:
    typedef TINT Doodad;

    struct DoodadProperties {
        TINT m_iNumAxes;
        TBOOL m_bFlag;
    };

    virtual ~TInputDevice() = 0;

    virtual TBOOL Acquire() = 0;
    virtual TBOOL Unacquire() = 0;
    virtual void Release() = 0;
    virtual void Update(TFLOAT a_fDeltaTime) = 0;
    virtual TBOOL Flush() __asm__("Flush__12TInputDevice");
    virtual TINT ProcessEvents(void *a_pEmitter, TFLOAT a_fDeltaTime) = 0;
    virtual TINT GetButtonCount() const = 0;
    virtual TINT GetAxisCount() const = 0;
    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const = 0;
    virtual TBOOL StartRepeat(Doodad a_iDoodad, TFLOAT a_fFirstRepeatTime, TFLOAT a_fRepeatTime) __asm__("StartRepeat__12TInputDeviceiff");
    virtual void StopRepeat(Doodad a_iDoodad) __asm__("StopRepeat__12TInputDevicei");
    virtual void StopAllRepeats() __asm__("StopAllRepeats__12TInputDevice");
    virtual TBOOL IsForceFeedbackDevice() __asm__("IsForceFeedbackDevice__12TInputDevice");
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const = 0;
    virtual TBOOL IsDown(Doodad a_iDoodad) const = 0;
    virtual TINT GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const = 0;
    virtual TFLOAT GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const = 0;
    virtual TBOOL IsEnabled() const = 0;
    virtual void ThrowRepeatEvent(void *a_pEmitter, void *a_pRepeatInfo, TFLOAT a_fDeltaTime) __asm__("ThrowRepeatEvent__12TInputDeviceRt8TEmitter2Z15TInputInterfaceZQ215TInputInterface10InputEventPQ212TInputDevice10RepeatInfof");

    static TClass ms_oClass;

    TUINT8 m_aUnk[0x3c];
};

class TInputDeviceMouse : public TInputDevice {
    TDECLARE_CLASS();

public:
    enum {
        BUTTON_1 = 0x30001,
        BUTTON_2 = 0x30002,
        BUTTON_3 = 0x30003,
        BUTTON_4 = 0x30004,
        BUTTON_5 = 0x30005,
        BUTTON_6 = 0x30006,
        BUTTON_7 = 0x30007,
        BUTTON_8 = 0x30008,
        BUTTON_WHEEL_FORWARD = 0x30009,
        BUTTON_WHEEL_BACKWARD = 0x3000A,
        AXIS_CURSOR = 0x3000B,
        AXIS_WHEEL = 0x3000C
    };

    virtual ~TInputDeviceMouse();

    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const;
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const;
};

TDEFINE_CLASS_NORUNTIME(TInputDeviceMouse, TInputDevice, 0x10000, 1);

TInputDeviceMouse::~TInputDeviceMouse()
{
}

TBOOL TInputDeviceMouse::GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const
{
    if (a_iDoodad < 0x30000 || AXIS_WHEEL < a_iDoodad)
        return TFALSE;

    if (a_iDoodad == AXIS_CURSOR) {
        a_rProperties.m_iNumAxes = 2;
        a_rProperties.m_bFlag = TFALSE;
    } else if (a_iDoodad == AXIS_WHEEL) {
        a_rProperties.m_iNumAxes = 1;
        a_rProperties.m_bFlag = TFALSE;
    } else {
        a_rProperties.m_iNumAxes = 0;
        a_rProperties.m_bFlag = TFALSE;
    }

    return TTRUE;
}

const TCHAR *TInputDeviceMouse::GetButtonFromDoodad(Doodad a_iDoodad) const
{
    switch (a_iDoodad) {
    case BUTTON_1:
        return "BUTTON_1";
    case BUTTON_2:
        return "BUTTON_2";
    case BUTTON_3:
        return "BUTTON_3";
    case BUTTON_4:
        return "BUTTON_4";
    case BUTTON_5:
        return "BUTTON_5";
    case BUTTON_6:
        return "BUTTON_6";
    case BUTTON_7:
        return "BUTTON_7";
    case BUTTON_8:
        return "BUTTON_8";
    case BUTTON_WHEEL_FORWARD:
        return "BUTTON_WHEEL_FORWARD";
    case BUTTON_WHEEL_BACKWARD:
        return "BUTTON_WHEEL_BACKWARD";
    case AXIS_CURSOR:
        return "AXIS_CURSOR";
    case AXIS_WHEEL:
        return "AXIS_WHEEL";
    default:
        return "UNKNOWN";
    }
}
