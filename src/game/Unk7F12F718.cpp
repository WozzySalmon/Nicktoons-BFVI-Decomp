// APropLever
#include <new>
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class TUnk7F069E78;
class TUnk7F12165CObj;
class TUnk7F0CFlags;
struct TUnk7F12FC9CInner {
    TUINT8 m_aUnk8[8];
    TFLOAT m_fUnk8;
};
struct TUnk7F12FC9C {
    TUINT8 m_aUnk14[0x14];
    TUnk7F12FC9CInner *m_pUnk14;
};

struct AEntityIOPacket {
    TINT m_iUnk0;
    void *m_pUnk4;
};

class TUnk7F0CB7D4;

class ABaseEntity : public TObject {
public:
    virtual ~ABaseEntity();
    virtual void Unk7F0CC0A4() __asm__("fn_7F0CC0A4");
    virtual void Unk7F0CC204(TINT a_iUnk) __asm__("fn_7F0CC204");
    virtual void Unk7F0CBEE0() __asm__("fn_7F0CBEE0");
    virtual void Unk7F0C27F4() __asm__("PostCreate__11ABaseEntity");
    virtual void Unk7F0C2130() __asm__("Destroy__11ABaseEntity");
    virtual void Unk7F0C27F8() __asm__("OnDataLoad__11ABaseEntity");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0C23A4");
    virtual void Unk7F0C27FC() __asm__("fn_7F0C27FC");
    virtual void Unk7F0CC2B0() __asm__("fn_7F0CC2B0");
    virtual void Unk7F0C2838() __asm__("fn_7F0C2838");
    virtual void Unk7F0C2870() __asm__("fn_7F0C2870");
    virtual void Unk7F0C289C() __asm__("fn_7F0C289C");
    virtual TUnk7F12165CObj *Unk7F0CC3F0() __asm__("fn_7F0CC3F0");
    virtual void Unk7F0CC3F8() __asm__("fn_7F0CC3F8");
    virtual void Unk7F0C2928() __asm__("Unk7F0C2928__11ABaseEntity");
    virtual void Unk7F0CC400() __asm__("fn_7F0CC400");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket) __asm__("HandleEntityIO__11ABaseEntityP11ABaseEntityRC15AEntityIOPacket");
    virtual void Unk7F0C293C() __asm__("fn_7F0C293C");
    virtual void Unk7F0C296C() __asm__("OnTouched__11ABaseEntityPvN21");
    virtual void Unk7F0CC1B8() __asm__("fn_7F0CC1B8");
    virtual void Unk7F0C2974() __asm__("Unk7F0C2974__11ABaseEntity");
    virtual void Unk7F0C297C() __asm__("fn_7F0C297C");
    virtual void Unk7F0C2988() __asm__("Unk7F0C2988__11ABaseEntity");
    virtual void Unk7F0C2284() __asm__("Unk7F0C2284__11ABaseEntity");
    virtual void Unk7F0C29C4() __asm__("fn_7F0CAEA8");
    virtual TBOOL Unk7F0C2990() __asm__("Unk7F0C2990__11ABaseEntity");
    virtual void Unk7F0C2998() __asm__("Unk7F0C2998__11ABaseEntity");
    virtual void Unk7F0C29A0() __asm__("fn_7F0C29A0");
    virtual void Unk7F0C29AC() __asm__("Unk7F0C29AC__11ABaseEntity");
    virtual void Unk7F0C29B4() __asm__("Unk7F0C29B4__11ABaseEntity");
    virtual TBOOL Unk7F0C22DC() __asm__("fn_7F0C22DC");
    virtual void Unk7F0C29BC() __asm__("OnLeaveState__11ABaseEntityi");
    virtual void Unk7F0C29C0() __asm__("OnEnterState__11ABaseEntityi");
    virtual void Unk7F0CC408() __asm__("fn_7F0CC408");
    virtual void Unk7F0C29C8() __asm__("Unk7F0C29C8__11ABaseEntity");
};

