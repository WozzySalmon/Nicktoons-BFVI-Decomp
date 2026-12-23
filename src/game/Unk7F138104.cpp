// Unit 0x7F138104-0x7F138700: APropCoconukeTree, a tree that throws coconukes.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TObject.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
#include "toshi/TRandom.h"
#include "toshi/TSingleton.h"
#include "toshi/TModelInstance.h"
#include "game/ARandom.h"
#include "toshi/TSkeleton.h"
#include "game/AEntityIOPacket.h"
#include "game/APropCoconuke.h"
#include "game/TUnk7F069E78.h"

extern ARandom *lbl_801350B8;

class APropCoconukeTree : public AProp {
    TDECLARE_CLASS();

public:
    APropCoconukeTree();
    virtual ~APropCoconukeTree();

    virtual void Unk7F0C23A4(TUnk7F069E78 *a_pProperties);
    virtual void Unk7F0C27F4();
    virtual void Unk7F0CC0A4(TFLOAT a_fDeltaTime);
    virtual void HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket);
    virtual TBOOL Unk7F0C29AC() { return TTRUE; }
    virtual TBOOL Unk7F1386A0() { return TTRUE; }

    void Unk7F138374();
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left

    TINT m_iAnimInteract;       // 0x140
    TFLOAT m_fAttackTimeout;    // 0x144
    TFLOAT m_fTimeLeft;         // 0x148
    TINT m_iCocoNode;           // 0x14C
    APropCoconuke *m_pCoconuke; // 0x150
    TUINT8 m_aUnk154[0x160 - 0x154];
};

TINT fn_7F0159FC(TINT a_iSound, const TVector4 &a_rcPosition, TINT a_iUnk, TFLOAT a_fUnk)
    __asm__("fn_7F0159FC");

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
    m_pUnk70->m_Values[0] |= 0x40;
}

APropCoconukeTree::~APropCoconukeTree() {}

void APropCoconukeTree::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    AProp::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C8E44(&m_fAttackTimeout, "AttackTimeout");
}

void APropCoconukeTree::Unk7F0C27F4()
{
    AProp::Unk7F0C27F4();
    m_pCoconuke = (APropCoconuke *)TUnk7F0CB7D4::Unk7F0CB934(0);
    m_iAnimInteract = Unk7F0CB0E4("anim_interact");
    m_iCocoNode = Unk7F0CC3F0()->m_pAnimation->GetNode("cocolocator");
}

void APropCoconukeTree::Unk7F0CC0A4(TFLOAT a_fDeltaTime)
{
    if (!(m_fTimeLeft <= 0.0f))
        m_fTimeLeft -= a_fDeltaTime;
    AProp::Unk7F0CC0A4(a_fDeltaTime);
}

void APropCoconukeTree::HandleEntityIO(ABaseEntity *a_pEntity, const AEntityIOPacket &a_rPacket)
{
    if (m_fTimeLeft > 0.0f)
        return;
    if (a_rPacket.m_iUnk0 == 5 || a_rPacket.m_iUnk0 == 7 || a_rPacket.m_iUnk0 == 1)
        Unk7F138374();
}

void APropCoconukeTree::Unk7F138374()
{
    m_fTimeLeft = m_fAttackTimeout;
    Unk7F0CB134(m_iAnimInteract, 0.0f, 0.15f, 1.0f, 1.0f);
    if (m_pCoconuke->m_bActive)
        return;

    TMatrix44 oMatrix;
    Unk7F0CC3F0()->m_pAnimation->GetBoneMatrix(m_iCocoNode, &oMatrix);
    TVector4 vPos = oMatrix.GetTranslation();
    TFLOAT fRandX = lbl_801350B8->m_oRandom.GetFloat();
    TFLOAT fRandY = lbl_801350B8->m_oRandom.GetFloat() * 2.0f - 1.0f;
    TVector4 vDir = oMatrix.AsBasisVector4(BASISVECTOR_RIGHT) * fRandX;
    TVector4 vDirY = oMatrix.AsBasisVector4(BASISVECTOR_UP) * fRandY;
    vDir.Add(vDirY);
    vDir.NormaliseXZ();
    vDir *= 2.0f;
    m_pCoconuke->Unk7F138EA0(vPos, vDir, m_oTransform.GetTranslation().y);
    fn_7F0159FC(0x3a, vPos, -1, -1.0f);
}

TFLOAT APropCoconukeTree::UnkStripped() { return -1.0f; }
