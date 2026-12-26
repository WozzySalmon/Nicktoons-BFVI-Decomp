// Unit 0x7F020990-0x7F020FAC: the sound banks loaded from .fsb files.

#include <new>
#include "toshi/Defines.h"
#include "toshi/TString8.h"
#include "toshi/TFile.h"
#include "toshi/TMemory.h"
#include "toshi/TThread.h"
#include "game/ASoundFileInfo.h"
#include "game/ASoundBankFSB.h"
#include "toshi/TLoadingCallback.h"
#include "toshi/TResetMonitor.h"

TINT FMOD_GetBankState(TINT a_iFSB) __asm__("fn_7F1AD210");

void FMOD_FreeBank(TINT a_iFSB) __asm__("fn_7F1AC980");

TINT FSOUND_Stream_GetOpenState(TINT a_iFSB) __asm__("FSOUND_Stream_GetOpenState");

void FSOUND_Stream_Stop(TINT a_iFSB) __asm__("FSOUND_Stream_Stop");

void FSOUND_Stream_Close(TINT a_iFSB) __asm__("FSOUND_Stream_Close");

TINT FMOD_LoadBank(const TCHAR *a_szPath, TUINT a_uiOffset, TUINT a_uiLength, TUINT a_uiFlags, TINT a_iUnknown5, TINT a_iUnknown6) __asm__("fn_7F1AC90C");

void FSOUND_GetMemoryStats(TINT *a_pValue1, TINT *a_pValue2) __asm__("FSOUND_GetMemoryStats");

TINT FMOD_GetBankNumSamples(TINT a_iFSB) __asm__("fn_7F1ACE38");

TINT FMOD_GetBankSample(TINT a_iFSB, TINT a_iIndex) __asm__("fn_7F1ACEA4");

void FSOUND_Sample_GetDefaults(TINT a_iSample, TINT *a_pFreq, TINT *a_pVol, TINT *a_pPan, TINT *a_pPrio) __asm__("FSOUND_Sample_GetDefaults");

TINT FSOUND_Sample_SetDefaults(TINT a_iSample, TINT a_iFreq, TINT a_iVol, TINT a_iPan, TINT a_iPrio) __asm__("FSOUND_Sample_SetDefaults");

TINT FSOUND_Stream_Open(const TCHAR *a_szPath, TUINT a_uiMode, TUINT a_uiOffset, TUINT a_uiLength) __asm__("FSOUND_Stream_Open");

TINT FSOUND_GetError() __asm__("FSOUND_GetError");

ASoundBankFile::ASoundBankFile(TINT a_iIndex, const TCHAR *a_szPath)
    : ASoundBank(a_iIndex, a_szPath, 0), m_iLoadingFSB(0)
{
}

ASoundBankFile::~ASoundBankFile()
{
}

TINT ASoundBankFile::LoadSounds(const TCHAR *a_szPath)
{
    TINT iResult = 0;
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strFile = GetPath();
    strFile.Concat(".");
    strFile.Concat("fsb");
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strFile, oInfo);
    if (a_szPath == TNULL)
        m_iLoadingFSB = FMOD_LoadBank(oInfo.InternalPath.m_pBuffer, oInfo.Offset, oInfo.Length, 0x1000000, 0, 0);
    else
        m_iLoadingFSB = FMOD_LoadBank(a_szPath, 0, 0, 0x1000000, 0, 0);
    if (m_iLoadingFSB == 0)
        iResult = -1;
    m_iLoading = 1;
    return iResult;
}

TINT ASoundBankFile::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntry(i);
        rEntry.m_iHandle = 0;
        rEntry.m_iIndex = -1;
        rEntry.m_uiFlags &= ~0xC;
    }
    TINT iFSB = m_iFSB;
    if (FMOD_GetBankState(iFSB) == -2) {
        while (FMOD_GetBankState(iFSB) == -2) {
            TLoadingCallback::ms_pInstance->InvokeCallback();
            TResetMonitor::GetSingleton()->ExitOnReset(1);
            TThread::Sleep(5);
        }
    }
    FMOD_FreeBank(iFSB);
    m_iFSB = 0;
    ASoundBank::UnloadSounds();
    return 0;
}

