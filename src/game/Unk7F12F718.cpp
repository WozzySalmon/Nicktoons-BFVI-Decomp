// Unit 0x7F12F718-0x7F12FE58: APropLever, a lever that a character pulls.
#include <new>
#include "game/AEntityIOPacket.h"
#include "game/AEntityModelComponent.h"
#include "game/AModelInstance.h"
#include "game/AProp.h"
#include "game/AEntityParams.h"
#include "game/TUnk80135250.h"
#include "toshi/TModelAnimInterface.h"

class APropLever : public AProp {
    TDECLARE_CLASS();

public:
    APropLever() __asm__("fn_7F12F788");
    virtual ~APropLever();

    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F12F8F8");
    virtual void ProcessParams(AEntityParams *a_pProperties) __asm__("fn_7F12F82C");
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket);
    virtual TINT Unk7F0C2990() __asm__("fn_7F12FDF0");
    virtual TINT Unk7F0C2998() __asm__("fn_7F12FDF8");
    virtual TFLOAT Unk7F0C29A0() __asm__("fn_7F12FCDC");

    void Pull() __asm__("fn_7F12F9BC");
    // Whether it can be aimed at.
    void SetTargetable(TBOOL a_bTargetable) __asm__("fn_7F12FCEC");
    // Removed by the linker; their 0.0f and -1.0f are left.
    TFLOAT UnkStripped0() TSTRIPPED;
    TFLOAT UnkStripped() TSTRIPPED;

    // Its type's data.
    struct Data {
        TINT m_iUnk0;
        TFLOAT m_fUnk4;     // 0x4
        TFLOAT m_fDistance; // 0x8: how far from it the character stands
    };

    // Where the character has to go, and the way to look (packet 19).
    struct PullPlace {
        TVector4 m_avUnk[2];
    };

    TBOOL m_bTriggerOnce;      // 0x140
    TINT m_iPulls;             // 0x144
    TINT16 m_iIdleAnim;        // 0x148
    TINT16 m_iPullAnim;        // 0x14A
    TBOOL m_bPulling;          // 0x14C
    TBOOL m_bUnk150;           // 0x150: set by packets 8 and 9
    TUnk7F07A63C *m_pTarget;   // 0x154
};

TClass *APropLever::GetClass() const { return &ms_oClass; }
TObject *APropLever::CreateTObject() { return (TObject *)new APropLever(); }
TObject *APropLever::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropLever(); }
void APropLever::InitialiseClass() {}
void APropLever::DeinitialiseClass() {}
TClass APropLever::ms_oClass("APropLever", &AProp::ms_oClass, APropLever::CreateTObject, APropLever::CreateTObjectInPlace,
                       APropLever::InitialiseClass, APropLever::DeinitialiseClass, 0x0,
                       sizeof(APropLever), 16);

APropLever::APropLever()
    : m_bTriggerOnce(TFALSE), m_iPulls(0), m_iIdleAnim(-1), m_iPullAnim(-1), m_bPulling(TFALSE), m_bUnk150(TFALSE), m_pTarget(TNULL)
{
}

APropLever::~APropLever() {}

TFLOAT APropLever::UnkStripped0() { return 0.0f; }

void APropLever::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->Unk7F0C8EF8(&m_bTriggerOnce, "TriggerOnce");
    m_iIdleAnim = GetModelComponent()->m_pModelInstance->m_pUnk48->Unk7F028700("ANIM_Lever_IDLE");
    m_iPullAnim = GetModelComponent()->m_pModelInstance->m_pUnk48->Unk7F028700("ANIM_Lever_PULL");
    Unk7F0CB134(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
}

void APropLever::Tick(TFLOAT a_fDeltaTime)
{
    AProp::Tick(a_fDeltaTime);
    if (m_bPulling == TTRUE && Unk7F0CB23C(m_iPullAnim)) {
        m_bPulling = TFALSE;
        Unk7F0CB134(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
    }
    SetTargetable((GetFlags() & 0xE00) == 0x800 && !m_bPulling && (!m_bTriggerOnce || !m_iPulls));
}

void APropLever::Pull()
{
    Unk7F0CBAC4(this);
    m_bPulling = TTRUE;
    Unk7F0CB134(m_iPullAnim, 0.0f, 0.15f, 1.0f, 1.0f);
}

void APropLever::HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rPacket)
{
    switch (a_rPacket.m_iUnk0) {
    case 1:
        if (!m_bPulling) {
            m_iPulls++;
            if (!m_bUnk150 && HasUnlockEvent())
                Unk7F0C22DC();
            else
                Pull();
        }
        break;
    case 2:
        if (!m_bPulling && (!m_bTriggerOnce || !m_iPulls)) {
            PullPlace oPlace;
            oPlace.m_avUnk[1] = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
            oPlace.m_avUnk[0] = GetPosition() - oPlace.m_avUnk[1] * ((Data *)GetTypeData())->m_fDistance;
            AEntityIOPacket oPacket;
            oPacket.m_iUnk0 = 0x13;
            oPacket.m_pUnk4 = &oPlace;
            a_pCaller->HandleEntityIO(this, oPacket);
        }
        break;
    case 9:
        if (m_bUnk150)
            break;
        // fall through
    case 8:
        Pull();
        m_bUnk150 = TTRUE;
        break;
    case 10:
        if (m_bPulling == TTRUE) {
            m_bPulling = TFALSE;
            Unk7F0CB134(m_iIdleAnim, 0.0f, 0.15f, 1.0f, 1.0f);
        } else if (m_bUnk150) {
            m_bUnk150 = TFALSE;
            Unk7F0CBC24(this);
        }
        break;
    }
}

TFLOAT APropLever::Unk7F0C29A0() { return ((Data *)GetTypeData())->m_fUnk4; }

void APropLever::SetTargetable(TBOOL a_bTargetable)
{
    if (a_bTargetable) {
        if (m_pTarget == TNULL) {
            m_pTarget = lbl_80135250->Unk7F07A63C(0);
            m_pTarget->m_pOwner = this;
        }
    } else {
        if (m_pTarget != TNULL) {
            lbl_80135250->Unk7F07A6D0(m_pTarget);
            m_pTarget = TNULL;
        }
    }
}

TFLOAT APropLever::UnkStripped() { return -1.0f; }

inline TINT APropLever::Unk7F0C2990() { return 1; }
inline TINT APropLever::Unk7F0C2998() { return 1; }
