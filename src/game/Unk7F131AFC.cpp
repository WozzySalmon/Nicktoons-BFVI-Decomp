// Stub written by tools/gen_class_stubs.py: only the registration of
// class APropStamper2: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"

class TUnk7F069E78;

class AProp : public TObject {
public:
    static TClass ms_oClass;

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F0CAA80");

    TUINT8 m_aUnk04[0x13c];
};

TMatrix44 lbl_800CEA70(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CEAB0(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CEAF0(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
TMatrix44 lbl_800CEB30(-1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

class APropStamper2 : public AProp {
    TDECLARE_CLASS();

public:
    APropStamper2() __asm__("fn_7F131B6C");

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);

    TINT m_iUnk140;
    TINT m_iUnk144;
    TFLOAT m_fUnk148;
    TFLOAT m_fInitDelay;
    TFLOAT m_fGapDelay;
    TINT m_iDamage;
    TINT m_iRecoil;
    TINT m_iStampOnce;
    TINT m_iUnk160;
    TFLOAT m_fUnk164;
    TUINT8 m_aUnk168[0x28];
    TFLOAT m_fUnk190;
    TFLOAT m_fUnk194;
    TFLOAT m_fHoldDelay;
    TFLOAT m_fDistance;
    TUINT8 m_aUnk1A0[0x10];
    TINT m_iCauseDamage;
    TINT m_iUnk1b4;
    TINT m_iStampDown;
    TINT m_iUseCollision;
    TINT m_iTwoWayKnock;
    TINT m_iUnk1c4;
    TINT m_iSoundIDIn;
    TINT m_iSoundIDOut;
};

TBOOL fn_7F0C8E44(TUnk7F069E78 *a_pProperties, TFLOAT *a_pOut, const TCHAR *a_szName)
    __asm__("Unk7F0C8E44__12TUnk7F069E78PfPCc");
TBOOL fn_7F0C8D90(TUnk7F069E78 *a_pProperties, TINT *a_pOut, const TCHAR *a_szName)
    __asm__("Unk7F0C8D90__12TUnk7F069E78PiPCc");
TBOOL fn_7F0C8EF8(TUnk7F069E78 *a_pProperties, TINT *a_pOut, const TCHAR *a_szName)
    __asm__("Unk7F0C8EF8__12TUnk7F069E78PiPCc");
TBOOL fn_7F0C91C0(TUnk7F069E78 *a_pProperties, void **a_ppOut, const TCHAR *a_szName)
    __asm__("fn_7F0C91C0");
TINT fn_7F0158A8(void *a_pName) __asm__("fn_7F0158A8");

TClass *APropStamper2::GetClass() const { return &ms_oClass; }
TObject *APropStamper2::CreateTObject() { return (TObject *)new APropStamper2(); }
TObject *APropStamper2::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropStamper2(); }
void APropStamper2::InitialiseClass() {}
void APropStamper2::DeinitialiseClass() {}
TClass APropStamper2::ms_oClass("APropStamper2", &AProp::ms_oClass, APropStamper2::CreateTObject, APropStamper2::CreateTObjectInPlace,
                       APropStamper2::InitialiseClass, APropStamper2::DeinitialiseClass, 0x10000,
                       sizeof(APropStamper2), 16);

void APropStamper2::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    fn_7F0C8E44(a_pProperties, &m_fInitDelay, "InitDelay");
    fn_7F0C8E44(a_pProperties, &m_fGapDelay, "GapDelay");
    fn_7F0C8D90(a_pProperties, &m_iDamage, "Damage");
    fn_7F0C8D90(a_pProperties, &m_iRecoil, "Recoil");
    fn_7F0C8EF8(a_pProperties, &m_iStampOnce, "StampOnce");
    if (m_fInitDelay == -1.0f) {
        m_iUnk140 = 4;
    }
    m_fUnk148 = m_fInitDelay;

    TFLOAT fStampSpeed = 1.0f;
    TFLOAT fReturnSpeed = 1.0f;
    TINT iAltReturnSpeed = 0;
    fn_7F0C8E44(a_pProperties, &fStampSpeed, "StampSpeed");
    fn_7F0C8E44(a_pProperties, &m_fHoldDelay, "HoldDelay");
    fn_7F0C8E44(a_pProperties, &m_fDistance, "Distance");
    m_fUnk190 = m_fDistance / fStampSpeed;
    fn_7F0C8EF8(a_pProperties, &iAltReturnSpeed, "AltReturnSpeed");
    fn_7F0C8E44(a_pProperties, &fReturnSpeed, "ReturnSpeed");
    fn_7F0C8EF8(a_pProperties, &m_iCauseDamage, "CauseDamage");
    fn_7F0C8EF8(a_pProperties, &m_iStampDown, "StampDown");
    fn_7F0C8EF8(a_pProperties, &m_iTwoWayKnock, "TwoWayKnock");
    fn_7F0C8EF8(a_pProperties, &m_iUseCollision, "UseCollision");
    if (iAltReturnSpeed != 0) {
        m_fUnk194 = m_fDistance / fReturnSpeed;
    } else {
        m_fUnk194 = m_fUnk190;
    }

    void *pSoundIn;
    fn_7F0C91C0(a_pProperties, &pSoundIn, "SoundIDIn");
    m_iSoundIDIn = fn_7F0158A8(pSoundIn);
    void *pSoundOut;
    fn_7F0C91C0(a_pProperties, &pSoundOut, "SoundIDOut");
    m_iSoundIDOut = fn_7F0158A8(pSoundOut);
}
