// Unit 0x7F12E2AC-0x7F12E5FC: APropTriggerReverb, a trigger that sets the reverb.
#include <new>
#include "toshi/TObject.h"
#include "game/APlayerEntity.h"
#include "game/APropTrigger.h"
#include "game/AEntityParams.h"

class APropTriggerReverb : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTriggerReverb();
    virtual ~APropTriggerReverb();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual TBOOL CanObjectTrigger(TObject *a_pObject);
    virtual void Trigger();

    void SetReverbType(TINT a_iType);

    TINT m_iReverbType; // 0x130
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TINT GetSoundReverb() __asm__("GetSoundReverb__Fv");
void SetSoundReverb(TBOOL a_bUnk, TINT a_iReverbType) __asm__("SetSoundReverb__Fii");

TClass *APropTriggerReverb::GetClass() const { return &ms_oClass; }
TObject *APropTriggerReverb::CreateTObject() { return (TObject *)new APropTriggerReverb(); }
TObject *APropTriggerReverb::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerReverb(); }
void APropTriggerReverb::InitialiseClass() {}
void APropTriggerReverb::DeinitialiseClass() {}
TClass APropTriggerReverb::ms_oClass("APropTriggerReverb", &APropTrigger::ms_oClass, APropTriggerReverb::CreateTObject, APropTriggerReverb::CreateTObjectInPlace,
                       APropTriggerReverb::InitialiseClass, APropTriggerReverb::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerReverb), 16);

APropTriggerReverb::APropTriggerReverb() {}

APropTriggerReverb::~APropTriggerReverb() {}

void APropTriggerReverb::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    TINT iType;
    a_pProperties->GetValue(&iType, "ReverbType");
    SetReverbType(iType);
}

void APropTriggerReverb::Trigger()
{
    if (GetSoundReverb() != m_iReverbType)
        SetSoundReverb(TTRUE, m_iReverbType);
}

void APropTriggerReverb::SetReverbType(TINT a_iType)
{
    switch (a_iType) {
    case 0:
        m_iReverbType = 0;
        break;
    case 1:
        m_iReverbType = 1;
        break;
    case 2:
        m_iReverbType = 2;
        break;
    case 3:
        m_iReverbType = 3;
        break;
    case 4:
        m_iReverbType = 4;
        break;
    case 5:
        m_iReverbType = 5;
        break;
    case 6:
        m_iReverbType = 6;
        break;
    case 7:
        m_iReverbType = 7;
        break;
    case 8:
        m_iReverbType = 8;
        break;
    case 9:
        m_iReverbType = 9;
        break;
    }
}

TBOOL APropTriggerReverb::CanObjectTrigger(TObject *a_pObject)
{
    TINT iPlayer = APropTrigger::CanObjectTrigger(a_pObject);
    if (iPlayer != 0 && ((TObject *)a_pObject)->IsA(&APlayerEntity::ms_oClass))
        iPlayer = ((APlayerEntity *)a_pObject)->m_iUnk120;
    return iPlayer;
}

TFLOAT APropTriggerReverb::UnkStripped() { return -1.0f; }
