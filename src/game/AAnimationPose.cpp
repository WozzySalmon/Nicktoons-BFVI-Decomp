// The poses of the entity types (OpenToshi's AAnimationPose and
// AAnimationPoseFactory).
#include <new>
#include "toshi/TEmptyName.h"
#include "game/AAnimationPoseFactory.h"
#include "game/AAnimationPoseList.h"
#include "game/AEntityData.h"
#include "game/AModel.h"
#include "toshi/TManagedModel.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TSkeleton.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"

typedef TStack<AAnimationPoseFactory::PoseList *, 128> PoseListStack;

template <> TINT PoseListStack::Count() const;
template <> AAnimationPoseFactory::PoseList *&PoseListStack::AtUnsafe(TINT a_iIndex);
template <> void PoseListStack::Reset();
template <> void PoseListStack::Push(AAnimationPoseFactory::PoseList *const &a_rItem);

AAnimationPoseList::AAnimationPoseList(const TCHAR *a_szName) : m_pTRBInfo(TNULL), m_pTRB(TNULL), m_strName(a_szName)
{
    TUtil::MemClear(m_apPoses, sizeof(m_apPoses));
}

AAnimationPoseList::~AAnimationPoseList()
{
    Unload();
}

void AAnimationPoseList::Load()
{
    Unload();
    m_pTRB = AEntityData::ms_pSingleton->Unk7F0C5064(m_strName.GetBuffer());
    m_pTRBInfo = (TRBInfo *)m_pTRB->GetSymbolAddress("Main");
    CreatePoseHash();
}

void AAnimationPoseList::Unload()
{
    m_pTRBInfo = TNULL;
    m_pTRB = TNULL;
    TUtil::MemClear(m_apPoses, sizeof(m_apPoses));
}

void AAnimationPoseList::CreatePoseHash()
{
    for (TINT i = 0; i < m_pTRBInfo->m_iNumPoses; i++)
        m_apPoses[m_pTRBInfo->m_pPoses[i].m_iPoseID] = &m_pTRBInfo->m_pPoses[i];
}

void AAnimationPoseList::PatchSeqIDs(TSkeleton *a_pSkeleton)
{
    for (TINT i = 0; i < m_pTRBInfo->m_iNumPoses; i++) {
        AAnimationPose &rPose = m_pTRBInfo->m_pPoses[i];
        for (TINT j = 0; j < rPose.m_iNumComponents; j++) {
            AAnimationPose::Component &rComponent = rPose.m_pComponents[j];
            rComponent.m_iSequence = a_pSkeleton->GetSequenceID(rComponent.m_szSequence, 0);
        }
    }
}

AAnimationPoseFactory *AAnimationPoseFactory::ms_pSingleton = TNULL;

AAnimationPoseFactory::AAnimationPoseFactory() : m_oPoseLists(-1)
{
}

AAnimationPoseFactory::~AAnimationPoseFactory()
{
    for (TINT i = 0; i < m_oPoseLists.Count(); i++) {
        m_oPoseLists[i]->m_pPoseList->Unload();
        delete m_oPoseLists[i]->m_pPoseList;
        delete m_oPoseLists[i];
    }
    m_oPoseLists.Reset();
}

AAnimationPoseList *AAnimationPoseFactory::GetPoseList(const TCHAR *a_szName, AModel *a_pModel)
{
    for (TINT i = 0; i < m_oPoseLists.Count(); i++) {
        if (m_oPoseLists[i]->m_pPoseList->GetName().CompareNoCase(a_szName, -1) == 0)
            return m_oPoseLists[i]->m_pPoseList;
    }

    PoseList *pPoseList = new PoseList;
    pPoseList->m_pPoseList = new AAnimationPoseList(a_szName);
    pPoseList->m_pPoseList->Load();
    if (a_pModel->GetModel() != TNULL) {
        pPoseList->m_pPoseList->PatchSeqIDs(a_pModel->GetModel()->GetModel()->m_pSkeleton);
        pPoseList->m_bSeqIDsPatched = TTRUE;
    } else {
        pPoseList->m_bSeqIDsPatched = TFALSE;
    }
    pPoseList->m_pModel = a_pModel;
    m_oPoseLists.Push(pPoseList);
    return pPoseList->m_pPoseList;
}

void AAnimationPoseFactory::Update()
{
    for (TINT i = 0; i < m_oPoseLists.Count(); i++) {
        if (!m_oPoseLists[i]->m_pModel->IsLoaded()) {
            m_oPoseLists[i]->m_bSeqIDsPatched = TFALSE;
        } else if (!m_oPoseLists[i]->m_bSeqIDsPatched) {
            m_oPoseLists[i]->m_pPoseList->PatchSeqIDs(m_oPoseLists[i]->m_pModel->GetModel()->GetModel()->m_pSkeleton);
            m_oPoseLists[i]->m_bSeqIDsPatched = TTRUE;
        }
    }
}

template <> TINT PoseListStack::Count() const
{
    return m_iTop + 1;
}

template <> AAnimationPoseFactory::PoseList *&PoseListStack::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <> void PoseListStack::Reset()
{
    m_iTop = -1;
}

template <> void PoseListStack::Push(AAnimationPoseFactory::PoseList *const &a_rItem)
{
    m_iTop++;
    if (m_iTop >= 128)
        return;
    m_aItems[m_iTop] = a_rItem;
}
