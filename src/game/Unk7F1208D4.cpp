// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropInteractable: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"
#include "toshi/TClass.h"

struct TPropFlags {
    TUINT32 m_uiFlags;

    TBOOL IsSet(TUINT32 a_uiMask) const
    {
        TBOOL bSet = TTRUE;
        if (!(m_uiFlags & a_uiMask))
            bSet = TFALSE;
        return bSet;
    }
};

class TUnk7F069E78;

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0;
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0CBAC4(void *a_pUnk) __asm__("fn_7F0CBAC4");
    virtual void Unk7F0CBC24() __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");
};

class TUnk7F12165CInner;
class TUnk7F12165CObj;

class AVisibleEntity : public TObject {
public:
    virtual ~AVisibleEntity();
    virtual void Unk7F0CC0A4() __asm__("Unk7F0CB0C4__5APropf");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("Unk7F0CAA60__5AProp");
    virtual void Unk7F0C27F4() __asm__("Unk7F0CAAF0__5AProp");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0() __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838() __asm__("fn_7F0CAD70");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0CAF30");
    virtual TUnk7F12165CObj *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void Unk7F0C2938(void *a_pUnk, void *a_pUnk2) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C2974() __asm__("Unk7F0CB45C__5AProp");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C2284() __asm__("Unk7F0CACCC__5APropG8TVector4");
    virtual void Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual TBOOL Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0CB46C__5AProp");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void Unk7F0C29C8() __asm__("Unk7F0CB464__5AProp");

public:
    TUINT8 m_aUnk04[0x3c];
    TVector4 m_oPos40;
    TUINT8 m_aUnk50[0x18];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[4];
    TPropFlags *m_pFlags70;
    TUINT8 m_aUnk74[0xac];
};

class TUnk7F0CB7D4;

class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
public:
    static TClass ms_oClass;

    TBOOL Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");

    TUINT8 m_aUnk128[0xc];
    TINT m_iUnk134;
    TUINT8 m_aUnk138[8];
};

class TUnk7F122E38 {
public:
    TUINT8 m_aUnk[0x22];
    TUINT8 m_ucUnk22;
};

struct TUnk7F1208D4Flags {
    TUINT32 m_uiFlags;

    TBOOL IsSet(TUINT32 a_uiMask) const
    {
        TBOOL bSet = TTRUE;
        if (!(m_uiFlags & a_uiMask))
            bSet = TFALSE;
        return bSet;
    }
};

class TUnk7F07A63C;

class TUnk7F07A63COwner {
public:
    TUnk7F07A63C *Unk7F07A63C(TINT a_iUnk) __asm__("fn_7F07A63C");
    void Unk7F07A6D0(TUnk7F07A63C *a_pUnk) __asm__("fn_7F07A6D0");
};

class TUnk7F07A63C {
public:
    TUINT8 m_aUnk[8];
    void *m_pUnk08;
};

extern TUnk7F07A63COwner *lbl_80135250 __asm__("lbl_80135250");

class TUnk7F07A63COwner;

class TUnk7F00A754 {
public:
    TUINT8 m_aUnk[0x494];

    TINT Unk7F00CE40(void *a_pUnk, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_7F00CE40");
    void Unk7F00D440(TINT a_iUnk) __asm__("fn_7F00D440");
};

extern TUnk7F00A754 *lbl_8013509C __asm__("lbl_8013509C");

struct TUnk7F028814 {
    void *m_pUnk0;

    void Unk7F028814() __asm__("fn_7F028814");
};

class TUnk7F12165CInner {
public:
    TUINT8 m_aUnk[0x48];
    TUnk7F028814 *m_pUnk48;
};

class TUnk7F12165CObj {
public:
    TUINT8 m_aUnk[0xc];
    TUnk7F12165CInner *m_pUnk0C;
};

class TUnk7F12385CPair {
public:
    void *m_pUnk0;
    void *m_pUnk4;