void ASoundBankFile::UpdateLoad()
{
    TINT iStatus = FMOD_GetBankState(m_iLoadingFSB);
    if (iStatus == -2) {
        TLoadingCallback::ms_pInstance->InvokeCallback();
        TResetMonitor::GetSingleton()->ExitOnReset(1);
        return;
    }
    if (iStatus != 0) {
        TINT iCurrent, iMax;
        FSOUND_GetMemoryStats(&iCurrent, &iMax);
        TString8 strPath = GetPath();
    }
    if (m_iLoadingFSB != 0) {
        m_iFSB = m_iLoadingFSB;
        TINT iCount = FMOD_GetBankNumSamples(m_iLoadingFSB);
        for (TINT i = 0; i < iCount; i++) {
            TINT iSample = FMOD_GetBankSample(m_iLoadingFSB, i);
            if (i != -1) {
                ASoundBankEntry &rEntry = GetEntry(i);
                rEntry.m_iIndex = i;
                rEntry.m_iHandle = iSample;
                rEntry.m_uiFlags |= 0xC;
                TINT iFreq, iVol, iPan, iPrio;
                FSOUND_Sample_GetDefaults(iSample, &iFreq, &iVol, &iPan, &iPrio);
                FSOUND_Sample_SetDefaults(iSample, iFreq, iVol, iPan, iPrio > 0x80 ? 0x80 : iPrio);
            }
        }
        ASoundBank::LoadSounds(TNULL);
        m_iLoadingFSB = 0;
        m_iLoading = 0;
    }
}

ASoundBankStream::ASoundBankStream(TINT a_iIndex, const TCHAR *a_szPath)
    : ASoundBank(a_iIndex, a_szPath, 1)
{
}

ASoundBankStream::~ASoundBankStream()
{
}

TINT ASoundBankStream::LoadSounds(const TCHAR *a_szPath)
{
    TINT iResult = 0;
    TFileManager *pFileManager = TFileManager::ms_pSingleton;
    TString8 strFile = GetPath();
    strFile.Concat(".");
    strFile.Concat("fsb");
    ASoundFileInfo oInfo;
    pFileManager->GetFileInfo(strFile, oInfo);
    TUINT uiMode = (GetEntry(0).m_uiFlags & 2) ? 0x1001130 : 0x1080130;
    TINT iFSB = FSOUND_Stream_Open(oInfo.InternalPath.m_pBuffer, uiMode, oInfo.Offset, oInfo.Length);
    FSOUND_GetError();
    if (iFSB != 0) {
        m_iFSB = iFSB;
        for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
            ASoundBankEntry &rEntry = GetEntry(i);
            rEntry.m_iIndex = i;
            rEntry.m_uiFlags |= 0xC;
            rEntry.m_iHandle = iFSB;
        }
    } else {
        iResult = -1;
    }
    ASoundBank::LoadSounds(TNULL);
    return iResult;
}

TINT ASoundBankStream::UnloadSounds()
{
    for (TINT i = 0; i < m_oNames.GetNumElements(); i++) {
        ASoundBankEntry &rEntry = GetEntry(i);
        rEntry.m_iHandle = 0;
        rEntry.m_iIndex = -1;
        rEntry.m_uiFlags &= ~0xC;
    }
    TINT iFSB = m_iFSB;
    if (iFSB) {
        if (FSOUND_Stream_GetOpenState(iFSB) == -2) {
            while (FSOUND_Stream_GetOpenState(iFSB) == -2) {
                TLoadingCallback::ms_pInstance->InvokeCallback();
                TResetMonitor::GetSingleton()->ExitOnReset(1);
                TThread::Sleep(5);
            }
        }
        FSOUND_Stream_Stop(iFSB);
        FSOUND_Stream_Close(iFSB);
        m_iFSB = 0;
    }
    ASoundBank::UnloadSounds();
    return 0;
}
