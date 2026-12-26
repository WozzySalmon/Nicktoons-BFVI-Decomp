// Unit 0x7F014BB4-0x7F0158A8: the sound data files
// (include/game/ASoundManager.h).

#include <new>
#include "toshi/TArray.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "game/ARandom.h"
#include "game/ASoundBank.h"
#include "game/ASoundManager.h"

ASoundData::ASoundData()
{
}

ASoundData::~ASoundData()
{
    m_oSoundFile.Close();
    m_oBanksFile.Close();
    m_oLevelsFile.Close();
    m_oNames.Destroy();
}

void ASoundData::Unk7F014CA8()
{
}

TBOOL ASoundData::Load()
{
    if (m_oSoundFile.Load("data/sound/Sound.trb", 0) != TTRB::ERROR_OK)
        return TFALSE;
    m_pSounds = (ASoundDefs *)m_oSoundFile.GetSymbolAddress("SoundData");

    if (m_oBanksFile.Load("data/sound/Banks.trb", 0) != TTRB::ERROR_OK)
        return TFALSE;
    m_pBanks = (ASoundBankDefs *)m_oBanksFile.GetSymbolAddress("WaveBanksData");

    CreateBanks();
    LoadLevels();
    MakeStringToIDHashTable();
    return TTRUE;
}

TBOOL ASoundData::LoadLevels()
{
    if (m_oLevelsFile.Load("data/sound/LevelFSBData.trb", 0) != TTRB::ERROR_OK)
        return TFALSE;
    m_pLevels = (ASoundLevelDefs *)m_oLevelsFile.GetSymbolAddress("LevelFSBsData");
    return TTRUE;
}

TBOOL ASoundData::IsLooping(TINT a_iSound)
{
    TBOOL bResult = TFALSE;
    if (a_iSound != -1)
        bResult = (m_pSounds->m_pSounds[a_iSound].m_uiFlags & 2) != 0;
    return bResult;
}

TBOOL ASoundData::IsPositional(TINT a_iSound)
{
    TBOOL bResult = TFALSE;
    if (a_iSound != -1)
        bResult = (m_pSounds->m_pSounds[a_iSound].m_uiFlags & 4) != 0;
    return bResult;
}

TINT ASoundData::GetCategory(TINT a_iSound)
{
    return m_pSounds->m_pSounds[a_iSound].m_iGroup;
}

const TCHAR *ASoundData::GetName(TINT a_iSound)
{
    return m_pSounds->m_pSounds[a_iSound].m_szName;
}

TFLOAT ASoundData::GetLength(TINT a_iSound)
{
    TFLOAT fLength = 0.0f;
    if (a_iSound != -1) {
        ASoundDef oSound = m_pSounds->m_pSounds[a_iSound];
        fLength = m_pBanks->m_pBanks[oSound.m_pBanks[0]].m_pSounds[oSound.m_pSamples[0]].m_fLength;
    }
    return fLength;
}

TINT ASoundDef::GetNextSample(TINT a_iTrack, TUINT a_uiFlags, TSoundIntArray &a_rPlayed, TINT a_iStart, TINT a_iEnd)
{
    TINT iSample = -1;
    switch (m_pTrackModes[a_iTrack]) {
    case TRACKMODE_InTurn1:
    case TRACKMODE_InTurn2:
    case TRACKMODE_InTurn3:
        if (a_rPlayed.IsEmpty() == TTRUE) {
            iSample = a_iStart;
        } else {
            TSoundIntArray::Iterator it = a_rPlayed.Begin();
            TINT iLast = -1;
            for (TSoundIntArray::Iterator itEnd = a_rPlayed.End(); it != itEnd; ++it) {
                if (it.Value() > iLast)
                    iLast = it.Value();
            }
            iSample = iLast + 1;
            TMath::Wrap(iSample, a_iStart, a_iEnd - 1);
        }
        break;
    case TRACKMODE_Random1:
    case TRACKMODE_Random2:
    case TRACKMODE_Random3:
        TRandom *pRandom = &ARandom::ms_pSingleton->m_oRandom;
        if ((a_uiFlags & 0x80) && m_pTrackCounts[a_iTrack] > 1)
            iSample = GetRandomSampleWeighted(a_iTrack, a_iStart, a_iEnd);
        else
            iSample = pRandom->GetInt(a_iEnd - a_iStart) + a_iStart;
        break;
    }
    if (iSample == -1)
        iSample = a_iStart;
    if (a_iEnd - a_iStart == a_rPlayed.Size())
        a_rPlayed.Clear();
    a_rPlayed.PushBack(iSample);
    return iSample;
}

