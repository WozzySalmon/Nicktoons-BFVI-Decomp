#include <new>
#include "toshi/TObject.h"
#include "game/ATriggerUtil.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"

class AEntityParams;

class APropSwitch;

class APropSwitch : public AProp {
    TDECLARE_CLASS();

public:
    void DeleteLevelEvent() __asm__("DeleteLevelEvent__11ABaseEntity");
    APropSwitch();
    virtual ~APropSwitch();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL IsInteractable() { return TTRUE; }

    TINT m_iTriggered;
    TINT m_iTriggerOnce;
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

void GetBoolValue(AEntityParams *a_pProperties, TINT *a_pOut, const TCHAR *a_szName) __asm__("GetBoolValue__13AEntityParamsPiPCc");

TClass *APropSwitch::GetClass() const { return &ms_oClass; }
TObject *APropSwitch::CreateTObject() { return (TObject *)new APropSwitch(); }
TObject *APropSwitch::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropSwitch(); }
void APropSwitch::InitialiseClass() {}
void APropSwitch::DeinitialiseClass() {}
TClass APropSwitch::ms_oClass("APropSwitch", &AProp::ms_oClass, APropSwitch::CreateTObject, APropSwitch::CreateTObjectInPlace,
                              APropSwitch::InitialiseClass, APropSwitch::DeinitialiseClass, 0x10000,
                              sizeof(APropSwitch), 16);

APropSwitch::APropSwitch()
{
    m_iTriggered = 0;
    m_iTriggerOnce = 0;
}

APropSwitch::~APropSwitch() {}

void APropSwitch::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    GetBoolValue(a_pProperties, &m_iTriggerOnce, "TriggerOnce");
}

void APropSwitch::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    TINT iType = a_rPacket.m_iMessage;
    if (iType == 2) {
        if (m_iTriggered == 0 || m_iTriggerOnce == 0) {
            TBOOL bHasModel = (m_pUnlockEvent != TNULL);
            if (bHasModel) {
                DoLevelEvent();
            } else {
                m_iTriggered = 1;
                TriggerAllTargets(this);
            }
        }
    } else if (iType == 8) {
        if (m_iTriggered == 0 || m_iTriggerOnce == 0) {
            m_iTriggered = 1;
            TriggerAllTargets(this);
            DeleteLevelEvent();
        }
    }
}

TFLOAT APropSwitch::UnkStripped() { return -1.0f; }
