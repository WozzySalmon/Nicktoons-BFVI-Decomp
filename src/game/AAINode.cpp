// Unit 0x7F151F70-0x7F152690: AAINode and AAILink, as in OpenToshi.
#include <new>
#include "toshi/TMemory.h"
#include "game/AAINode.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"

extern T2GlobalAllocator g_oGlobalAllocator;

AAINode::AAINode(TUINT16 a_uiID, TINT a_iNumLinks)
    : m_oLinks(&g_oGlobalAllocator, a_iNumLinks, 4), m_pAStarNode(TNULL), m_vPosition(TVector4::VEC_ZERO)
{
    m_uiID = a_uiID;
    m_uiFlags = 8;
    m_uiSegmentID = 0;
}

AAINode::AAINode()
    : m_oLinks(&g_oGlobalAllocator, 0, 4), m_pAStarNode(TNULL), m_vPosition(TVector4::VEC_ZERO), m_uiID(0), m_uiFlags(8), m_uiSegmentID(0)
{
}

AAINode::~AAINode()
{
    AAINodeHash::GetSingleton()->Release(this);
}

void AAINode::Create(TUINT16 a_uiID, TINT a_iNumLinks)
{
    m_vPosition = TVector4::VEC_ZERO;
    m_uiID = a_uiID;
    m_pAStarNode = TNULL;
    m_uiFlags = 8;
    m_oLinks.Reserve(a_iNumLinks);
    m_uiSegmentID = 0;
    m_pNext = this;
}

void AAINode::AddLink(AAILink *a_pLink)
{
    if (m_oLinks.Find(a_pLink) == m_oLinks.End())
        m_oLinks.PushBack(a_pLink);
}

void AAINode::RemoveLink(AAILink *a_pLink)
{
    T2DynamicVector<AAILink *>::Iterator it = m_oLinks.Find(a_pLink);
    if (it != m_oLinks.End())
        m_oLinks.Erase(it);
}

AAILink *AAINode::GetLinkTo(AAINode *a_pNode)
{
    T2DynamicVector<AAILink *>::Iterator it = m_oLinks.Begin();
    T2DynamicVector<AAILink *>::Iterator end = m_oLinks.End();
    for (; it != end; ++it) {
        AAILink *pLink = it.Value();
        if (a_pNode == pLink->GetOtherNode(this))
            return pLink;
    }
    return TNULL;
}

void AAILink::SetStale(TFLOAT a_fTime)
{
    if (a_fTime > 0.0f) {
        m_uiFlags |= FLAG_Stale;
        m_fStaleTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime + a_fTime;
    } else {
        ClearFlag(FLAG_Stale);
    }
}

TBOOL AAILink::IsStaleImp()
{
    if (TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime > m_fStaleTime) {
        ClearFlag(FLAG_Stale);
        return TFALSE;
    }
    return TTRUE;
}
