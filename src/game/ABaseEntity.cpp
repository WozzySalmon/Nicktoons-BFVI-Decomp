// Unit 0x7F0C1DC4-0x7F0C2A84: ABaseEntity, the base class of everything that
// stands in a level.
#include <new>
#include "game/ABaseEntity.h"
#include "game/AEntityComponents.h"
#include "game/GameWorld.h"
#include "game/AEntityParams.h"
#include "game/AGameEventManager.h"
#include "game/AEntityHash.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"

extern T2GlobalAllocator lbl_80136388;
extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

TDEFINE_CLASS(ABaseEntity, TObject, 0x0, 16);

ABaseEntity::NameMap ABaseEntity::sm_oNameMap(&lbl_80136388);

ABaseEntity::ABaseEntity()
{
    m_iUnk0C = -1;
    m_iUnk0E = -1;
    m_oMatrix = TMatrix44::IDENTITY;
    m_oVec50 = TVector4::VEC_ZERO;
    m_iUnk60 = -1;
    m_uiSearch = 0;
    m_fUnk68 = 1.0f;
    m_fUnk6C = 0.0f;
    m_pUnk74 = TNULL;
    m_pUnk78 = TNULL;
    m_pGridItems = TNULL;
    m_pOctreeCube = TNULL;
    m_pFlags = lbl_8013552C->NewFlags(this);
    m_pFlags->m_uFlags = 0x8202;
}

ABaseEntity::~ABaseEntity()
{
    lbl_80135530->Remove(this);
    if (m_iUnk0E >= 0)
        sm_EntityHash[m_iUnk0E] = TNULL;
    DeleteLevelEvent();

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
        OnLeaveState(m_iUnk0C);
        m_iUnk0C = a_iState;
        m_fUnk6C = 0.0f;
        OnEnterState((TINT16)a_iState);
    }
}

void ABaseEntity::Tick(TFLOAT a_fDeltaTime)
{
    m_fUnk6C += a_fDeltaTime;
}

void ABaseEntity::Create()
{
    m_pFlags->m_uFlags |= 0x1;
}

void ABaseEntity::Destroy()
{
}

void ABaseEntity::SetHash(TBOOL a_bUnk)
{
    if (!a_bUnk)
        lbl_80135530->Remove(this);
    else if (!IsFlagged(0x2))
        lbl_80135530->Add(this, 0);

    if (a_bUnk)
        m_pFlags->m_uFlags |= 0x2;
    else
        m_pFlags->m_uFlags &= ~0x2;
}

TBOOL ABaseEntity::HasStateTimedOut()
{
    return m_fUnk6C >= GetStateComponent()->GetStateLength(m_iUnk0C);
}

TBOOL ABaseEntity::HasPoseFinished()
{
    return m_fUnk6C >= GetPoseController()->GetPoseLength(m_iUnk0C);
}

void ABaseEntity::SetBBox(TVector4 a_oHalfSize)
{
    m_oVec50 = a_oHalfSize;
    m_fUnk68 = a_oHalfSize.Magnitude();
}

TBOOL ABaseEntity::DoLevelEvent()
{
    if (m_pUnk74) {
        AGameEventManager *pUnk = lbl_801352C8;
        return pUnk->DoEvent(*m_pUnk74, pUnk->IsInBaseCamp() || pUnk->IsInBonusLevel()) != 0;
    }
    return TTRUE;
}

void ABaseEntity::DeleteLevelEvent()
{
    if (m_pUnk74) {
        delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
}

void ABaseEntity::ProcessParams(AEntityParams *a_pProperties)
{
    const TCHAR *szName;
    if (a_pProperties->GetValue(&szName, "IDName")) {
        TString8 sName(szName);
        if (sName.Length() > 0)
            sm_oNameMap.Insert(sName, m_iUnk0E);

        const TCHAR *szEvent;
        a_pProperties->GetValue(&szEvent, "EventName");
        if (TStringManager::String8Length(szEvent)) {
            m_pUnk74 = new TString8(szEvent);
            lbl_801352C8->SetEventEntity(szEvent, this);
        }
    }
}
