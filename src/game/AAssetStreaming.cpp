// The game's loading in the background (OpenBarnyard's AAssetStreaming;
// Unite's TUnk80195F10).
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAssetStreaming.h"
#include "game/ASimpleVOManager.h"
#include "game/AGameEventManager.h"
#include "game/AMusicManager.h"
#include "toshi/TMemory.h"

extern AGameEventManager *lbl_801352C8 __asm__("lbl_801352C8");

// How many jobs of each type there are.
enum { NUM_JOBS = 0x100 };

AAssetStreaming *AAssetStreaming::ms_pSingleton = TNULL;

template <> void T2DList<AMainThreadJob>::PushBack(AMainThreadJob *a_pItem);
template <> TBOOL T2DList<AMainThreadJob>::IsEmpty() const;
template <> AMainThreadJob *T2DList<AMainThreadJob>::PopFront();
template <> void T2DList<AMainThreadJob>::DeleteAll();
template <> AMainThreadJob *T2DList<AMainThreadJob>::PopBack();
template <> T2DList<AMainThreadJob>::Iterator T2DList<AMainThreadJob>::Begin() const;
template <> T2DList<AMainThreadJob>::Iterator T2DList<AMainThreadJob>::End() const;
template <> T2DList<AMainThreadJob>::Iterator T2DList<AMainThreadJob>::Erase(Iterator &a_rIterator);

template <class T>
static inline TBOOL IsCreated(T *a_pSingleton)
{
    return a_pSingleton != TNULL;
}

AAssetStreaming::AAssetStreaming() : m_pCurrentJob(TNULL), m_pUnk408(TNULL), m_bFlag(TTRUE), m_bMusicHeld(TFALSE)
{
    m_fWait = 0.0f;
    m_oFileStream.Create(0x8000, 10, TThread::FLAGS_NONE);

    TINT i;
    for (i = 0; i < NUM_JOBS; i++)
        m_aFreeJobs[AMainThreadJob::TYPE_MatLib].PushBack(new AMatLibLoaderJob());
    for (i = 0; i < NUM_JOBS; i++)
        m_aFreeJobs[AMainThreadJob::TYPE_KeyframeLib].PushBack(new AKeyframeLibLoaderJob());
    for (i = 0; i < NUM_JOBS; i++)
        m_aFreeJobs[AMainThreadJob::TYPE_Model].PushBack(new AModelLoaderJob());
    for (i = 0; i < NUM_JOBS; i++)
        m_aFreeJobs[AMainThreadJob::TYPE_TRB].PushBack(new ATRBLoaderJob());
    for (i = 0; i < NUM_JOBS; i++)
        m_aFreeJobs[AMainThreadJob::TYPE_KeyframeLibStream].PushBack(new AKeyLibLoaderJob());
}

AAssetStreaming::~AAssetStreaming()
{
    m_oFileStream.Destroy();
    TFree(m_pUnk408);
    for (TINT i = 0; i < AMainThreadJob::NUM_TYPES; i++)
        m_aFreeJobs[i].DeleteAll();
}

AMainThreadJob *AAssetStreaming::GetJob(TINT a_eType)
{
    return m_aFreeJobs[a_eType].PopBack();
}

void AAssetStreaming::FreeJob(AMainThreadJob *a_pJob)
{
    m_aFreeJobs[a_pJob->GetType()].PushBack(a_pJob);
}

void AAssetStreaming::Update(TFLOAT a_fDeltaTime)
{
    if (m_pCurrentJob != TNULL) {
        UpdateMusic();
        TBOOL bDone = m_pCurrentJob->RunJob();
        if (bDone == TTRUE) {
            m_pCurrentJob->m_bIsFinished = bDone;
            m_pCurrentJob = TNULL;
            if (m_oJobs.IsEmpty()) {
                AMusicManager *pMusic = AMusicManager::ms_pSingleton;
                if (IsCreated(pMusic) && IsCreated(ASimpleVOManager::ms_pSingleton) && m_bMusicHeld == TTRUE) {
                    pMusic->HoldQueue(TFALSE);
                    pMusic->Unk7F012938(TFALSE);
                    pMusic->QueuePause(TFALSE, 1.0f);
                    m_bMusicHeld = TFALSE;
                }
            }
        }
    } else if (!m_oJobs.IsEmpty()) {
        AGameEventManager *pLevel = lbl_801352C8;
        if (IsCreated(pLevel) == TTRUE) {
            // In a level it waits until nobody notices.
            switch (pLevel->m_iInLevel) {
            case 1:
                if (a_fDeltaTime != 0.0f) {
                    if (m_fWait <= 0.0f) {
                        if (pLevel->Unk7F089F78()) {
                            m_fWait = 0.0f;
                        } else {
                            m_fWait += 0.25f;
                            m_oFileStream.SetPriority(21);
                            break;
                        }
                    } else {
                        m_fWait -= a_fDeltaTime;
                        return;
                    }
                }
                // Falls through.
            default:
                m_oFileStream.SetPriority(10);
                break;
            }
            StartNextJob();
        } else {
            m_oFileStream.SetPriority(10);
            StartNextJob();
        }
    }
}

