// Unit 0x7F12E2AC-0x7F12E5FC: APropTriggerReverb, a trigger that sets the reverb.
#include <new>
#include "toshi/TObject.h"
#include "game/APlayerEntity.h"
#include "game/APropTrigger.h"
#include "game/TUnk7F069E78.h"

class APropTriggerReverb : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTriggerReverb();
    virtual ~APropTriggerReverb();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual TINT Unk7F129278(void *a_pObject);
    virtual void Unk7F128DD8();

    void SetReverbType(TINT a_iType);

    TINT m_iReverbType; // 0x130
    TUINT8 m_aUnk134[0xc];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

TINT fn_7F015D4C() __asm__("fn_7F015D4C");
void fn_7F015D1C(TBOOL a_bUnk, TINT a_iReverbType) __asm__("fn_7F015D1C");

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

void APropTriggerReverb::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0C23A4(a_pProperties);
    TINT iType;
    a_pProperties->Unk7F0C8D90(&iType, "ReverbType");
    SetReverbType(iType);
}

void APropTriggerReverb::Unk7F128DD8()
{
    if (fn_7F015D4C() != m_iReverbType)
        fn_7F015D1C(TTRUE, m_iReverbType);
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

TINT APropTriggerReverb::Unk7F129278(void *a_pObject)
{
    TINT iPlayer = APropTrigger::Unk7F129278(a_pObject);
    if (iPlayer != 0 && ((TObject *)a_pObject)->IsA(&APlayerEntity::ms_oClass))
        iPlayer = ((APlayerEntity *)a_pObject)->m_iUnk120;
    return iPlayer;
}

TFLOAT APropTriggerReverb::UnkStripped() { return -1.0f; }
