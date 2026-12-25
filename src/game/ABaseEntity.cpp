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

ABaseEntity *ABaseEntity::sm_EntityHash[1024] = { TNULL };

extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(ABaseEntity, TObject, 0x0, 16);

ABaseEntity::NameMap ABaseEntity::sm_oNameMap(&g_oGlobalAllocator);

ABaseEntity::ABaseEntity()
{
    m_iEntityState = -1;
    m_iEntityID = -1;
    m_oMatrix = TMatrix44::IDENTITY;
    m_oVec50 = TVector4::VEC_ZERO;
    m_iCollisionMask = -1;
    m_uiSearch = 0;
    m_fEntityRadius = 1.0f;
    m_fStateTime = 0.0f;
    m_pUnlockEvent = TNULL;
    m_pTypeData = TNULL;
    m_pGridItems = TNULL;
    m_pOctreeCube = TNULL;
    m_pFlags = AEntityFactory::ms_pSingleton->NewFlags(this);
    m_pFlags->m_uFlags = 0x8202;
}

ABaseEntity::~ABaseEntity()
{
    AEntityHash::ms_pSingleton->Remove(this);
    if (m_iEntityID >= 0)
        sm_EntityHash[m_iEntityID] = TNULL;
    DeleteLevelEvent();

    for (NameMap::Iterator it = sm_oNameMap.Begin(); it != sm_oNameMap.End(); ++it) {
        if (it->GetSecond() == m_iEntityID) {
            sm_oNameMap.DeleteNode(it.m_pNode);
            delete (T2GenericRedBlackTreeNode *)it.m_pNode;
        }
    }
}

void ABaseEntity::SetState(TINT a_iState)
{
    if (a_iState != m_iEntityState) {
        OnLeaveState(m_iEntityState);
        m_iEntityState = a_iState;
        m_fStateTime = 0.0f;
        OnEnterState((TINT16)a_iState);
    }
}

void ABaseEntity::Tick(TFLOAT a_fDeltaTime)
{
    m_fStateTime += a_fDeltaTime;
}

void ABaseEntity::Create()
{
    m_pFlags->m_uFlags |= AEntityFlags::FLAG_Created;
}

void ABaseEntity::Destroy()
{
}

void ABaseEntity::SetHash(TBOOL a_bOn)
{
    if (!a_bOn)
        AEntityHash::ms_pSingleton->Remove(this);
    else if (!IsFlagged(AEntityFlags::FLAG_Hashed))
        AEntityHash::ms_pSingleton->Add(this, 0);

    if (a_bOn)
        m_pFlags->m_uFlags |= AEntityFlags::FLAG_Hashed;
    else
        m_pFlags->m_uFlags &= ~AEntityFlags::FLAG_Hashed;
}

TBOOL ABaseEntity::HasStateTimedOut()
{
    return m_fStateTime >= GetStateComponent()->GetStateLength(m_iEntityState);
}

TBOOL ABaseEntity::HasPoseFinished()
{
    return m_fStateTime >= GetPoseController()->GetPoseLength(m_iEntityState);
}

void ABaseEntity::SetBBox(TVector4 a_oHalfSize)
{
    m_oVec50 = a_oHalfSize;
    m_fEntityRadius = a_oHalfSize.Magnitude();
}

TBOOL ABaseEntity::DoLevelEvent()
{
    if (m_pUnlockEvent) {
        AGameEventManager *pGame = AGameEventManager::ms_pSingleton;
        return pGame->DoEvent(*m_pUnlockEvent, pGame->IsInBaseCamp() || pGame->IsInBonusLevel()) != 0;
    }
    return TTRUE;
}

void ABaseEntity::DeleteLevelEvent()
{
    if (m_pUnlockEvent) {
        delete m_pUnlockEvent;
        m_pUnlockEvent = TNULL;
    }
}

void ABaseEntity::ProcessParams(AEntityParams *a_pProperties)
{
    const TCHAR *szName;
    if (a_pProperties->GetValue(&szName, "IDName")) {
        TString8 sName(szName);
        if (sName.Length() > 0)
            sm_oNameMap.Insert(sName, m_iEntityID);

        const TCHAR *szEvent;
        a_pProperties->GetValue(&szEvent, "EventName");
        if (TStringManager::String8Length(szEvent)) {
            m_pUnlockEvent = new TString8(szEvent);
            AGameEventManager::ms_pSingleton->SetEventEntity(szEvent, this);
        }
    }
}
