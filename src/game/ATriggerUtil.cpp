// Unit 0x7F0CB7D4-0x7F0CBD78: the entities another one is linked to
// (include/game/ATriggerUtil.h), and the free list of their nodes.
#include <new>
#include "game/ABaseEntity.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"
#include "toshi/TMemory.h"

// The free nodes.
T2SList<ATriggerUtilNode> g_oFreeTriggerNodes;

void AddFreeTriggerNodes();
ATriggerUtilNode *GetFreeTriggerNode();

ATriggerUtil::ATriggerUtil()
{
}

ATriggerUtil::~ATriggerUtil()
{
    while (!m_oList.IsEmpty())
        g_oFreeTriggerNodes.PushBack(m_oList.PopBack());
}

void ATriggerUtil::ProcessParams(AEntityParams *a_pProperties)
{
    for (TINT i = 0; i < a_pProperties->m_iNumLinks; i++) {
        ATriggerUtilNode *pNode = GetFreeTriggerNode();
        pNode->m_iID = a_pProperties->m_piLinks[i];
        m_oList.PushBack(pNode);
    }
}

void ATriggerUtil::PostCreate()
{
    for (List::Iterator it(m_oList.Begin()); it != List::Iterator(m_oList.End()); it++)
        it->m_pEntity = ABaseEntity::sm_EntityHash[it->m_iID];
}

ABaseEntity *ATriggerUtil::GetEntityTarget(TINT a_iIndex)
{
    if (m_oList.IsEmpty())
        return TNULL;
    List::Iterator it = m_oList.Begin();
    for (TINT i = 0; i < (TINT)m_oList.Size(); i++) {
        if (a_iIndex == i)
            return it->m_pEntity;
        it++;
    }
    return TNULL;
}

void InitialiseTriggerNodes()
{
    AddFreeTriggerNodes();
}

// Adds 0x80 free nodes.
void AddFreeTriggerNodes()
{
    for (TINT i = 0; i < 0x80; i++)
        g_oFreeTriggerNodes.PushBack(new ATriggerUtilNode);
}

void DestroyTriggerNodes()
{
    while (!g_oFreeTriggerNodes.IsEmpty())
        delete static_cast<ATriggerUtilNode *>(g_oFreeTriggerNodes.PopBack());
}

ATriggerUtilNode *GetFreeTriggerNode()
{
    if (g_oFreeTriggerNodes.IsEmpty())
        AddFreeTriggerNodes();
    return static_cast<ATriggerUtilNode *>(g_oFreeTriggerNodes.PopBack());
}

void ATriggerUtil::TriggerAllTargets(ABaseEntity *a_pEntity)
{
    List::Iterator it = m_oList.Begin();
    List::Iterator itEnd = m_oList.End();
    void *pData = TNULL;
    AEntityIOPacket oPacket(GetMessageToSend(), pData);
    for (; it != itEnd; it++) {
        if (it->m_pEntity)
            it->m_pEntity->HandleEntityIO(a_pEntity, oPacket);
    }
}

void ATriggerUtil::SendMessageToTargets(ABaseEntity *a_pEntity, TINT a_iType)
{
    List::Iterator it = m_oList.Begin();
    List::Iterator itEnd = m_oList.End();
    void *pData = TNULL;
    AEntityIOPacket oPacket(a_iType, pData);
    for (; it != itEnd; it++) {
        if (it->m_pEntity)
            it->m_pEntity->HandleEntityIO(a_pEntity, oPacket);
    }
}

void ATriggerUtil::SendReset(ABaseEntity *a_pEntity)
{
    List::Iterator it = m_oList.Begin();
    List::Iterator itEnd = m_oList.End();
    while (it != itEnd) {
        if (it->m_pEntity) {
            AEntityIOPacket oPacket;
            oPacket.m_iMessage = AEntityIOPacket::MESSAGE_Reset;
            oPacket.m_pData = TNULL;
            it->m_pEntity->HandleEntityIO(a_pEntity, oPacket);
        }
        it++;
    }
}

inline TBOOL ATriggerUtil::GetMessageToSend() { return TTRUE; }