    TBOOL IsValid() const
    {
        TBOOL bValid = TTRUE;
        if (m_pUnk0 == TNULL)
            bValid = TFALSE;
        return bValid;
    }
};

class TUnk7F12385CData {
public:
    TUINT8 m_aUnk08[8];
    TUnk7F12385CPair m_oPair;
};

class TUnk7F12385CObject {
public:
    TUINT8 m_aUnk[0x70];
    TPropFlags *m_pFlags70;
    TUINT8 m_aUnk74[0x1b0 - 0x74];
    TUnk7F12385CData *m_pUnk1B0;
};

class APropInteractable;

class TUnk7F123AD8Base {
public:
    virtual TBOOL Unk7F123AD8(APropInteractable *a_pOther);
};

class TUnk7F123AD8 : public TUnk7F123AD8Base {
public:
    TUnk7F123AD8(APropInteractable *a_pOwner) : m_pOwner(a_pOwner) {}
    virtual TBOOL Unk7F123AD8(APropInteractable *a_pOther);
    APropInteractable *m_pOwner;
};

struct TUnk7F121E18Data {
    TINT m_iUnk0;
    TUINT8 m_aUnk4[0x3c];
    TINT m_iUnk40;
};

class TUnk7F121E18Event {
public:
    TINT m_iUnk0;
    TUnk7F121E18Data *m_pUnk4;
};

struct TUnk7F0C6D70Entry {
    APropInteractable *m_pUnk0;
    TINT m_iUnk4;
};

class TUnk7F0C6D70Owner {
public:
    TUnk7F0C6D70Entry *Unk7F0C6D70(TVector4 *a_pPos, TFLOAT a_fRadius, TUINT *a_pCount, TUnk7F123AD8 *a_pFilter,
                                   TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("fn_7F0C6D70");
};

extern TUnk7F0C6D70Owner *lbl_80135530 __asm__("lbl_80135530");

class APropInteractable : public AProp {
    TDECLARE_CLASS();

public:
    APropInteractable() __asm__("fn_7F120944");

    virtual void Unk7F122E38(TBOOL a_bUnk);
    virtual TBOOL Unk7F123A90();
    virtual TFLOAT Unk7F1236F4();
    virtual TBOOL Unk7F123A98();
    virtual TBOOL Unk7F1238E4();
    virtual TBOOL Unk7F123AB8();
    void Unk7F12390C(TINT a_iUnk);

    TBOOL Unk7F123730() __asm__("fn_7F123730");
    TBOOL Unk7F1222DC(TINT a_iUnk) __asm__("fn_7F1222DC");
    void Unk7F123184(TINT a_iUnk) __asm__("fn_7F123184");
    void Unk7F1232C0() __asm__("fn_7F1232C0");

    TBOOL Unk7F121E18(TUnk7F121E18Event *a_pEvent);
    void Unk7F12165C();
    void Unk7F122390(TINT a_iUnk);
    void Unk7F1226A4();
    void Unk7F12273C(TINT a_iUnk);
    void Unk7F122408() __asm__("fn_7F122408");
    void Unk7F123238();
    void Unk7F12385C(APropInteractable *a_pObject, TINT a_iUnk);
    void Unk7F123954(TBOOL a_bUnk);
    void Unk7F1225C0(APropInteractable *a_pEntity) __asm__("fn_7F1225C0");

