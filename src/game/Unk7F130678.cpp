// Unit 0x7F130678-0x7F130970: APropTriggerVO, a trigger that plays a line of speech.
#include <new>
#include "toshi/TObject.h"
#include "game/ASimpleVOManager.h"
#include "game/APlayerEntity.h"
#include "game/APropTrigger.h"
#include "game/AEntityParams.h"

class APropTriggerVO : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTriggerVO();
    virtual ~APropTriggerVO();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual TBOOL CanObjectTrigger(TObject *a_pObject);
    virtual void Trigger();

    TINT m_iVoiceID; // 0x130
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

class TUnk7F014BB4 {
public:
    TINT Unk7F014E1C(TINT a_iIndex);
    TINT Unk7F0156F0(const TCHAR *a_szName) __asm__("Unk7F0156F0__12TUnk7F014BB4PCc");
};

TUnk7F014BB4 *fn_7F016020() __asm__("fn_7F016020");

TClass *APropTriggerVO::GetClass() const { return &ms_oClass; }
TObject *APropTriggerVO::CreateTObject() { return (TObject *)new APropTriggerVO(); }
TObject *APropTriggerVO::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropTriggerVO(); }
void APropTriggerVO::InitialiseClass() {}
void APropTriggerVO::DeinitialiseClass() {}
TClass APropTriggerVO::ms_oClass("APropTriggerVO", &APropTrigger::ms_oClass, APropTriggerVO::CreateTObject, APropTriggerVO::CreateTObjectInPlace,
                       APropTriggerVO::InitialiseClass, APropTriggerVO::DeinitialiseClass, 0x10000,
                       sizeof(APropTriggerVO), 16);

APropTriggerVO::APropTriggerVO() {}

APropTriggerVO::~APropTriggerVO() {}

void APropTriggerVO::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);
    const TCHAR *szVoice;
    a_pProperties->Unk7F0C910C(&szVoice, "VO_ID");
    TUnk7F014BB4 *pUnk = fn_7F016020();
    m_iVoiceID = pUnk->Unk7F0156F0(szVoice);
    pUnk->Unk7F014E1C(m_iVoiceID);
}

void APropTriggerVO::PostCreate()
{
    APropTrigger::PostCreate();
}

void APropTriggerVO::Trigger()
{
    ASimpleVOManager::ms_pSingleton->Play(m_iVoiceID);
}

TBOOL APropTriggerVO::CanObjectTrigger(TObject *a_pObject)
{
    TINT iPlayer = APropTrigger::CanObjectTrigger(a_pObject);
    if (iPlayer != 0 && ((TObject *)a_pObject)->IsA(&APlayerEntity::ms_oClass))
        iPlayer = ((APlayerEntity *)a_pObject)->m_iUnk120;
    return iPlayer;
}

TFLOAT APropTriggerVO::UnkStripped() { return -1.0f; }
