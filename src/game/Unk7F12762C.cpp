#include <new>
#include "toshi/TObject.h"

class TUnk7F069E78;

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4();
    virtual void Unk7F0CC204();
    virtual void Unk7F0CBEE0();
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C2130();
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk);
    virtual void Unk7F0C27FC();
    virtual void Unk7F0CC2B0();
    virtual void Unk7F0C2838();
    virtual void Unk7F0C2870();
    virtual void Unk7F0C289C();
    virtual void Unk7F0CC3F0();
    virtual void Unk7F0CC3F8();
    virtual void Unk7F0C2928();
    virtual void Unk7F0CC400();
    virtual void Unk7F0C2938(void *a_pUnk, void *a_pUnk2);
    virtual void Unk7F0C293C();
    virtual void Unk7F0C296C();
    virtual void Unk7F0CC1B8();
    virtual void Unk7F0C2974();
    virtual void Unk7F0C297C();
    virtual void Unk7F0C2988();
    virtual void Unk7F0C2284();
    virtual void Unk7F0C29C4();
    virtual TBOOL Unk7F0C2990();
    virtual void Unk7F0C2998();
    virtual void Unk7F0C29A0();
    virtual void Unk7F0C29AC();
    virtual void Unk7F0C29B4();
    virtual TBOOL Unk7F0C22DC();
    virtual void Unk7F0C29BC();
    virtual void Unk7F0C29C0();
    virtual void Unk7F0CC408();
    virtual void Unk7F0C29C8() = 0;

public:
    TUINT8 m_aUnk4[0x70];
    void *m_pUnk74;

private:
    TUINT8 m_aUnk78[0xa8];
};

class APropSwitch;

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0; // 0x00
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CB868");
    virtual void Unk7F0C27F4() __asm__("fn_7F0CB8DC");
    virtual void Unk7F0CBAC4(APropSwitch *a_pUnk) __asm__("fn_7F0CBAC4");
    virtual void Unk7F0CBC24() __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");
};

class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
public:
    static TClass ms_oClass;

    AProp() __asm__("__5AProp");
    virtual ~AProp();

    virtual void Unk7F0CC0A4() __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0CBEE0() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C2838() __asm__("fn_7F0CAD70");
    virtual void Unk7F0C289C() __asm__("fn_7F0CAF30");
    virtual void Unk7F0C2974() __asm__("Unk7F0CB45C__5AProp");
    virtual void Unk7F0C2284() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual void Unk7F0C29B4() __asm__("Unk7F0CB46C__5AProp");
    virtual void Unk7F0C29C8() __asm__("Unk7F0CB464__5AProp");
    virtual void Unk7F0CAB14();

private:
    TUINT8 m_aUnk128[0x18];
};

class APropSwitch : public AProp {
    TDECLARE_CLASS();

public:
    APropSwitch() __asm__("fn_7F12769C");
    virtual ~APropSwitch();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F127728");
    virtual void Unk7F0C2938(void *a_pUnk, void *a_pUnk2) __asm__("fn_7F12776C");
    virtual TBOOL Unk7F0C2990() __asm__("fn_7F127904");

    TINT m_iUnk140;
    TINT m_iUnk144;
    TUINT8 m_aUnk148[8];
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
};

void Unk7F0C8EF8(TUnk7F069E78 *a_pProperties, TINT *a_pOut, const TCHAR *a_szName) __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");
void Unk7F0C2360(APropSwitch *a_pThis) __asm__("fn_7F0C2360");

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

void APropSwitch::Unk7F0C2938(void *a_pUnk, void *a_pUnk2)
{
    TINT iType = *(TINT *)a_pUnk2;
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
            Unk7F0C2360(this);
        }
    }
}

TBOOL APropSwitch::Unk7F0C2990()
{
    return TTRUE;
}

TFLOAT APropSwitch::UnkStripped() { return -1.0f; }
