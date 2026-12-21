// Stub written by tools/gen_class_stubs.py: only the registration of
// class TInputDeviceKeyboard: the TClass object, GetClass, the functions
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
    virtual TBOOL Flush() __asm__("fn_7F188198");
    virtual TINT ProcessEvents(void *a_pEmitter, TFLOAT a_fDeltaTime) = 0;
    virtual TINT GetButtonCount() const = 0;
    virtual TINT GetAxisCount() const = 0;
    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const = 0;
    virtual TBOOL StartRepeat(Doodad a_iDoodad, TFLOAT a_fFirstRepeatTime, TFLOAT a_fRepeatTime) __asm__("fn_7F187B94");
    virtual void StopRepeat(Doodad a_iDoodad) __asm__("fn_7F187DE4");
    virtual void StopAllRepeats() __asm__("fn_7F187F20");
    virtual TBOOL IsForceFeedbackDevice() __asm__("fn_7F1881A0");
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const = 0;
    virtual TBOOL IsDown(Doodad a_iDoodad) const = 0;
    virtual TINT GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const = 0;
    virtual TFLOAT GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const = 0;
    virtual TBOOL IsEnabled() const = 0;
    virtual void ThrowRepeatEvent(void *a_pEmitter, void *a_pRepeatInfo, TFLOAT a_fDeltaTime) __asm__("fn_7F1880B8");

    static TClass ms_oClass;
};

class TInputDeviceKeyboard : public TInputDevice {
    TDECLARE_CLASS();

public:
    enum {
        DOODAD_START = 0x20000,
        DOODAD_END = 0x20080
    };

    virtual ~TInputDeviceKeyboard();
    virtual TINT GetAxisCount() const;
    virtual TBOOL GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const;
    virtual const TCHAR *GetButtonFromDoodad(Doodad a_iDoodad) const __asm__("fn_7F189058");
    virtual TINT GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const;
    virtual TFLOAT GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const;
    virtual TBOOL IsShiftDown() const = 0;
    virtual TBOOL IsControlDown() const = 0;
    virtual TBOOL IsAltDown() const = 0;
    virtual TBOOL WasDown(Doodad a_iDoodad) const = 0;
    virtual TWCHAR *TranslateDoodadToCharacter(Doodad a_iDoodad) const = 0;
    virtual TINT ProcessVirtualButtons(void *a_pEmitter, TFLOAT a_fDeltaTime) __asm__("fn_7F188E58");

    TUINT8 m_aUnk[0x6c];
};

TDEFINE_CLASS_NORUNTIME(TInputDeviceKeyboard, TInputDevice, 0x10000, 1);

TInputDeviceKeyboard::~TInputDeviceKeyboard()
{
}

TINT TInputDeviceKeyboard::GetAxisCount() const
{
    return 0;
}

TINT TInputDeviceKeyboard::GetAxisInt(Doodad a_iDoodad, TINT a_iAxis) const
{
    return 0;
}

TFLOAT TInputDeviceKeyboard::GetAxisFloat(Doodad a_iDoodad, TINT a_iAxis) const
{
    return 0.0f;
}

TBOOL TInputDeviceKeyboard::GetDoodadProperties(Doodad a_iDoodad, DoodadProperties &a_rProperties) const
{
    if (a_iDoodad < DOODAD_START || a_iDoodad >= DOODAD_END)
        return TFALSE;

    a_rProperties.m_iNumAxes = 0;
    a_rProperties.m_bFlag = TFALSE;
    return TTRUE;
}