void AAssetStreaming::StartNextJob()
{
    UpdateMusic();
    m_pCurrentJob = m_oJobs.PopFront();
    m_pCurrentJob->BeginJob();
}

TBOOL AAssetStreaming::HasActiveJobs()
{
    if (!m_oJobs.IsEmpty() || m_pCurrentJob != TNULL)
        return TTRUE;
    return TFALSE;
}

void AAssetStreaming::CancelAllJobs()
{
    T2DList<AMainThreadJob>::Iterator it;
    T2DList<AMainThreadJob>::Iterator itNext = m_oJobs.Begin();
    T2DList<AMainThreadJob>::Iterator itEnd = m_oJobs.End();
    for (it = itNext; it != itEnd; it = itNext) {
        ++itNext;
        if (it->CancelJob() && it->m_bCanBeCancelled) {
            it->m_bIsFinished = TTRUE;
            T2DList<AMainThreadJob>::Iterator itErase = it;
            m_oJobs.Erase(itErase);
        }
    }
}

void AAssetStreaming::AddMainThreadJob(AMainThreadJob *a_pJob)
{
    if (!HasActiveJobs() && IsCreated(AMusicManager::ms_pSingleton)) {
        ASimpleVOManager *pVO = ASimpleVOManager::ms_pSingleton;
        if (IsCreated(pVO) && (pVO->IsPlaying() == TTRUE || pVO->m_iState == 2))
            HoldMusic();
    }
    a_pJob->m_bIsFinished = TFALSE;
    m_oJobs.PushBack(a_pJob);
}

void AAssetStreaming::HoldMusic()
{
    AMusicManager *pMusic = AMusicManager::ms_pSingleton;
    m_bMusicHeld = TTRUE;
    pMusic->QueuePause(TTRUE, 1.0f);
    pMusic->HoldQueue(TTRUE);
    pMusic->Unk7F012938(TTRUE);
}

void AAssetStreaming::UpdateMusic()
{
    ASimpleVOManager *pVO = ASimpleVOManager::ms_pSingleton;
    if (IsCreated(pVO) == TTRUE) {
        if (pVO->m_iState == 2 || (pVO->IsPlaying() == TTRUE && HasActiveJobs() == TTRUE && m_bMusicHeld == TFALSE))
            HoldMusic();
    }
}

template <> void T2DList<AMainThreadJob>::PushBack(AMainThreadJob *a_pItem)
{
    a_pItem->InsertBefore(&m_oRoot);
}

template <> TBOOL T2DList<AMainThreadJob>::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

template <> AMainThreadJob *T2DList<AMainThreadJob>::PopFront()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pNext;
    pNode->Remove();
    return static_cast<AMainThreadJob *>(pNode);
}

template <> void T2DList<AMainThreadJob>::DeleteAll()
{
    while (!IsEmpty())
        delete PopFront();
}

template <> AMainThreadJob *T2DList<AMainThreadJob>::PopBack()
{
    T2GenericDList::Node *pNode = m_oRoot.m_pPrev;
    pNode->Remove();
    return static_cast<AMainThreadJob *>(pNode);
}

template <> T2DList<AMainThreadJob>::Iterator T2DList<AMainThreadJob>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template <> T2DList<AMainThreadJob>::Iterator T2DList<AMainThreadJob>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}

template <> T2DList<AMainThreadJob>::Iterator T2DList<AMainThreadJob>::Erase(Iterator &a_rIterator)
{
    Iterator itNext = a_rIterator;
    T2GenericDList::Node *pNode = itNext.m_pNode;
    ++itNext;
    pNode->Remove();
    return itNext;
}
