// The jobs of AAssetStreaming (Unite's AAssetStreaming).
#include <new>
#pragma implementation "AMainThreadJob.h"
#pragma implementation "AMainThreadJobBase.h"
#include "toshi/TTextureNames.h"
#include "game/AMainThreadJob.h"
#include "game/AAssetStreaming.h"
#include "game/ATextureLibraryManager.h"
#include "toshi/TKeyframeLibraryManager.h"
#include "toshi/TManagedModel.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "string.h"

// The name of the model that is loaded now, in front of its symbols.
extern const TCHAR *g_szLoadingAsset;

AKeyframeLibLoaderJob::AKeyframeLibLoaderJob()
{
    m_szFileName[0] = '\0';
    m_pLibrary = TNULL;
}

void AKeyframeLibLoaderJob::InitJob(const TCHAR *a_szFileName)
{
    TStringManager::String8Copy(m_szFileName, a_szFileName);
}

void AKeyframeLibLoaderJob::BeginJob() {}

TBOOL AKeyframeLibLoaderJob::RunJob()
{
    m_pLibrary = TNULL;
    m_pLibrary = TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager.LoadLibrary(m_szFileName);
    m_szFileName[0] = '\0';
    return TTRUE;
}

AModelLoaderJob::AModelLoaderJob() : m_pModelRef(TNULL), m_pTRB(TNULL), m_pModel(TNULL)
{
}

AModelLoaderJob::~AModelLoaderJob() {}

void AModelLoaderJob::InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName)
{
    TStringManager::String8Copy(m_szFileName, a_szFileName, sizeof(m_szFileName));
    m_pModelRef = a_pModelRef;
    m_pTRB = a_pTRB;
    m_pModel = TNULL;
    m_szAssetName[0] = '\0';
    m_bStream = TTRUE;
}

void AModelLoaderJob::InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName, const TCHAR *a_szAssetName)
{
    TStringManager::String8Copy(m_szFileName, a_szFileName, sizeof(m_szFileName));
    m_pModelRef = a_pModelRef;
    m_pTRB = a_pTRB;
    m_pModel = TNULL;
    strcpy(m_szAssetName, a_szAssetName);
    m_bStream = TFALSE;
}

void AModelLoaderJob::BeginJob()
{
    m_pModel = TRenderInterface::ms_pSingleton->CreateModel(m_szFileName, 0);
    if (m_bStream) {
        m_oStreamJob.Init(m_pTRB, m_szFileName);
        AAssetStreaming::ms_pSingleton->m_oFileStream.AddStream(&m_oStreamJob);
    }
}

TBOOL AModelLoaderJob::RunJob()
{
    if (!m_bStream || m_oStreamJob.m_bIsProcessed) {
        if (!m_bStream)
            g_szLoadingAsset = m_szAssetName;

        m_pModel->LoadTRB(!m_bStream ? m_pTRB : m_oStreamJob.m_pTRB, m_bStream);
        m_pModelRef->SetModel(m_pModel);
        g_szLoadingAsset = TNULL;
        return TTRUE;
    }
    return TFALSE;
}

AMatLibLoaderJob::AMatLibLoaderJob()
{
    m_pTRB = TNULL;
    m_pLibrary = TNULL;
}

AMatLibLoaderJob::~AMatLibLoaderJob() {}

void AMatLibLoaderJob::BeginJob()
{
    m_oStreamJob.Init(m_pTRB, m_szFileName);
    AAssetStreaming::ms_pSingleton->m_oFileStream.AddStream(&m_oStreamJob);
}

TBOOL AMatLibLoaderJob::RunJob()
{
    TTRBStreamJob *pJob = &m_oStreamJob;
    if (pJob->m_bIsProcessed) {
        m_pLibrary = ATextureLibraryManager::ms_pSingleton->CreateLibraryFromTRB(pJob->m_pTRB);
        return TTRUE;
    }
    return TFALSE;
}

void AMatLibLoaderJob::InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB)
{
    TStringManager::String8Copy(m_szFileName, a_szFileName, sizeof(m_szFileName));
    m_pTRB = a_pTRB;
    m_pLibrary = TNULL;
}

