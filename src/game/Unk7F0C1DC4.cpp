// Unit 0x7F0C1DC4-0x7F0C2A84: ABaseEntity, the base class of everything that
// stands in a level.
#include <new>
#include "game/ABaseEntity.h"
#include "game/GameWorld.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F086C1C.h"
#include "game/TUnk80135530.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

extern T2GlobalAllocator lbl_80136388;
extern TUnk7F086C1C *lbl_801352C8 __asm__("lbl_801352C8");

TFLOAT Unk7F162694(void *a_pObj, TINT a_iState) __asm__("fn_7F162694");
TFLOAT Unk7F162534(void *a_pObj, TINT a_iState) __asm__("fn_7F162534");

TDEFINE_CLASS(ABaseEntity, TObject, 0x0, 16);

ABaseEntity::NameMap ABaseEntity::sm_oNameMap(&lbl_80136388);

ABaseEntity::ABaseEntity()
{
    m_iUnk0C = -1;
    m_iUnk0E = -1;
    m_oMatrix = TMatrix44::IDENTITY;
    m_oVec50 = TVector4::VEC_ZERO;
    m_iUnk60 = -1;
    m_iUnk64 = 0;
    m_fUnk68 = 1.0f;
    m_fUnk6C = 0.0f;
    m_pUnk74 = TNULL;
    m_pUnk78 = TNULL;
    m_pUnk7C = TNULL;
    m_iUnk80 = 0;
    m_pFlags = lbl_8013552C->NewFlags(this);
    m_pFlags->m_uFlags = 0x8202;
}

ABaseEntity::~ABaseEntity()
{
    lbl_80135530->Unk7F0C6964(this);
    if (m_iUnk0E >= 0)
        sm_EntityHash[m_iUnk0E] = TNULL;
    Unk7F0C2360();

    for (NameMap::Iterator it = sm_oNameMap.Begin(); it != sm_oNameMap.End(); ++it) {
        if (it->GetSecond() == m_iUnk0E) {
            sm_oNameMap.DeleteNode(it.m_pNode);
            delete (T2GenericRedBlackTreeNode *)it.m_pNode;
        }
    }
}

void ABaseEntity::SetState(TINT a_iState)
{
    if (a_iState != m_iUnk0C) {
        Unk7F0C29BC(m_iUnk0C);
        m_iUnk0C = a_iState;
        m_fUnk6C = 0.0f;
        Unk7F0C29C0((TINT16)a_iState);
    }
}

void ABaseEntity::Unk7F0C210C(TFLOAT a_fDeltaTime)
{
    m_fUnk6C += a_fDeltaTime;
}

void ABaseEntity::Unk7F0C211C()
{
    m_pFlags->m_uFlags |= 0x1;
}

void ABaseEntity::Unk7F0C2130()
{
}

void ABaseEntity::Unk7F0C2134(TBOOL a_bUnk)
{
    if (!a_bUnk)
        lbl_80135530->Unk7F0C6964(this);
    else if (!IsFlagged(0x2))
        lbl_80135530->Unk7F0C6A88(this, 0);

    if (a_bUnk)
        m_pFlags->m_uFlags |= 0x2;
    else
        m_pFlags->m_uFlags &= ~0x2;
}

TBOOL ABaseEntity::Unk7F0C21CC()
{
    return m_fUnk6C >= Unk7F162694((void *)Unk7F0C2930(), m_iUnk0C);
}

TBOOL ABaseEntity::Unk7F0C2228()
{
    return m_fUnk6C >= Unk7F162534((void *)Unk7F0C2920(), m_iUnk0C);
}

void ABaseEntity::Unk7F0EE484(TVector4 a_oHalfSize)
{
    m_oVec50 = a_oHalfSize;
    m_fUnk68 = a_oHalfSize.Magnitude();
}

