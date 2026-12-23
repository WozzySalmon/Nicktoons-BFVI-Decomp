// Unit 0x7F130678-0x7F130970: APropTriggerVO, a trigger that plays a line of speech.
#include <new>
#include "toshi/TObject.h"
#include "game/APlayerEntity.h"
#include "game/APropTrigger.h"
#include "game/TUnk7F069E78.h"

class APropTriggerVO : public APropTrigger {
    TDECLARE_CLASS();

public:
    APropTriggerVO();
    virtual ~APropTriggerVO();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual TINT Unk7F129278(void *a_pObject);
    virtual void Unk7F128DD8();

    TINT m_iVoiceID; // 0x130
    TUINT8 m_aUnk134[0xc];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

class TUnk7F014BB4 {
public:
    TINT Unk7F014E1C(TINT a_iIndex);
    TINT Unk7F0156F0(const TCHAR *a_szName) __asm__("Unk7F0156F0__12TUnk7F014BB4PCc");
};

class TUnk801350C0 {
public:
    void Unk7F0136B4(TINT a_iVoiceID) __asm__("fn_7F0136B4");
};

extern TUnk801350C0 *lbl_801350C0 __asm__("lbl_801350C0");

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

void APropTriggerVO::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0C23A4(a_pProperties);
    const TCHAR *szVoice;
    a_pProperties->Unk7F0C910C(&szVoice, "VO_ID");
    TUnk7F014BB4 *pUnk = fn_7F016020();
    m_iVoiceID = pUnk->Unk7F0156F0(szVoice);
    pUnk->Unk7F014E1C(m_iVoiceID);
}

void APropTriggerVO::Unk7F0C27F4()
{
    APropTrigger::Unk7F0C27F4();
}

void APropTriggerVO::Unk7F128DD8()
{
    lbl_801350C0->Unk7F0136B4(m_iVoiceID);
}

TINT APropTriggerVO::Unk7F129278(void *a_pObject)
{
    TINT iPlayer = APropTrigger::Unk7F129278(a_pObject);
    if (iPlayer != 0 && ((TObject *)a_pObject)->IsA(&APlayerEntity::ms_oClass))
        iPlayer = ((APlayerEntity *)a_pObject)->m_iUnk120;
    return iPlayer;
}

TFLOAT APropTriggerVO::UnkStripped() { return -1.0f; }