class AVisibleEntity : public ABaseEntity {
public:
    TUINT8 m_aUnk04[0x2c];
    TVector4 m_vUnk30;
    TVector4 m_vUnk40;
    TUINT8 m_aUnk50[0x18];
    TFLOAT m_fUnk68;
    TUINT8 m_aUnk6C[4];
    const TVector4 &GetUnk30() const { return m_vUnk30; }
    TUnk7F0CFlags *m_pUnk70;
    void *m_pUnk74;
    struct TUnk7F12FC9C *m_pUnk78;
    TUINT8 m_aUnk7C[0xa4];
};

class TUnk7F0CB7D4 {
public:
    void *m_pUnk0;
    virtual ~TUnk7F0CB7D4();
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pUnk) __asm__("fn_7F0CAA80");
    virtual void Unk7F0C27F4() __asm__("fn_7F0CB8DC");
    virtual void Unk7F0CBAC4(void *a_pUnk) __asm__("fn_7F0CBAC4");
    virtual void Unk7F0CBC24(void *a_pUnk) __asm__("fn_7F0CBC24");
    virtual TBOOL Unk7F0CBD18() __asm__("fn_7F0CBD18");
};

class AProp : public AVisibleEntity, public TUnk7F0CB7D4 {
public:
    static TClass ms_oClass;

    TBOOL Unk7F0CB134(TINT a_iAnim, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4) __asm__("fn_7F0CB134");

    TUINT8 m_aUnk128[0x18];
};

class APropLever : public AProp {
    TDECLARE_CLASS();

public:
    APropLever() __asm__("fn_7F12F788");

    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);
    void Unk7F12F9BC() __asm__("fn_7F12F9BC");
    TFLOAT Unk7F12FCDC() __asm__("fn_7F12FCDC");

    TINT m_iUnk140;
    TINT m_iUnk144;
    TINT16 m_iUnk148;
    TINT16 m_iUnk14a;
    TINT m_iUnk14c;
    TINT m_iUnk150;
    void *m_pUnk154;
    TUINT8 m_aUnk158[8];
};

TClass *APropLever::GetClass() const { return &ms_oClass; }
TObject *APropLever::CreateTObject() { return (TObject *)new APropLever(); }
TObject *APropLever::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropLever(); }
void APropLever::InitialiseClass() {}
void APropLever::DeinitialiseClass() {}
TClass APropLever::ms_oClass("APropLever", &AProp::ms_oClass, APropLever::CreateTObject, APropLever::CreateTObjectInPlace,
                       APropLever::InitialiseClass, APropLever::DeinitialiseClass, 0x0,
                       sizeof(APropLever), 16);

void APropLever::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iUnk0) {
    case 1:
        if (m_iUnk14c == 0) {
            m_iUnk144++;
            if (m_iUnk150 == 0) {
                TBOOL bHasModel = (m_pUnk74 != TNULL);
                if (bHasModel) {
                    Unk7F0C22DC();
                    return;
                }
            }
            Unk7F12F9BC();
        }
        break;
    case 2:
        if (m_iUnk14c == 0 && (m_iUnk140 == 0 || m_iUnk144 == 0)) {
            TVector4 vDir[2];
            vDir[1] = GetUnk30();
            vDir[0] = m_vUnk40 - vDir[1] * m_pUnk78->m_pUnk14->m_fUnk8;
            AEntityIOPacket oPacket;
            oPacket.m_iUnk0 = 0x13;
            oPacket.m_pUnk4 = vDir;
            a_pCaller->HandleEntityIO(this, oPacket);
        }
        break;
    case 8:
        Unk7F12F9BC();
        m_iUnk150 = 1;
        break;
    case 9:
        if (m_iUnk150 == 0) {
            Unk7F12F9BC();
            m_iUnk150 = 1;
        }
        break;
    case 10:
        if (m_iUnk14c == 1) {
            m_iUnk14c = 0;
            Unk7F0CB134(m_iUnk148, 0.0f, 0.15f, 1.0f, 1.0f);
        } else if (m_iUnk150 != 0) {
            m_iUnk150 = 0;
            Unk7F0CBC24(this);
        }
        break;
    }
}