TBOOL ABaseEntity::Unk7F0C22DC()
{
    if (m_pUnk74) {
        TUnk7F086C1C *pUnk = lbl_801352C8;
        return pUnk->Unk7F0894AC(*m_pUnk74, pUnk->Unk7F089E9C() || pUnk->Unk7F08A040()) != 0;
    }
    return TTRUE;
}

void ABaseEntity::Unk7F0C2360()
{
    if (m_pUnk74) {
        delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
}

void ABaseEntity::Unk7F0C23A4(TUnk7F069E78 *a_pProperties)
{
    const TCHAR *szName;
    if (a_pProperties->Unk7F0C910C(&szName, "IDName")) {
        TString8 sName(szName);
        if (sName.Length() > 0)
            sm_oNameMap.Insert(sName, m_iUnk0E);

        const TCHAR *szEvent;
        a_pProperties->Unk7F0C910C(&szEvent, "EventName");
        if (TStringManager::String8Length(szEvent)) {
            m_pUnk74 = new TString8(szEvent);
            lbl_801352C8->Unk7F0883C0(szEvent, this);
        }
    }
}

inline void ABaseEntity::Unk7F0C27F0(TINT a_iLOD) {}
inline void ABaseEntity::Unk7F0C27F4() {}
inline void ABaseEntity::Unk7F0C27F8() {}
inline TFLOAT ABaseEntity::Unk7F0C27FC() { return 1.0f; }

inline void ABaseEntity::Unk7F0C2808(TBOOL a_bValue)
{
    if (a_bValue)
        m_pFlags->m_uFlags |= 0x4;
    else
        m_pFlags->m_uFlags &= ~0x4;
}

inline void ABaseEntity::Unk7F0EE530(const TVector4 &a_rcPosition)
{
    (TVector4 &)m_oMatrix.m_f41 = a_rcPosition;
    m_pFlags->m_uFlags |= 0x8000;
}

inline void ABaseEntity::Unk7F0C2870(const TVector4 &a_rcFacing)
{
    m_oMatrix.LookAtDirection(a_rcFacing, TVector4::VEC_NEGY);
}

inline void ABaseEntity::Unk7F0EE29C(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix = a_rcMatrix;
    m_pFlags->m_uFlags |= 0x8000;
}

inline TINT ABaseEntity::Unk7F0C2918() { return 0; }
inline TINT ABaseEntity::Unk7F0C2920() { return 0; }
inline APathfindingComponent *ABaseEntity::Unk7F0C2928() { return TNULL; }
inline TINT ABaseEntity::Unk7F0C2930() { return 0; }
inline void ABaseEntity::Unk7F0EE25C(void *a_pCaller, TUnkEvent *a_pEvent) {}
inline TVector4 ABaseEntity::Unk7F0C293C() { return TVector4::VEC_ZERO; }
inline void ABaseEntity::Unk7F0C296C() {}
inline void ABaseEntity::Unk7F0C2970() {}
inline TUnk7F082750 *ABaseEntity::Unk7F0EE788() { return TNULL; }
inline TFLOAT ABaseEntity::Unk7F0C297C() { return 0.3f; }
inline TINT ABaseEntity::Unk7F0C2988() { return 0; }
inline TINT ABaseEntity::Unk7F0C2990() { return 0; }
inline TINT ABaseEntity::Unk7F0C2998() { return 1; }
inline TFLOAT ABaseEntity::Unk7F0C29A0() { return 2.5f; }
inline TINT ABaseEntity::Unk7F0C29AC() { return 0; }
inline TINT ABaseEntity::Unk7F0C29B4() { return 1; }
inline void ABaseEntity::Unk7F0C29BC(TINT a_iState) {}
inline void ABaseEntity::Unk7F0C29C0(TINT a_iState) {}

inline TVector4 ABaseEntity::Unk7F0EE668()
{
    TVector4 vPosition = GetPosition();
    vPosition.y -= m_oVec50.y;
    return vPosition;
}
