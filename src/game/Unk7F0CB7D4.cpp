// Unit 0x7F0CB7D4-0x7F0CBD78: the entities another one is linked to
// (include/game/ATriggerUtil.h), and the free list of their nodes.
#include <new>
#include "game/ABaseEntity.h"
#include "game/AEntityParams.h"
#include "game/ATriggerUtil.h"
#include "toshi/TMemory.h"

// The free nodes.
T2SList<ATriggerUtilNode> lbl_801362A0;

void fn_7F0CB9D4() __asm__("fn_7F0CB9D4");
ATriggerUtilNode *fn_7F0CBA8C() __asm__("fn_7F0CBA8C");

ATriggerUtil::ATriggerUtil()
{
}

ATriggerUtil::~ATriggerUtil()
{
    while (!m_oList.IsEmpty())
        lbl_801362A0.PushBack(m_oList.PopBack());
}

void ATriggerUtil::ProcessParams(AEntityParams *a_pProperties)
{
    for (TINT i = 0; i < a_pProperties->m_iNumLinks; i++) {
        ATriggerUtilNode *pNode = fn_7F0CBA8C();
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

void fn_7F0CB9B4()
{
    fn_7F0CB9D4();
}

// Adds 0x80 free nodes.
void fn_7F0CB9D4()
{
    for (TINT i = 0; i < 0x80; i++)
        lbl_801362A0.PushBack(new ATriggerUtilNode);
}

void fn_7F0CBA3C()
{
    while (!lbl_801362A0.IsEmpty())
        delete static_cast<ATriggerUtilNode *>(lbl_801362A0.PopBack());
}

ATriggerUtilNode *fn_7F0CBA8C()
{
    if (lbl_801362A0.IsEmpty())
        fn_7F0CB9D4();
    return static_cast<ATriggerUtilNode *>(lbl_801362A0.PopBack());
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

void ATriggerUtil::Unk7F0CBC24(ABaseEntity *a_pEntity)
{
    List::Iterator it = m_oList.Begin();
    List::Iterator itEnd = m_oList.End();
    while (it != itEnd) {
        if (it->m_pEntity) {
            AEntityIOPacket oPacket;
            oPacket.m_iUnk0 = 10;
            oPacket.m_pUnk4 = TNULL;
            it->m_pEntity->HandleEntityIO(a_pEntity, oPacket);
        }
        it++;
    }
}

inline TBOOL ATriggerUtil::GetMessageToSend() { return TTRUE; }
