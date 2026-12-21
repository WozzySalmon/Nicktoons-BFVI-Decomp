// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropCoconuke: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TUnk7F069E78;
class TUnk7F13509CData;

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4(TFLOAT a_fUnk);
    virtual void Unk7F0CC204(TINT a_iUnk);
    virtual void Unk7F0CBEE0();
    virtual void Unk7F0C27F4();
    virtual void Unk7F0C2130();
    virtual void Unk7F0C27F8();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk);
    virtual void Unk7F0C27FC();
    virtual void Unk7F0CC2B0(TBOOL a_bFlag);
    virtual void Unk7F0C2838(const TVector4 &a_rcVec);
    virtual void Unk7F0C2870();
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix);
    virtual void Unk7F0CC3F0();
    virtual void Unk7F0CC3F8();
    virtual void Unk7F0C2928();
    virtual void Unk7F0CC400();
    virtual void Unk7F0C2938(void *a_pUnk, void *a_pUnk2);
    virtual void Unk7F0C293C();
    virtual void Unk7F0C296C();
    virtual void Unk7F0CC1B8();
    virtual TUnk7F13509CData *Unk7F0C2974();
    virtual void Unk7F0C297C();
    virtual void Unk7F0C2988();
    virtual void Unk7F0C2284();
    virtual void Unk7F0C29C4();
    virtual TBOOL Unk7F0C2990();
    virtual void Unk7F0C2998();
    virtual TFLOAT Unk7F0C29A0();
    virtual void Unk7F0C29AC();
    virtual TINT Unk7F0C29B4();
    virtual void Unk7F0C22DC();
    virtual void Unk7F0C29BC();
    virtual void Unk7F0C29C0();
    virtual void Unk7F0CC408();
    virtual TINT Unk7F0C29C8() = 0;

    TUINT8 m_aUnk04[0x5c];
    TINT m_iUnk60;
    TUINT8 m_aUnk64[0x10];
    void *m_pUnk74;
    TUINT8 m_aUnk78[0xa8];
};

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0;
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0CBAC4(void *a_pUnk);
    virtual void Unk7F0CBC24();
    virtual TBOOL Unk7F0CBD18();
};

class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
public:
    static TClass ms_oClass;

    AProp() __asm__("__5AProp");
    virtual ~AProp();

    virtual void Unk7F0CC0A4(TFLOAT a_fUnk) __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0CBEE0() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C2838(const TVector4 &a_rcVec) __asm__("fn_7F0CAD70");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F0CAF30");
    virtual TUnk7F13509CData *Unk7F0C2974() __asm__("Unk7F0CB45C__5AProp");
    virtual void Unk7F0C2284() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual TINT Unk7F0C29B4() __asm__("Unk7F0CB46C__5AProp");
    virtual TINT Unk7F0C29C8() __asm__("Unk7F0CB464__5AProp");
    virtual void Unk7F0CAB14();

    void Unk7F0C2134(TINT a_iUnk) __asm__("fn_7F0C2134");

    TUINT8 m_aUnk128[0x8];
    TINT m_iUnk130;
    TINT m_iUnk134;
    TUnk7F13509CData *m_pUnk138;
    TINT m_iUnk13c;
};

class TUnk7F13509CData {
public:
    TUINT8 m_aUnk[0x8c];
    TINT m_iUnk8C;
};

class APropCoconuke : public AProp {
    TDECLARE_CLASS();

public:
    APropCoconuke() __asm__("fn_7F138770");
    virtual ~APropCoconuke();

    void Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime);

    TINT m_iUnk140;           // 0x140
    TINT m_iUnk144;           // 0x144
    TINT m_iUnk148;           // 0x148
    TUINT8 m_aUnk14c[0x4];    // 0x14c
    TVector4 m_vUnk150;       // 0x150
    TUINT8 m_aUnk160[0x10];   // 0x160
    TFLOAT m_fUnk170;         // 0x170
    TUINT8 m_aUnk174[0xc];    // 0x174
    TUINT8 m_aUnk180[0xd0];   // 0x180
    TUINT8 *m_pUnk250;        // 0x250
    TUINT8 m_aUnk254[0xc];    // 0x254
};

extern TMatrix44 lbl_800CFD90 __asm__("_9TMatrix44.IDENTITY");

TClass *APropCoconuke::GetClass() const { return &ms_oClass; }
TObject *APropCoconuke::CreateTObject() { return (TObject *)new APropCoconuke(); }
TObject *APropCoconuke::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconuke(); }
void APropCoconuke::InitialiseClass() {}
void APropCoconuke::DeinitialiseClass() {}
TClass APropCoconuke::ms_oClass("APropCoconuke", &AProp::ms_oClass, APropCoconuke::CreateTObject, APropCoconuke::CreateTObjectInPlace,
                       APropCoconuke::InitialiseClass, APropCoconuke::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconuke), 16);

void APropCoconuke::Unk7F138EA0(const TVector4 &a_rcPos, const TVector4 &a_rcDir, TFLOAT a_fTime)
{
    Unk7F0C289C(lbl_800CFD90);
    Unk7F0C2838(a_rcPos);
    Unk7F0CC2B0(TTRUE);
    AProp::Unk7F0C2134(1);
    m_vUnk150 = a_rcDir;
    m_iUnk60 = 0;
    Unk7F0C2974()->m_iUnk8C = 0;
    m_iUnk148 = 1;
    m_fUnk170 = a_fTime;
    m_iUnk140 = 3;
}
