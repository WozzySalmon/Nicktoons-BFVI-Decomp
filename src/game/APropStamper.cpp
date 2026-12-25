// Unit 0x7F126C48-0x7F127630: APropStamper, a block that comes down every few seconds and hits what is under it.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AEntityIOPacket.h"
#include "game/AProp.h"
#include "game/AEntityParams.h"
#include "game/ACollisionObject.h"
#include "game/AAttackMessage.h"
#include "game/AEntityHash.h"

class APropStamper : public AProp {
    TDECLARE_CLASS();

public:
    // m_eState
    enum {
        STATE_Stamping = 0,
        STATE_Waiting = 1,
        STATE_Off = 2,
    };

    APropStamper();
    virtual ~APropStamper();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void SetPosition(const TVector4 &a_rcPosition);
    virtual void SetMatrix(const TMatrix44 &a_rcMatrix);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual void SetBBox(TVector4 a_vHalfSize);
    virtual TVector4 GetBasePosition();

    // Hits the characters in its box.
    void Stamp();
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
    a_pProperties->GetValue(&m_fInitDelay, "InitDelay");
    a_pProperties->GetValue(&m_fGapDelay, "GapDelay");
    a_pProperties->GetValue(&m_iDamage, "Damage");
    a_pProperties->GetValue(&m_iRecoil, "Recoil");
    a_pProperties->GetBoolValue(&m_bStampOnce, "StampOnce");
    m_iStampAnim = CreateManualAnimation("anim_stamp");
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
            AddManualAnimation(m_iStampAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        }
        break;
    case STATE_Stamping:
        if ((GetFlags() & 0xE00) == 0x800)
            Stamp();
        if (IsManualAnimationFinished(m_iStampAnim)) {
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
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->Query(GetPosition(), GetHalfSize().Magnitude(), &uiCount, TNULL,
                                                                            TFALSE, 500, 0, TTRUE);
    for (TUINT i = 0; i < uiCount; i++) {
        ABaseEntity *pEntity = TUnk7F0C4B38ResultAt(pResults, i).m_pEntity;
        if (pEntity->GetCollisionObject() && ((pEntity->GetFlags() & 0x10) || pEntity->IsFlagged(0x20)) &&
            GetCollisionObject()->CollideAABB(pEntity->GetCollisionObject()->m_vCenter, pEntity->GetCollisionObject()->GetHalfSize(), 1, TNULL) == TTRUE) {
            TVector4 vDirection;
            const TVector4 &rUp = GetTransform().AsBasisVector4(BASISVECTOR_UP);
            if (TVector4::DotProduct3(TVector4::VEC_POSY, rUp) == 1.0f)
                vDirection = pEntity->GetPosition() - GetPosition();
            else
                vDirection.Set(rUp.x, rUp.y, rUp.z, 1.0f);
            vDirection.Normalise();
            AAttackMessage oHit(0, pEntity->GetPosition(), m_iDamage, m_iRecoil, vDirection, 0);
            AEntityIOPacket oPacket;
            oPacket.m_iMessage = 7;
            oPacket.m_pData = &oHit;
            pEntity->HandleEntityIO(this, oPacket);
        }
    }
}

void APropStamper::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket)
{
    if (a_rcPacket.m_iMessage == 1) {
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
    } else if (a_rcPacket.m_iMessage == 11) {
        m_eState = STATE_Off;
    }
}

void APropStamper::Unk7F127220() {}

void APropStamper::SetBBox(TVector4 a_vHalfSize)
{
    AProp::SetBBox(a_vHalfSize);
    m_fEntityRadius = a_vHalfSize.Magnitude();
    GetCollisionObject()->SetHalfSize(a_vHalfSize);
    GetCollisionObject()->m_iGroups = -0xb1;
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
