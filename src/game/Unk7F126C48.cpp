// Unit 0x7F126C48-0x7F127630: APropStamper, a block that comes down every few seconds and hits what is under it.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/AEntityParams.h"
#include "game/TUnk7F082750.h"
#include "game/AAttackMessage.h"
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

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F126E4C");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F126D80");
    virtual void SetPosition(const TVector4 &a_rcPosition) __asm__("fn_7F1272F0");
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix) __asm__("fn_7F1273D4");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket) __asm__("fn_7F1271C0");
    virtual void SetBBox(TVector4 a_vHalfSize) __asm__("fn_7F127224");
    virtual TVector4 GetBasePosition() __asm__("fn_7F12737C");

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

void APropStamper::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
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

void APropStamper::Tick(TFLOAT a_fDeltaTime)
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
    AProp::Tick(a_fDeltaTime);
    Unk7F127220();
}

void APropStamper::Stamp()
{
    TUINT32 uiCount = 0;
    TUnk7F0C4B38Result *pResults = lbl_80135530->Unk7F0C6D70(GetPosition(), GetHalfSize().Magnitude(), &uiCount, TNULL,
                                                                            TFALSE, 500, 0, TTRUE);
    for (TUINT i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() && ((pEntity->GetFlags() & 0x10) || pEntity->IsFlagged(0x20)) &&
            GetCollisionObject()->Unk7F083D00(pEntity->GetCollisionObject()->m_vCenter, pEntity->GetCollisionObject()->GetHalfSize(), 1, TNULL) == TTRUE) {
            TVector4 vDirection;
            const TVector4 &rUp = GetTransform().AsBasisVector4(BASISVECTOR_UP);
            if (TVector4::DotProduct3(TVector4::VEC_POSY, rUp) == 1.0f)
                vDirection = pEntity->GetPosition() - GetPosition();
            else
                vDirection.Set(rUp.x, rUp.y, rUp.z, 1.0f);
            vDirection.Normalise();
            AAttackMessage oHit(0, pEntity->GetPosition(), m_iDamage, m_iRecoil, vDirection, 0);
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

void APropStamper::SetBBox(TVector4 a_vHalfSize)
{
    AProp::SetBBox(a_vHalfSize);
    m_fUnk68 = a_vHalfSize.Magnitude();
    GetCollisionObject()->SetHalfSize(a_vHalfSize);
    GetCollisionObject()->m_iUnk8C = -0xb1;
}

void APropStamper::SetPosition(const TVector4 &a_rcPosition)
{
    AProp::SetPosition(a_rcPosition);
    GetCollisionObject()->SetCenter(GetBasePosition());
}

TVector4 APropStamper::GetBasePosition()
{
    return ABaseEntity::GetBasePosition();
}

void APropStamper::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    AProp::SetMatrix(a_rcMatrix);
    if (GetCollisionObject()->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        GetCollisionObject()->SetMatrix(oMatrix);
    }
}

TFLOAT APropStamper::UnkStripped() { return -1.0f; }
