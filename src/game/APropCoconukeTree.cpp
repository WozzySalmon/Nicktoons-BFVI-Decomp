// Unit 0x7F138104-0x7F138700: APropCoconukeTree, a tree that throws coconukes.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "toshi/TSkeleton.h"
#include "game/AEntityIOPacket.h"
#include "game/APropCoconuke.h"
#include "game/AEntityParams.h"


class APropCoconukeTree : public AProp {
    TDECLARE_CLASS();

public:
    APropCoconukeTree();
    virtual ~APropCoconukeTree();

    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void PostCreate();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL IsTargetable() { return TTRUE; }
    virtual TBOOL Unk7F1386A0() { return TTRUE; }

    void DropCoconuke();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iAnimInteract;       // 0x140
    TFLOAT m_fAttackTimeout;    // 0x144
    TFLOAT m_fTimeLeft;         // 0x148
    TINT m_iCocoNode;           // 0x14C
    APropCoconuke *m_pCoconuke; // 0x150
    TUINT8 m_aUnk154[0x160 - 0x154];
};

TINT PlaySoundAtPosition(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iTrack, TFLOAT a_fDistanceSq) __asm__("PlaySoundAtPosition__FiRC8TVector4if");

TClass *APropCoconukeTree::GetClass() const { return &ms_oClass; }
TObject *APropCoconukeTree::CreateTObject() { return (TObject *)new APropCoconukeTree(); }
TObject *APropCoconukeTree::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) APropCoconukeTree(); }
void APropCoconukeTree::InitialiseClass() {}
void APropCoconukeTree::DeinitialiseClass() {}
TClass APropCoconukeTree::ms_oClass("APropCoconukeTree", &AProp::ms_oClass, APropCoconukeTree::CreateTObject, APropCoconukeTree::CreateTObjectInPlace,
                       APropCoconukeTree::InitialiseClass, APropCoconukeTree::DeinitialiseClass, 0x10000,
                       sizeof(APropCoconukeTree), 16);

APropCoconukeTree::APropCoconukeTree()
    : m_iAnimInteract(-1), m_fAttackTimeout(0.0f), m_fTimeLeft(0.0f), m_pCoconuke(TNULL)
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Boss;
}

APropCoconukeTree::~APropCoconukeTree() {}

void APropCoconukeTree::ProcessParams(AEntityParams *a_pProperties)
{
    AProp::ProcessParams(a_pProperties);
    a_pProperties->GetValue(&m_fAttackTimeout, "AttackTimeout");
}

void APropCoconukeTree::PostCreate()
{
    AProp::PostCreate();
    m_pCoconuke = (APropCoconuke *)ATriggerUtil::GetEntityTarget(0);
    m_iAnimInteract = CreateManualAnimation("anim_interact");
    m_iCocoNode = GetModelComponent()->m_pModelInstance->GetNode("cocolocator");
}

void APropCoconukeTree::Tick(TFLOAT a_fDeltaTime)
{
    if (m_fTimeLeft > 0.0f)
        m_fTimeLeft -= a_fDeltaTime;
    AProp::Tick(a_fDeltaTime);
}

void APropCoconukeTree::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_fTimeLeft > 0.0f)
        return;
    if (a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_PlayerAttack || a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_PropAttack || a_rPacket.m_iMessage == AEntityIOPacket::MESSAGE_Trigger)
        DropCoconuke();
}

void APropCoconukeTree::DropCoconuke()
{
    m_fTimeLeft = m_fAttackTimeout;
    AddManualAnimation(m_iAnimInteract, 0.0f, 0.15f, 1.0f, 1.0f);
    if (m_pCoconuke->m_bActive)
        return;

    TMatrix44 oMatrix;
    GetModelComponent()->m_pModelInstance->GetBoneMatrix(m_iCocoNode, &oMatrix);
    TVector4 vPos = oMatrix.GetTranslation();
    TFLOAT fRandX = ARandom::GetSingleton()->m_oRandom.GetFloat();
    TFLOAT fRandY = ARandom::GetSingleton()->m_oRandom.GetFloat() * 2.0f - 1.0f;
    TVector4 vDir = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT) * fRandX;
    TVector4 vDirY = oMatrix.AsBasisVector4(BASISVECTOR_UP) * fRandY;
    vDir.Add(vDirY);
    vDir.NormaliseXZ();
    vDir *= 2.0f;
    m_pCoconuke->Drop(vPos, vDir, m_oMatrix.GetTranslation().y);
    PlaySoundAtPosition(0x3a, vPos, -1, -1.0f);
}

TFLOAT APropCoconukeTree::UnkStripped() { return -1.0f; }
