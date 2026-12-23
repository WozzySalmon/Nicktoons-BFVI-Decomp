// Unit 0x7F0CA934-0x7F0CB4CC: AProp, the base of the level's props.
#include <new>
#include "game/AModelInstance.h"
#include "game/AProp.h"
#include "game/TModelSub44.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F081F48.h"
#include "game/TUnk7F082750.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TSkeleton.h"

TDEFINE_CLASS_NORUNTIME(AProp, AVisibleEntity, 0x0, 1);

AProp::AProp()
    : m_iUnk134(-1), m_pUnk138(TNULL), m_iUnk13c(0)
{
}

AProp::~AProp()
{
    if (m_pUnk138) {
        delete m_pUnk138->m_pUnk84;
        delete m_pUnk138;
    }
}

void AProp::Unk7F0C211C()
{
    ABaseEntity::Unk7F0C211C();
}

void AProp::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    ABaseEntity::Unk7F0C23A4(a_pProperties);
    TUnk7F0CB7D4::Unk7F0C23A4(a_pProperties);
    a_pProperties->Unk7F0C91C0(&m_szMesh, "Mesh");
    Unk7F0CBFA4();
    Unk7F0CC058();
    m_szMesh = TNULL;
    Unk7F0CAB64();
}

void AProp::Unk7F0C27F4()
{
    TUnk7F0CB7D4::Unk7F0C27F4();
}

void AProp::Unk7F0CAB14(const TCHAR *a_szMesh)
{
    if (m_iUnk13c == 0) {
        m_szMesh = a_szMesh;
        Unk7F0CBFA4();
        m_szMesh = TNULL;
        Unk7F0CAB64();
        m_iUnk13c = 1;
    }
}

void AProp::Unk7F0CAB64()
{
    if (!Unk7F0C2974()) {
        m_pUnk138 = new TUnk7F082750(this, 1, -1);
        TUnk7F081788 *pMeshes = Unk7F0C2918()->m_pModelInstance->m_pUnk44->m_pUnk2C;
        if (pMeshes) {
            TUnk7F081F48 *pInstance = new TUnk7F081F48();
            pInstance->Init(pMeshes, Unk7F0C2918()->m_pModelInstance->m_pUnk4C);
            Unk7F0C2974()->m_pUnk84 = pInstance;
        } else {
            Unk7F0C2974()->SetHalfSize(m_oVec50);
        }
        m_pUnk138->m_uiFlags80 |= TUnk7F082750::FLAG_ORIENTED;
    }
    m_iUnk60 = 0x200;
}

void AProp::Unk7F0C2284(TVector4 a_oHalfSize)
{
    ABaseEntity::Unk7F0C2284(a_oHalfSize);
    m_fUnk68 = a_oHalfSize.Magnitude();
    m_pUnk138->SetHalfSize(a_oHalfSize);
    m_pUnk138->m_iUnk8C = -0xb1;
}

void AProp::Unk7F0C2838(const TVector4 &a_rcPosition)
{
    ABaseEntity::Unk7F0C2838(a_rcPosition);
    TVector4 vUp;
    vUp.Set(m_oMatrix.AsBasisVector3(BASISVECTOR_UP) * Unk7F0C2974()->m_vHalfSize.y);
    m_pUnk138->SetCenter(a_rcPosition - vUp);
}

TVector4 AProp::Unk7F0C29C4()
{
    if (m_pUnk138)
        return m_pUnk138->m_vCenter;
    return ABaseEntity::Unk7F0C29C4();
}

void AProp::Unk7F0C289C(const TMatrix44 &a_rcMatrix)
{
    ABaseEntity::Unk7F0C289C(a_rcMatrix);
    if (m_pUnk138->IsOriented()) {
        TMatrix44 oMatrix = a_rcMatrix;
        oMatrix.ClearTranslation();
        m_pUnk138->SetMatrix(oMatrix);
    }
}

void AProp::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    AVisibleEntity::Unk7F0C210C(a_fDeltaTime);
}

TINT AProp::Unk7F0CB0E4(const TCHAR *a_szName)
{
    return Unk7F0C2918()->m_pModelInstance->m_pUnk48->Unk7F028700(a_szName);
}

TAnimation *AProp::Unk7F0CB134(TINT a_iAnim, TFLOAT a_fStart, TFLOAT a_fTime, TFLOAT a_fBlendIn, TFLOAT a_fUnk)
{
    TModelAnimInterface *pInterface = Unk7F0C2918()->m_pModelInstance->m_pUnk48;
    pInterface->Unk7F02885C(0.15f);
    TAnimation *pAnimation = pInterface->Unk7F028614(a_iAnim, a_fTime, a_fBlendIn, a_fUnk);
    if (!pAnimation)
        return TNULL;
    if (a_fStart == -1.0f)
        pAnimation->SetTime(pAnimation->GetSequencePtr()->GetDuration());
    else
        pAnimation->SetTime(a_fStart);
    pAnimation->m_eState = TAnimation::STATE_BLENDING_IN;
    m_iUnk134 = a_iAnim;
    return pAnimation;
}

TBOOL AProp::Unk7F0CB23C(TINT a_iAnim)
{
    TModelAnimInterface *pInterface = Unk7F0C2918()->m_pModelInstance->m_pUnk48;
    TAnimation *pAnimation = pInterface->Unk7F0286CC(a_iAnim);
    if (pAnimation && !(pAnimation->m_fTotalTime < pAnimation->GetDuration())) {
        pInterface->Unk7F028674(a_iAnim, 0.15f);
        return TTRUE;
    }
    return TFALSE;
}

void AProp::Unk7F0CB2E0()
{
    Unk7F0C2918()->m_pModelInstance->m_pUnk48->Unk7F02885C(0.15f);
}

TAnimation *AProp::Unk7F0CB328()
{
    TAnimation *pAnimation = Unk7F0C2918()->m_pModelInstance->m_pUnk48->Unk7F0286CC(m_iUnk134);
    if (pAnimation && !(pAnimation->m_fTotalTime <= 0.0f) && pAnimation->m_fTotalTime < pAnimation->GetSequencePtr()->GetDuration())
        return pAnimation;
    return TNULL;
}

// Left out by the original linker; only its constant is left.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}

inline TUnk7F082750 *AProp::Unk7F0C2974() { return m_pUnk138; }
inline const TCHAR *AProp::GetModelName() { return m_szMesh; }
inline TINT AProp::Unk7F0C29B4() { return 0; }
