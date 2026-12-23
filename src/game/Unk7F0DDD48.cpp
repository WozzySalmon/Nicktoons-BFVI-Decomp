#include <new>
#include "toshi/TObject.h"

// ---------------------------------------------------------------------------
// APropPlatform / ATurfMonster
// ---------------------------------------------------------------------------

class TUnkPrimaryRoot {
public:
    virtual TClass *GetClass() const __asm__("GetClass__C13APropPlatform");
    virtual void Delete() __asm__("Delete__7TObject");
    virtual ~TUnkPrimaryRoot();
};

class TUnkPrimary : public TUnkPrimaryRoot {
public:
    TUINT8 m_aUnk4[0x11c]; // 0x04..0x11f, primary base size 0x120

    virtual void v4() __asm__("fn_7F124E24");
    virtual TINT v5() __asm__("fn_7F0CC204");
    virtual void v6() __asm__("Unk7F0CAA60__5AProp");
    virtual void v7() __asm__("fn_7F124654");
    virtual void v8() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0DDE40() __asm__("OnDataLoad__11ABaseEntity");
    virtual void v10() __asm__("fn_7F124190");
    virtual void v11() __asm__("fn_7F0C27FC");
    virtual void v12() __asm__("fn_7F0CC2B0");
    virtual void v13() __asm__("fn_7F0CAD70");
    virtual void v14() __asm__("fn_7F0C2870");
    virtual void v15() __asm__("fn_7F0CAF30");
    virtual void v16() __asm__("fn_7F0CC3F0");
    virtual void v17() __asm__("fn_7F0CC3F8");
    virtual void v18() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void v19() __asm__("fn_7F0CC400");
    virtual void v20() __asm__("fn_7F124800");
    virtual void v21() __asm__("fn_7F1255BC");
    virtual void v22() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void v23() __asm__("fn_7F0CC1B8");
    virtual void v24() __asm__("Unk7F0CB45C__5AProp");
    virtual void v25() __asm__("fn_7F0C297C");
    virtual void v26() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void v27() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void v28() __asm__("fn_7F0CAEA8");
    virtual void v29() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void v30() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void v31() __asm__("fn_7F0C29A0");
    virtual void v32() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void v33() __asm__("Unk7F0CB46C__5AProp");
    virtual void v34() __asm__("fn_7F0C22DC");
    virtual void v35() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void v36() __asm__("OnEnterState__11ABaseEntityi");
    virtual void v37() __asm__("fn_7F0CC408");
    virtual void v38() __asm__("Unk7F0CB464__5AProp");
    virtual void v39() __asm__("fn_7F0CAB14");
};

class TUnkSecondaryData {
public:
    TUINT8 m_aUnk[4];
};

class TUnkSecondary : public TUnkSecondaryData {
public:
    virtual ~TUnkSecondary();
    virtual void v10() __asm__("fn_7F124190");
    virtual void v7() __asm__("fn_7F124654");
    virtual void s4() __asm__("fn_7F0CBAC4");
    virtual void s5() __asm__("fn_7F0CBC24");
    virtual void s6() __asm__("fn_7F0CBD18");
};

class APropPlatform : public TUnkPrimary, public TUnkSecondary {
public:
    static TClass ms_oClass;
    virtual ~APropPlatform();
    TUINT8 m_aUnk128[0x23c - 0x128];
};

class ATurfMonster : public APropPlatform {
    TDECLARE_CLASS();

public:
    ATurfMonster() __asm__("fn_7F0DDDB8");
    virtual ~ATurfMonster();
    virtual void v4() __asm__("fn_7F0DDF7C");
    virtual TINT v5() __asm__("fn_7F0DE1D8");
    virtual void v7() __asm__("fn_7F0DDEB0");
    virtual void Unk7F0DDE40();
    virtual void v10() __asm__("fn_7F0DDE44");

    TUINT8 m_aUnk23c[4];
    TINT m_iUnk240;
    TUINT8 m_aUnk244[0xc];
};

TClass *ATurfMonster::GetClass() const { return &ms_oClass; }
TObject *ATurfMonster::CreateTObject() { return (TObject *)new ATurfMonster(); }
TObject *ATurfMonster::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ATurfMonster(); }
void ATurfMonster::InitialiseClass() {}
void ATurfMonster::DeinitialiseClass() {}
TClass ATurfMonster::ms_oClass("ATurfMonster", &APropPlatform::ms_oClass, ATurfMonster::CreateTObject, ATurfMonster::CreateTObjectInPlace,
                       ATurfMonster::InitialiseClass, ATurfMonster::DeinitialiseClass, 0x10000,
                       sizeof(ATurfMonster), 16);

ATurfMonster::~ATurfMonster() {}

void ATurfMonster::Unk7F0DDE40() {}

TINT ATurfMonster::v5()
{
    return TUnkPrimary::v5();
}
