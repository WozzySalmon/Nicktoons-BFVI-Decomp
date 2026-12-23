// Unit 0x7F126C48-0x7F127630: APropStamper, a block that comes down every few seconds and hits what is under it.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F082750.h"
#include "game/TUnk7F1636E4.h"
#include "game/TUnk80135530.h"

class APropStamper : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState
    enum {
        STATE_Stamping = 0,
        STATE_Waiting = 1,
        STATE_Off = 2,
    };

    APropStamper() __asm__("fn_7F126CB8");
    virtual ~APropStamper();

    virtual void Unk7F0C210C(TFLOAT a_fDeltaTime) __asm__("fn_7F126E4C");
    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties) __asm__("fn_7F126D80");
    virtual void Unk7F0C2838(const TVector4 &a_rcPosition) __asm__("fn_7F1272F0");
    virtual void Unk7F0C289C(const TMatrix44 &a_rcMatrix) __asm__("fn_7F1273D4");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1271C0");
    virtual void Unk7F0C2284(TVector4 a_vHalfSize) __asm__("fn_7F127224");
    virtual TVector4 Unk7F0C29C4() __asm__("fn_7F12737C");

    // Hits the characters in its box.
    void Stamp() __asm__("fn_7F126F44");
    void Unk7F127220() __asm__("fn_7F127220");
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_eState;       // 0x140
    TINT m_iStampAnim;   // 0x144
    TFLOAT m_fTimer;     // 0x148: until it stamps
    TFLOAT m_fInitDelay; // 0x14C: -1: it starts switched off
    TFLOAT m_fGapDelay;  // 0x150
    TINT m_iDamage;      // 0x154
    TINT m_iRecoil;      // 0x158
    TBOOL m_bStampOnce;  // 0x15C
    TBOOL m_bStamped;    // 0x160
};

TClass *APropStamper::GetClass() const { return &ms_oClass; }
TObject *APropStamper::CreateTObject() { return (TObject *)new APropStamper(); }
TObject *APropStamper::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropStamper(); }
void APropStamper::InitialiseClass() {}
void APropStamper::DeinitialiseClass() {}
TClass APropStamper::ms_oClass("APropStamper", &AProp::ms_oClass, APropStamper::CreateTObject, APropStamper::CreateTObjectInPlace,
                       APropStamper::InitialiseClass, APropStamper::DeinitialiseClass, 0x10000,
                       sizeof(APropStamper), 16);

APropStamper::APropStamper()
    : m_eState(STATE_Waiting), m_iStampAnim(-1), m_fTimer(0.0f), m_fInitDelay(0.0f), m_fGapDelay(0.0f), m_iDamage(0), m_iRecoil(0),
      m_bStampOnce(TFALSE), m_bStamped(TFALSE)
{
    m_pFlags->m_uFlags |= 0x100;
}

APropStamper::~APropStamper() {}

void APropStamper::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fInitDelay, "InitDelay");
    a_pProperties->Unk7F0C8E44(&m_fGapDelay, "GapDelay");
    a_pProperties->Unk7F0C8D90(&m_iDamage, "Damage");
    a_pProperties->Unk7F0C8D90(&m_iRecoil, "Recoil");
    a_pProperties->Unk7F0C8EF8(&m_bStampOnce, "StampOnce");
    m_iStampAnim = Unk7F0CB0E4("anim_stamp");
    if (m_fInitDelay == -1.0f)
        m_eState = STATE_Off;
    m_fTimer = m_fInitDelay;
}

void APropStamper::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Waiting:
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer < 0.0f) {
            m_eState = STATE_Stamping;
            Unk7F0CB134(m_iStampAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        }
        break;
    case STATE_Stamping:
        if ((GetFlags() & 0xE00) == 0x800)
            Stamp();
        if (Unk7F0CB23C(m_iStampAnim)) {
            m_bStamped = TTRUE;
            m_eState = m_bStampOnce ? STATE_Off : STATE_Waiting;
            m_fTimer = m_fGapDelay;
        }
        break;
    }
    AProp::Unk7F0C210C(a_fDeltaTime);
    Unk7F127220();
}

void APropStamper::Stamp()
{
    TUINT32 uiCount = 0;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), GetHalfSize().Magnitude(), &uiCount, TNULL,
                                                                            TFALSE, 500, 0, TTRUE);
    for (TUINT i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->Unk7F0C2974() && ((pEntity->GetFlags() & 0x10) || pEntity->IsFlagged(0x20)) &&
            Unk7F0C2974()->Unk7F083D00(pEntity->Unk7F0C2974()->m_vCenter, pEntity->Unk7F0C2974()->GetHalfSize(), 1, TNULL) == TTRUE) {
            TVector4 vDirection;
            const TVector4 &rUp = GetTransform().AsBasisVector4(BASISVECTOR_UP);
            if (TVector4::DotProduct3(TVector4::VEC_POSY, rUp) == 1.0f)
                vDirection = pEntity->GetPosition() - GetPosition();
            else
                vDirection.Set(rUp.x, rUp.y, rUp.z, 1.0f);
            vDirection.Normalise();
            TUnk7F1636E4 oHit(0, pEntity->GetPosition(), m_iDamage, m_iRecoil, vDirection, 0);
            AEntityIOPacket oPacket;
            oPacket.m_iUnk0 = 7;
            oPacket.m_pUnk4 = &oHit;
            pEntity->HandleEntityIO(this, oPacket);
        }
    }
}

void APropStamper::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iUnk0 == 1) {
        switch (m_eState) {
        case STATE_Off:
            if (!m_bStampOnce || !m_bStamped)
                m_eState = STATE_Waiting;
            break;
        case STATE_Stamping:
        case STATE_Waiting:
            m_eState = STATE_Off;
            break;
        }
    } else if (a_rcPacket.m_iUnk0 == 11) {
        m_eState = STATE_Off;
    }
}

void APropStamper::Unk7F127220() {}

void APropStamper::Unk7F0C2284(TVector4 a_vHalfSize)
{
    AProp::Unk7F0C2284(a_vHalfSize);
    m_fUnk68 = a_vHalfSize.Magnitude();
    Unk7F0C2974()->SetHalfSize(a_vHalfSize);
    Unk7F0C2974()->m_iUnk8C = -0xb1;
}

void APropStamper::Unk7F0C2838(const TVector4 &a_rcPosition)
{
    AProp::Unk7F0C2838(a_rcPosition);
    Unk7F0C2974()->SetCenter(Unk7F0C29C4());
}

TVector4 APropStamper::Unk7F0C29C4()
{
    return ABaseEntity::Unk7F0C29C4();
}

void APropStamper::Unk7F0C289C(const TMatrix44 &a_rcMatrix)
{
    AProp::Unk7F0C289C(a_rcMatrix);
    if (Unk7F0C2974()->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        Unk7F0C2974()->SetMatrix(oMatrix);
    }
}

TFLOAT APropStamper::UnkStripped() { return -1.0f; }
