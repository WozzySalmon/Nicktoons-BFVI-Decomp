// Unit 0x7F027890-0x7F0285E0: ASoundBreakpointComponent, which plays the sounds
// of a model's animations.
// A copy of the table of ATRBResource is here too.
#pragma implementation "ATRBResource.h"

#include <new>
#include "game/AModel.h"
#include "game/AModelInstance.h"
#include "game/ASoundBreakpointComponent.h"
#include "game/ATRBResource.h"
#include "game/ATRBResourceFactory.h"
#include "game/SoundFunctions.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMemory.h"
#include "toshi/TModelAnimInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TSkeleton.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

// Its data file.
class ASoundBreakpointResource : public ATRBResource {
public:
    ASoundBreakpointResource(const TCHAR *a_szName, const TCHAR *a_szPath) : ATRBResource(a_szName, a_szPath) {}
    virtual ~ASoundBreakpointResource() {}
    virtual const TCHAR *GetExtension() { return "soundBreakpoints.trb"; }
};

ASoundBreakpointComponent::Sound::Sound() : m_iBreakpoint(-1), m_iEntry(-1), m_iVoice(-1) {}

ASoundBreakpointComponent::Sound::Sound(TINT a_iBreakpoint, TINT a_iEntry, TINT a_iVoice)
    : m_iBreakpoint(a_iBreakpoint), m_iEntry(a_iEntry), m_iVoice(a_iVoice)
{
}

typedef ASoundBreakpointComponent::Sounds Sounds;

// Here, so that they come in this order.
template void ATRBResourceFactory::Files::Push(ATRBResource *const &a_rcItem);
template TINT Sounds::Size() const;
template TINT Sounds::GetMaxSize() const;
template void Sounds::PushBack(const ASoundBreakpointComponent::Sound &a_rItem);
template Sounds::Iterator Sounds::GetIterator(TINT a_iIndex);
template Sounds::Iterator Sounds::Erase(const Iterator &a_rIterator);

ASoundBreakpointComponent::ASoundBreakpointComponent(AModelInstance *a_pModel) : m_pModel(a_pModel), m_iSurface(1), m_pTable(TNULL)
{
    m_pResource = ATRBResourceFactory::ms_pSingleton->GetResource<ASoundBreakpointResource>("SoundBreakpointResource", "data/Sound");
    FindTable();
}

ASoundBreakpointComponent::~ASoundBreakpointComponent()
{
    if (m_pTable) {
        TINT iNumSounds = m_oSounds.Size();
        for (TINT i = 0; i < iNumSounds; i++) {
            if (m_oSounds.m_aItems[i].m_iVoice != -1)
                StopSound(m_oSounds.m_aItems[i].m_iVoice, 0.0f);
        }
    }
    ATRBResourceFactory::ms_pSingleton->DestroyResource(m_pResource);
}

void ASoundBreakpointComponent::FindTable()
{
    m_pTable = TNULL;
    const TString8 &rcName = m_pModel->m_pModel->m_strName;
    Data *pData = (Data *)m_pResource->m_pMain;
    for (TINT i = 0; i < pData->m_iNumTables; i++) {
        if (rcName.CompareNoCase(pData->m_pTables[i].m_szName, -1) == 0) {
            m_pTable = &pData->m_pTables[i];
            if (m_pTable) {
                for (TINT j = 0; j < m_pTable->m_iNumEntries; j++)
                    for (TINT k = 0; k < m_pTable->m_pEntries[j].m_iNumBreakpoints; k++) {
                        Breakpoint *pBreakpoint = &m_pTable->m_pEntries[j].m_pBreakpoints[k];
                        pBreakpoint->m_iSound = FindSound(pBreakpoint->m_szName);
                    }
            }
            break;
        }
    }
}

void ASoundBreakpointComponent::LoadSounds()
{
    if (m_pTable) {
        for (TINT i = 0; i < m_pTable->m_iNumEntries; i++)
            for (TINT j = 0; j < m_pTable->m_pEntries[i].m_iNumBreakpoints; j++)
                IsSoundLoaded(m_pTable->m_pEntries[i].m_pBreakpoints[j].m_iSound);
    }
}

void ASoundBreakpointComponent::PatchAnimIDs()
{
    if (m_pTable) {
        for (TINT i = 0; i < m_pTable->m_iNumEntries; i++)
            m_pTable->m_pEntries[i].m_iSequence = m_pModel->m_pAnimInterface->GetAnimID(m_pTable->m_pEntries[i].m_szName);
    }
}