    TINT m_iUnk140;
    TUnk7F1208D4Flags m_oFlags144;
    TINT m_iUnk148;
    TINT m_iUnk14C;
    TINT m_iUnk150;
    TINT m_iUnk154;
    TINT m_iUnk158;
    TUINT8 m_aUnk15C[8];
    TINT m_iUnk164;
    TINT m_iUnk168;
    TUINT8 m_aUnk16C[0x44];
    TUnk7F12385CData *m_pUnk1B0;
    TUINT8 m_aUnk1B4[0xc];
    TFLOAT m_fUnk1C0;
    TFLOAT m_fUnk1C4;
    TFLOAT m_fUnk1C8;
    TFLOAT m_fUnk1CC;
    TUINT8 m_aUnk1D0[0x1c];
    TFLOAT m_fUnk1EC;
    TUINT8 m_aUnk1F0[0x1cc];
    TINT m_iUnk3BC;
    TUINT8 m_aUnk3C0[0x8];
    TUnk7F122E38 *m_pUnk3C8;
    TUnk7F07A63C *m_pUnk3CC;
};

TClass *APropInteractable::GetClass() const { return &ms_oClass; }
TObject *APropInteractable::CreateTObject() { return (TObject *)new APropInteractable(); }
TObject *APropInteractable::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropInteractable(); }
void APropInteractable::InitialiseClass() {}
void APropInteractable::DeinitialiseClass() {}

void fn_7F0CC2B0(APropInteractable *a_pThis, TBOOL a_bUnk) __asm__("fn_7F0CC2B0");
TBOOL fn_7F0C22DC(APropInteractable *a_pThis) __asm__("fn_7F0C22DC");

void APropInteractable::Unk7F122E38(TBOOL a_bUnk)
{
    fn_7F0CC2B0(this, a_bUnk);
    if (m_pUnk3C8 != TNULL) {
        if (a_bUnk)
            m_pUnk3C8->m_ucUnk22 |= 0x2;
        else
            m_pUnk3C8->m_ucUnk22 &= ~0x2;
    }
}

TFLOAT APropInteractable::Unk7F1236F4()
{
    if (m_oFlags144.IsSet(0x1))
        return m_fUnk68 + 0.3f;
    return 2.5f;
}

TBOOL APropInteractable::Unk7F1238E4()
{
    m_iUnk3BC = 1;
    return fn_7F0C22DC(this);
}

void APropInteractable::Unk7F12390C(TINT a_iUnk)
{
    if (m_iUnk150 == -1) {
        Unk7F1232C0();
    } else {
        m_iUnk168 = 1;
        m_fUnk1EC = 0.0f;
        m_iUnk164 = a_iUnk;
    }
}

TBOOL APropInteractable::Unk7F121E18(TUnk7F121E18Event *a_pEvent)
{
    TUnk7F121E18Data *pData = a_pEvent->m_pUnk4;
    if (pData == TNULL)
        return TTRUE;
    if (m_oFlags144.IsSet(0x08000000))
        return pData->m_iUnk40 == 1;
    if (m_oFlags144.IsSet(0x10000000))
        return pData->m_iUnk0 == 0x0e;
    return TTRUE;
}

void APropInteractable::Unk7F12165C()
{
    if (!Unk7F0CB134(m_iUnk14C, 0.0f, 0.15f, 1.0f, 1.0f)) {
        TUnk7F12165CObj *pObj = Unk7F0CC3F0();
        TUnk7F12165CInner *pInner = pObj->m_pUnk0C;
        pInner->m_pUnk48->Unk7F028814();
        m_iUnk134 = -1;
    }
}

void APropInteractable::Unk7F122390(TINT a_iUnk)
{
    if (m_iUnk140 < 2 || m_iUnk140 > 3) {
        m_iUnk140 = 2;
        m_iUnk164 = a_iUnk;
        m_fUnk1C0 = m_fUnk1C4;
    }
    if (m_oFlags144.IsSet(0x08000000) == TTRUE)
        lbl_8013509C->Unk7F00D440(5);
    else
        lbl_8013509C->Unk7F00D440(7);
}

void APropInteractable::Unk7F12273C(TINT a_iUnk)
{
    if ((a_iUnk & 0x200) && m_iUnk140 == 5 && m_oFlags144.IsSet(0x1))
        Unk7F122408();
    AProp::Unk7F0CC204(a_iUnk);
}

void APropInteractable::Unk7F123238()
{
    if (m_oFlags144.IsSet(0x00100000) && m_oFlags144.IsSet(0x00800000))
        return;
    Unk7F0CBAC4(this);
    m_oFlags144.m_uiFlags |= 0x00800000;
}

void APropInteractable::Unk7F12385C(APropInteractable *a_pObject, TINT a_iUnk)
{
    if (a_pObject == TNULL)
        return;
    if (!(a_pObject->m_pFlags70->m_uiFlags & 0x10))
        return;
    TUnk7F12385CData *pData = a_pObject->m_pUnk1B0;
    if (pData == TNULL)
        return;
    TUnk7F12385CPair oPair = pData->m_oPair;
    if (oPair.IsValid() == TTRUE)
        lbl_8013509C->Unk7F00CE40(oPair.m_pUnk4, a_iUnk, -1, 0, 0);
}

void APropInteractable::Unk7F123954(TBOOL a_bUnk)
{
    if (a_bUnk) {
        if (m_pUnk3CC == TNULL) {
            m_pUnk3CC = lbl_80135250->Unk7F07A63C(0);
            m_pUnk3CC->m_pUnk08 = this;
        }
    } else {
        if (m_pUnk3CC != TNULL) {
            lbl_80135250->Unk7F07A6D0(m_pUnk3CC);
            m_pUnk3CC = TNULL;
        }
    }
}

TBOOL APropInteractable::Unk7F1222DC(TINT a_iUnk)
{
    TBOOL bResult = TFALSE;
    if (m_oFlags144.IsSet(0x2000)) {
        Unk7F122390(a_iUnk);
        bResult = TTRUE;
    }
    if (m_oFlags144.IsSet(0x4000)) {
        Unk7F123184(m_iUnk150);
        bResult = TTRUE;
    }
    if (m_oFlags144.IsSet(0x8000)) {
        Unk7F12390C(a_iUnk);
        bResult = TTRUE;
    }
    return bResult;
}

template void T2DynamicVector<const TClass *>::Clear();
template TBOOL T2DynamicVector<const TClass *>::IsEmpty() const;
template TINT T2DynamicVector<const TClass *>::Size() const;
template class T2DynamicVector<const TClass *>;

TClass APropInteractable::ms_oClass("APropInteractable", &AProp::ms_oClass, APropInteractable::CreateTObject, APropInteractable::CreateTObjectInPlace,
                       APropInteractable::InitialiseClass, APropInteractable::DeinitialiseClass, 0x10000,
                       sizeof(APropInteractable), 16);

inline TBOOL APropInteractable::Unk7F123A90()
{
    return TTRUE;
}

inline TBOOL APropInteractable::Unk7F123A98()
{
    return Unk7F123730();
}

inline TBOOL APropInteractable::Unk7F123AB8()
{
    return Unk7F123730();
}
