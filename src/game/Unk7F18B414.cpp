// Stub written by tools/gen_class_stubs.py: only the registration of
// class TInputGCInterface: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TInputDevice;

void PADReset(TUINT a_uiMask) __asm__("fn_800269D4");

class TInputInterface : public TObject {
public:
    TInputInterface() __asm__("__15TInputInterface");
    virtual ~TInputInterface() = 0;

    virtual TBOOL Initialise() = 0;
    virtual TBOOL Deinitialise() = 0;
    virtual TBOOL AcquireAll() __asm__("AcquireAll__15TInputInterface");
    virtual TBOOL UnacquireAll() __asm__("UnacquireAll__15TInputInterface");
    virtual TBOOL FlushAll() __asm__("fn_7F18A474");
    virtual void SetExclusiveMode(TBOOL a_bIsExclusive) __asm__("SetExclusiveMode__15TInputInterfacei");
    virtual TBOOL GetExclusiveMode() const __asm__("GetExclusiveMode__C15TInputInterface");
    virtual TINT ProcessEvents(TFLOAT a_fDeltaTime) __asm__("fn_7F18A51C");
    virtual void StopAllRepeats() __asm__("StopAllRepeats__15TInputInterface");

    void AddDevice(TInputDevice *a_pDevice) __asm__("AddDevice__15TInputInterfaceP12TInputDevice");
    TBOOL ReleaseAllDevices() __asm__("fn_7F18A1F8");

    static TClass ms_oClass;
    TUINT8 m_aUnk[0x30];
};

class TInputGCInterface : public TInputInterface {
    TDECLARE_CLASS();

public:
    TInputGCInterface();
    virtual ~TInputGCInterface();
    virtual TBOOL Initialise();
    virtual TBOOL Deinitialise();
};

class TInputDevice : public TObject {
public:
    virtual TBOOL Acquire() = 0;
    TUINT8 m_aUnk[0x3C];
};

class TInputDeviceController : public TInputDevice {
public:
    TUINT8 m_aUnk[0x18];
};

class TInputGCDeviceController : public TInputDeviceController {
    TDECLARE_CLASS();

public:
    TInputGCDeviceController() __asm__("fn_7F18A8B4");
    virtual TBOOL Acquire();
    TBOOL Initialise(TINT a_iPort) __asm__("fn_7F18A944");

    TUINT8 m_aUnk[0x40];
};

TClass *TInputGCInterface::GetClass() const { return &ms_oClass; }
TObject *TInputGCInterface::CreateTObject() { return (TObject *)new TInputGCInterface(); }
TObject *TInputGCInterface::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TInputGCInterface(); }
void TInputGCInterface::InitialiseClass() {}
void TInputGCInterface::DeinitialiseClass() {}
TClass TInputGCInterface::ms_oClass("TInputGCInterface", &TInputInterface::ms_oClass, TInputGCInterface::CreateTObject, TInputGCInterface::CreateTObjectInPlace,
                       TInputGCInterface::InitialiseClass, TInputGCInterface::DeinitialiseClass, 0x10000,
                       sizeof(TInputGCInterface), 4);

TInputGCInterface::TInputGCInterface() {}

TInputGCInterface::~TInputGCInterface()
{
    Deinitialise();
}

TBOOL TInputGCInterface::Initialise()
{
    for (TINT i = 0; i < 4; i++)
    {
        TInputGCDeviceController *pController = new TInputGCDeviceController();
        AddDevice(pController);
        if (pController->Initialise(i))
            pController->Acquire();
    }
    return TTRUE;
}

TBOOL TInputGCInterface::Deinitialise()
{
    PADReset(0xf0000000);
    return ReleaseAllDevices();
}