static inline void EraseSound(Sounds &a_rSounds, TINT a_iIndex) { a_rSounds.Erase(a_rSounds.GetIterator(a_iIndex)); }
static inline ASoundBreakpointComponent::Sound &GetSound(Sounds &a_rSounds, TINT a_iIndex) { return a_rSounds.At(a_iIndex); }
void ASoundBreakpointComponent::Update()
{
    TModelAnimInterface *pAnimInterface = m_pModel->m_pAnimInterface;
    TFLOAT fDeltaTime = TKernelInterface::GetSingleton()->m_pScheduler->m_DeltaTime;
    for (TINT i = 0; i < m_pTable->m_iNumEntries; i++) {
        if (m_pTable->m_pEntries[i].m_iSequence < 0)
            continue;
        TAnimation *pAnimation = pAnimInterface->GetAnimation(m_pTable->m_pEntries[i].m_iSequence);
        if (pAnimation) {
            for (TINT j = 0; j < m_pTable->m_pEntries[i].m_iNumBreakpoints; j++) {
                UpdateTrackingSounds(i, j);
                TFLOAT fDuration = pAnimation->GetSequencePtr()->GetDuration();
                if (m_pTable->m_pEntries[i].m_pBreakpoints[j].m_bRepeats || pAnimation->GetTotalTime() <= fDuration) {
                    TFLOAT fTime = m_pTable->m_pEntries[i].m_pBreakpoints[j].m_fTime * fDuration;
                    TFLOAT fStart = pAnimation->GetSeqTime();
                    TFLOAT fEnd = fStart + fDeltaTime * pAnimation->GetSpeed();
                    if (fTime >= fStart && fTime <= fEnd) {
                        TMatrix44 oMatrix;
                        m_pModel->GetMatrix(oMatrix);
                        TINT iSurface = -1;
                        if (m_pTable->m_pEntries[i].m_pBreakpoints[j].m_bSurface)
                            iSurface = m_iSurface;
                        TBOOL bTrack = TFALSE;
                        if (IsSoundLooping(m_pTable->m_pEntries[i].m_pBreakpoints[j].m_iSound) ||
                            m_pTable->m_pEntries[i].m_pBreakpoints[j].m_bFollows == TTRUE ||
                            m_pTable->m_pEntries[i].m_pBreakpoints[j].m_bStops == TTRUE)
                            bTrack = TTRUE;
                        if (bTrack != TTRUE || (m_oSounds.Size() < m_oSounds.GetMaxSize() && CheckSound(m_pTable->m_pEntries[i].m_pBreakpoints[j].m_iSound))) {
                            TINT iVoice = PlaySoundAtPosition(m_pTable->m_pEntries[i].m_pBreakpoints[j].m_iSound, oMatrix.GetTranslation(), iSurface, -1.0f);
                            if (bTrack == TTRUE)
                                m_oSounds.PushBack(Sound(j, i, iVoice));
                        }
                    }
                }
            }
        } else {
            // The animation is over: some of its sounds stop.
            for (TINT j = 0; j < m_pTable->m_pEntries[i].m_iNumBreakpoints; j++) {
                TBOOL bErased = TTRUE;
                while (bErased == TTRUE) {
                    bErased = TFALSE;
                    TINT iNumSounds = m_oSounds.Size();
                    for (TINT k = 0; k < iNumSounds; k++) {
                        if (GetSound(m_oSounds, k).m_iEntry == i && GetSound(m_oSounds, k).m_iBreakpoint == j) {
                            UpdateTrackingSounds(i, j, k);
                            TINT iVoice = GetSound(m_oSounds, k).m_iVoice;
                            if (iVoice != -1 && (IsSoundLooping(m_pTable->m_pEntries[i].m_pBreakpoints[j].m_iSound) == TTRUE ||
                                                 m_pTable->m_pEntries[i].m_pBreakpoints[j].m_bStops == TTRUE)) {
                                StopSound(iVoice, 0.0f);
                                m_oSounds.Erase(m_oSounds.GetIterator(k));
                                bErased = TTRUE;
                            }
                        }
                        if (bErased == TTRUE)
                            break;
                    }
                }
            }
        }
    }

    // Forgets the sounds that are over.
    TBOOL bErased;
    do {
        bErased = TFALSE;
        TINT iNumSounds = m_oSounds.Size();
        for (TINT i = 0; i < iNumSounds; i++) {
            TINT iVoice = GetSound(m_oSounds, i).m_iVoice;
            if (!IsSoundUsed(iVoice) && !IsStreamSoundActive(iVoice)) {
                bErased = TTRUE;
                m_oSounds.Erase(m_oSounds.GetIterator(i));
                break;
            }
        }
    } while (bErased == TTRUE);
}

void ASoundBreakpointComponent::UpdateTrackingSounds(TINT a_iEntry, TINT a_iBreakpoint)
{
    TINT iNumSounds = m_oSounds.Size();
    for (TINT i = 0; i < iNumSounds; i++) {
        if (m_oSounds.m_aItems[i].m_iEntry == a_iEntry && m_oSounds.m_aItems[i].m_iBreakpoint == a_iBreakpoint)
            UpdateTrackingSounds(a_iEntry, a_iBreakpoint, i);
    }
}

void ASoundBreakpointComponent::UpdateTrackingSounds(TINT a_iEntry, TINT a_iBreakpoint, TINT a_iIndex)
{
    TINT iVoice = m_oSounds.At(a_iIndex).m_iVoice;
    if (iVoice != -1 && m_pTable->m_pEntries[a_iEntry].m_pBreakpoints[a_iBreakpoint].m_bFollows == TTRUE) {
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        m_pModel->GetMatrix(oMatrix);
        TVector4 vPosition = TVector4::VEC_ZERO;
        oMatrix.GetTranslation(vPosition);
        SetSoundPosition(iVoice, vPosition, 0.0f);
    }
}

TBOOL ASoundBreakpointComponent::CheckSound(TINT a_iSound)
{
    TINT iNumSounds = m_oSounds.Size();
    for (TINT i = 0; i < iNumSounds; i++) {
        TINT iVoice = m_oSounds.m_aItems[i].m_iVoice;
        if (iVoice != -1) {
            TINT iSound = GetPlayingSound(iVoice);
            if (iSound != -1 && iSound == a_iSound)
                return TFALSE;
        }
    }
    return TTRUE;
}