AMatLibBlockLoaderJob::AMatLibBlockLoaderJob()
{
    m_pTRB = TNULL;
    m_pLibrary = TNULL;
    m_pMemBlock = TNULL;
}

AMatLibBlockLoaderJob::~AMatLibBlockLoaderJob() {}

void AMatLibBlockLoaderJob::InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB, ATextureLibrary **a_ppLibrary, TMemory::MemBlock *a_pMemBlock)
{
    m_oFileName = a_szFileName;
    m_pTRB = a_pTRB;
    m_pLibrary = TNULL;
    m_pMemBlock = a_pMemBlock;
    m_ppLibrary = a_ppLibrary;
}

void AMatLibBlockLoaderJob::BeginJob()
{
    m_oStreamJob.Init(m_pTRB, m_oFileName.m_pBuffer);
    AAssetStreaming::ms_pSingleton->m_oFileStream.AddStream(&m_oStreamJob);
}

TBOOL AMatLibBlockLoaderJob::RunJob()
{
    TTRBStreamJob *pJob = &m_oStreamJob;
    if (pJob->m_bIsProcessed) {
        TMemory *pMemory = TMemory::GetSingleton();
        TMemory::MemBlock *pOldBlock = pMemory->GetGlobalBlock();
        pMemory->SetGlobalBlock(m_pMemBlock);
        m_pLibrary = ATextureLibraryManager::ms_pSingleton->CreateLibraryFromTRB(pJob->m_pTRB);
        if (m_ppLibrary)
            *m_ppLibrary = m_pLibrary;
        m_oFileName = "";
        pMemory->SetGlobalBlock(pOldBlock);
        return TTRUE;
    }
    return TFALSE;
}

TBOOL AMatLibBlockLoaderJob::CancelJob() { return TTRUE; }

AKeyframeLibStreamJob::AKeyframeLibStreamJob() : TFileStreamJob(TNULL)
{
    m_szFileName[0] = '\0';
    m_pLibrary = TNULL;
}

void AKeyframeLibStreamJob::InitJob(const TCHAR *a_szFileName)
{
    TStringManager::String8Copy(m_szFileName, a_szFileName);
}

void AKeyframeLibStreamJob::Process()
{
    m_pLibrary = TNULL;
    m_pLibrary = TRenderInterface::GetSingleton()->m_oKeyframeLibraryManager.LoadLibrary(m_szFileName);
    m_szFileName[0] = '\0';
}

void AKeyLibLoaderJob::InitJob(const TCHAR *a_szFileName, TKeyframeLibrary **a_ppLibrary)
{
    m_oStreamJob.InitJob(a_szFileName);
    m_ppLibrary = a_ppLibrary;
}

void AKeyLibLoaderJob::BeginJob()
{
    AAssetStreaming::ms_pSingleton->m_oFileStream.AddStream(&m_oStreamJob);
}

TBOOL AKeyLibLoaderJob::RunJob()
{
    if (m_oStreamJob.m_bIsProcessed) {
        if (m_ppLibrary)
            *m_ppLibrary = m_oStreamJob.m_pLibrary;
        return TTRUE;
    }
    return TFALSE;
}

ATRBLoaderJob::ATRBLoaderJob() : m_pTRB(TNULL)
{
}

ATRBLoaderJob::~ATRBLoaderJob() {}

void ATRBLoaderJob::InitJob(TTRB *a_pTRB, const TCHAR *a_szFileName)
{
    TStringManager::String8Copy(m_szFileName, a_szFileName, sizeof(m_szFileName));
    m_pTRB = a_pTRB;
}

void ATRBLoaderJob::BeginJob()
{
    m_oStreamJob.Init(m_pTRB, m_szFileName);
    AAssetStreaming::ms_pSingleton->m_oFileStream.AddStream(&m_oStreamJob);
}

TBOOL ATRBLoaderJob::RunJob() { return m_oStreamJob.m_bIsProcessed != TFALSE; }