TINT ASoundDef::FindSample(TINT a_iSound)
{
    TINT iFound = -1;
    const TCHAR *szName = ASoundBank::Find(m_pBanks[0])->GetName(a_iSound);
    for (TINT i = 0; i < m_iNumSamples; i++) {
        TINT iBank = m_pBanks[i];
        TINT iSample = m_pSamples[i];
        if (TStringManager::String8Compare(ASoundBank::Find(iBank)->GetName(iSample), szName, -1) == 0) {
            iFound = i;
            break;
        }
    }
    return iFound;
}

void ASoundData::ScaleFrequencies(ASoundBank *a_pBank)
{
    for (TINT i = 0; i < m_pSounds->m_iCount; i++) {
        ASoundDef oSound = m_pSounds->m_pSounds[i];
        TINT iNumSamples = oSound.m_iNumSamples;
        for (TINT j = 0; j < iNumSamples; j++) {
            ASoundBankSoundDef &rSound = m_pBanks->m_pBanks[oSound.m_pBanks[j]].m_pSounds[oSound.m_pSamples[j]];
            if (a_pBank->m_bLoaded == TTRUE)
                rSound.m_iFrequency = oSound.m_pPitches[j] * rSound.m_iFrequency;
        }
    }
}

TINT ASoundDef::GetRandomSampleWeighted(TINT a_iTrack, TINT a_iStart, TINT a_iEnd)
{
    TINT iCount = m_pTrackCounts[a_iTrack];
    TArray<TINT> aWeights(10, 0);
    aWeights.SetNumElements(iCount);
    TINT iTotal = 0;
    TINT n = 0;
    for (TINT i = a_iStart; i < a_iEnd; i++) {
        aWeights[n] = TMath::Round(m_pWeights[i]);
        iTotal += aWeights[n];
        n++;
    }
    TArray<TINT> aTable(10, 0);
    aTable.SetNumElements(iTotal);
    TINT iEntry = 0;
    TINT j = 0;
    for (TINT i = a_iStart; i < a_iEnd; i++, j++) {
        for (TINT k = 0; k < aWeights[j]; k++) {
            aTable[iEntry] = i;
            iEntry++;
        }
    }
    return aTable[ARandom::ms_pSingleton->m_oRandom.GetInt(iTotal)];
}

void ASoundData::CreateBanks()
{
    for (TUINT i = 0; i < 50; i++) {
        ASoundBank *pBank = ASoundBank::Find(i);
        if (pBank == TNULL) {
            pBank = ASoundBank::LoadBank(i, TFALSE);
            if (pBank == TNULL)
                continue;
        }
        TBOOL bStream = m_pBanks->m_pBanks[i].m_iStream == 1;
        TINT iNumSounds = m_pBanks->m_pBanks[i].m_iNumSounds;
        for (TINT j = 0; j < iNumSounds; j++) {
            if (bStream == TTRUE)
                pBank->SetStream(j);
            else
                pBank->SetMemory(j);
        }
    }
}

TINT ASoundData::GetFirstSample(TINT a_iSound)
{
    ASoundDef &rSound = m_pSounds->m_pSounds[a_iSound];
    return rSound.m_pSamples[0];
}

TBOOL ASoundData::IsLoaded(TINT a_iSound)
{
    ASoundDef *pSound = &m_pSounds->m_pSounds[a_iSound];
    for (TINT i = 0; i < pSound->m_iNumSamples; i++) {
        ASoundBank *pBank = ASoundBank::Find(pSound->m_pBanks[i]);
        if (pBank == TNULL || pBank->m_bLoaded != TTRUE)
            return TFALSE;
    }
    return TTRUE;
}

TINT ASoundData::FindSound(const TCHAR *a_szName)
{
    TCHAR szName[0x80];
    TStringManager::String8Copy(szName, a_szName, sizeof(szName));
    THashTable::HashNode *pNode = m_oNames.Find(szName);
    if (pNode != TNULL)
        return pNode->iItemIndex;
    return -1;
}

void ASoundData::MakeStringToIDHashTable()
{
    ASoundDefs *pSounds = m_pSounds;
    TINT iCount = pSounds->m_iCount;
    m_oNames.Create(iCount, 0x80, iCount, iCount);
    m_oNames.SetItemCompareFunction(CompareNames);
    for (TINT i = 0; i < iCount; i++) {
        TCHAR szName[0x80];
        TStringManager::String8Copy(szName, pSounds->m_pSounds[i].m_szName, sizeof(szName));
        m_oNames.Insert(szName);
    }
}

TBOOL ASoundData::CompareNames(void *a_pName1, void *a_pName2, TINT a_iSize)
{
    return TStringManager::String8Compare((const TCHAR *)a_pName1, (const TCHAR *)a_pName2, -1) == 0;
}
