#include <new>
#include "toshi/TObject.h"
#include "game/TUnk7F0CB7D4.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"

class TUnk7F069E78;

class APropSwitch;

class APropSwitch : public AProp {
    TDECLARE_CLASS();

public:
    void Unk7F0C2360() __asm__("fn_7F0C2360");
    APropSwitch() __asm__("fn_7F12769C");
    virtual ~APropSwitch();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F127728");
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket) __asm__("fn_7F12776C");
    virtual TBOOL Unk7F0C2990() __asm__("fn_7F127904");

    TINT m_iUnk140;
    TINT m_iUnk144;
    TUINT8 m_aUnk148[8];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

void Unk7F0C8EF8(TUnk7F069E78 *a_pProperties, TINT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");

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
    m_iUnk140 = 0;
    m_iUnk144 = 0;
}

APropSwitch::~APropSwitch() {}

void APropSwitch::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    Unk7F0C8EF8(a_pProperties, &m_iUnk144, "TriggerOnce");
}

void APropSwitch::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    TINT iType = a_rPacket.m_iUnk0;
    if (iType == 2) {
        if (m_iUnk140 == 0 || m_iUnk144 == 0) {
            TBOOL bHasModel = (m_pUnk74 != TNULL);
            if (bHasModel) {
                Unk7F0C22DC();
            } else {
                m_iUnk140 = 1;
                Unk7F0CBAC4(this);
            }
        }
    } else if (iType == 8) {
        if (m_iUnk140 == 0 || m_iUnk144 == 0) {
            m_iUnk140 = 1;
            Unk7F0CBAC4(this);
            Unk7F0C2360();
        }
    }
}

TBOOL APropSwitch::Unk7F0C2990()
{
    return TTRUE;
}

TFLOAT APropSwitch::UnkStripped() { return -1.0f; }
