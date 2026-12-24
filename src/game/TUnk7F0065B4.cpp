// The characters' files of a level.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/TUnk80135084.h"
#include "game/AAssetStreaming.h"
#include "game/AModelInstance.h"
#include "game/ATextureLibraryManager.h"
#include "game/PoolBlocks.h"
#include "game/TUnk7F0B070C.h"
#include "toshi/TFile.h"
#include "toshi/TKeyframeLibraryManager.h"
#include "game/AModelFactory.h"
#include "game/AModel.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "string.h"

extern "C" int fn_80007FF0(char *a_szBuffer, const char *a_szFormat, ...); // sprintf
extern T2GlobalAllocator lbl_80136388;

TUnk80135084 *lbl_80135084 = TNULL;
TUnk80135084 *lbl_80135088 = TNULL;

typedef T2DynamicVector<TUnk7F006554> FileVector;
typedef T2DynamicVector<TUnk7F0065B4> CharacterVector;
typedef TStack<AKeyLibLoaderJob *, 256> KeyJobsStack;
typedef TStack<AMatLibLoaderJob *, 256> TextureJobsStack;
typedef TStack<TKeyframeLibrary *, 256> KeyLibsStack;
typedef TStack<ATextureLibrary *, 256> TexturesStack;
typedef TStack<AModelInstance *, 256> ModelsStack;

template <> TUnk7F0065B4 *CharacterVector::PushBack();
template <> TUnk7F006554 *FileVector::PushBack();
template <> void KeyJobsStack::Push(AKeyLibLoaderJob *const &a_rItem);
template <> AKeyLibLoaderJob *&KeyJobsStack::Top();
template <> void TextureJobsStack::Push(AMatLibLoaderJob *const &a_rItem);
template <> AMatLibLoaderJob *&TextureJobsStack::Top();
template <> void ModelsStack::Push(AModelInstance *const &a_rItem);
template <> AModelInstance *&ModelsStack::Top();
template <> TBOOL ModelsStack::IsEmpty() const;
template <> AModelInstance *&ModelsStack::Pop();
template <> TBOOL KeyLibsStack::IsEmpty() const;
template <> TKeyframeLibrary *&KeyLibsStack::Pop();
template <> TBOOL TexturesStack::IsEmpty() const;
template <> ATextureLibrary *&TexturesStack::Pop();
template <> TINT KeyJobsStack::Count() const;
template <> AKeyLibLoaderJob *&KeyJobsStack::AtUnsafe(TINT a_iIndex);
template <> TINT TextureJobsStack::Count() const;
template <> AMatLibLoaderJob *&TextureJobsStack::AtUnsafe(TINT a_iIndex);
template <> TINT ModelsStack::Count() const;
template <> AModelInstance *&ModelsStack::AtUnsafe(TINT a_iIndex);
template <> TBOOL KeyJobsStack::IsEmpty() const;
template <> AKeyLibLoaderJob *&KeyJobsStack::Pop();
template <> void KeyLibsStack::Push(TKeyframeLibrary *const &a_rItem);
template <> TBOOL TextureJobsStack::IsEmpty() const;
template <> AMatLibLoaderJob *&TextureJobsStack::Pop();
template <> void TexturesStack::Push(ATextureLibrary *const &a_rItem);

TUnk7F0065B4::TUnk7F0065B4() : m_aModels(&lbl_80136388, 0, 4), m_iNumModels(0)
{
}

TUnk80135084::TUnk80135084(TBOOL a_bCommon)
    : m_oKeyLibraryJobs(-1), m_oTextureJobs(-1), m_oKeyLibraries(-1), m_oTextures(-1), m_oModels(-1),
      m_aCharacters(&lbl_80136388, 4, 4), m_iNumCharacters(0)
{
    if (a_bCommon)
        lbl_80135088 = this;
    else
        lbl_80135084 = this;
}

TUnk80135084::~TUnk80135084()
{
    if (this == lbl_80135084)
        lbl_80135084 = TNULL;
    else if (this == lbl_80135088)
        lbl_80135088 = TNULL;
}

void TUnk80135084::LoadFileList(const TCHAR *a_szFolder)
{
    TString8 strList(a_szFolder);
    TString8 strFile;
    strList += "/FileList.txt";
    TFile *pFile = TFile::Create(TString8(strList.GetBuffer()), TFILEMODE_READ);
    if (pFile == TNULL)
        return;

    TCHAR szLine[256];
    TCHAR szMessage[256];
    while (pFile->Unk7F175478(szLine, sizeof(szLine))) {
        strFile.Format("%s%/%s", a_szFolder, szLine);
        if (IsKeyLibrary(szLine)) {
            if (HasKeyLibrary(szLine))
                fn_80007FF0(szMessage, "The file [%s] is being loaded twice, is it in Common already?", szLine);
            m_iNumCharacters++;
            TUnk7F0065B4 *pCharacter = m_aCharacters.PushBack();
            pCharacter->m_oKeyLibrary.m_szName = (TCHAR *)TMalloc(strFile.Length() + 1, g_apPoolBlocks[0], TNULL, -1);
            strcpy(pCharacter->m_oKeyLibrary.m_szName, strFile.GetBuffer());
        } else if (IsTextures(szLine)) {
            if (HasTextures(szLine))
                fn_80007FF0(szMessage, "The file [%s] is being loaded twice, is it in Common already?", szLine);
            TUnk7F0065B4 *pCharacter = &m_aCharacters.Data()[m_iNumCharacters - 1];
            pCharacter->m_oTextures.m_szName = (TCHAR *)TMalloc(strFile.Length() + 1, g_apPoolBlocks[0], TNULL, -1);
            strcpy(pCharacter->m_oTextures.m_szName, strFile.GetBuffer());
        } else if (IsModel(szLine)) {
            if (HasModel(szLine))
                fn_80007FF0(szMessage, "The file [%s] is being loaded twice, is it in Common already?", szLine);
            TUnk7F0065B4 *pCharacter = &m_aCharacters.Data()[m_iNumCharacters - 1];
            if (!Unk7F007474(pCharacter->m_oKeyLibrary.m_szName) || TUnk7F0B070C::ms_pSingleton->IsModelUsed(szLine)) {
                TUnk7F006554 *pModel = pCharacter->m_aModels.PushBack();
                pModel->m_szName = (TCHAR *)TMalloc(strFile.Length() + 1, g_apPoolBlocks[0], TNULL, -1);
                strcpy(pModel->m_szName, strFile.GetBuffer());
                pCharacter->m_iNumModels++;
            }
        }
    }
    pFile->Destroy();
}

TBOOL TUnk80135084::Load()
{
    if (m_iNumCharacters == 0)
        return TFALSE;

    AAssetStreaming *pStreaming = AAssetStreaming::ms_pSingleton;
    AModelFactory *pModelManager = AModelFactory::ms_pSingleton;
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        TUnk7F0065B4 &rCharacter = m_aCharacters[i];
        if (!rCharacter.m_oKeyLibrary.m_bLoading) {
            m_oKeyLibraryJobs.Push(static_cast<AKeyLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_KeyframeLibStream)));
            m_oKeyLibraryJobs.Top()->InitJob(rCharacter.m_oKeyLibrary.m_szName, TNULL);
            pStreaming->AddMainThreadJob(m_oKeyLibraryJobs.Top());
            rCharacter.m_oKeyLibrary.m_bLoading = TTRUE;
        }
        if (!rCharacter.m_oTextures.m_bLoading) {
            m_oTextureJobs.Push(static_cast<AMatLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_MatLib)));
            m_oTextureJobs.Top()->InitJob(rCharacter.m_oTextures.m_szName, new TTRB());
            pStreaming->AddMainThreadJob(m_oTextureJobs.Top());
            rCharacter.m_oTextures.m_bLoading = TTRUE;
        }
        TINT iNumModels = m_aCharacters.At(i).m_iNumModels;
        for (TINT j = 0; j < iNumModels; j++) {
            if (!rCharacter.m_aModels.At(j).m_bLoading) {
                if (Unk7F007474(rCharacter.m_oKeyLibrary.m_szName)) {
                    const TCHAR *szModel = TUnk7F0B070C::ms_pSingleton->GetBaseModel(rCharacter.m_aModels.At(j).m_szName);
                    m_oModels.Push(pModelManager->CreateInstance(rCharacter.m_aModels.At(j).m_szName, szModel, 0));
                } else {
                    m_oModels.Push(pModelManager->CreateInstance(rCharacter.m_aModels.At(j).m_szName, 0));
                }
                m_oModels.Top()->SetVisible(TFALSE);
                rCharacter.m_aModels.At(j).m_bLoading = TTRUE;
            }
        }
    }
    return TTRUE;
}

void TUnk80135084::Unk7F006C50()
{
    AModelFactory *pModelManager = AModelFactory::ms_pSingleton;
    while (!m_oModels.IsEmpty())
        pModelManager->DestroyInstance(m_oModels.Pop());

    TKeyframeLibraryManager *pKeyLibraries = &TRenderInterface::ms_pSingleton->m_oKeyframeLibraryManager;
    while (!m_oKeyLibraries.IsEmpty())
        pKeyLibraries->UnloadLibrary(m_oKeyLibraries.Pop());

    ATextureLibraryManager *pTextures = ATextureLibraryManager::ms_pSingleton;
    while (!m_oTextures.IsEmpty())
        pTextures->DestroyLibrary(m_oTextures.Pop());

    m_oTRB.Close();
}

TBOOL TUnk80135084::IsLoading(TFLOAT a_fDeltaTime)
{
    TINT i;
    for (i = 0; i < m_oKeyLibraryJobs.Count(); i++) {
        if (!m_oKeyLibraryJobs.AtUnsafe(i)->IsFinished())
            return TTRUE;
    }
    for (i = 0; i < m_oTextureJobs.Count(); i++) {
        if (!m_oTextureJobs.AtUnsafe(i)->IsFinished())
            return TTRUE;
    }
    for (i = 0; i < m_oModels.Count(); i++) {
        if (!(m_oModels.AtUnsafe(i)->m_pUnk44->m_uiFlags & 2))
            return TTRUE;
    }

    AAssetStreaming *pStreaming = AAssetStreaming::ms_pSingleton;
    while (!m_oKeyLibraryJobs.IsEmpty()) {
        AKeyLibLoaderJob *pJob = m_oKeyLibraryJobs.Pop();
        TKeyframeLibrary *pLibrary = pJob->m_oStreamJob.m_pLibrary;
        m_oKeyLibraries.Push(pLibrary);
        pStreaming->FreeJob(pJob);
    }
    while (!m_oTextureJobs.IsEmpty()) {
        AMatLibLoaderJob *pJob = m_oTextureJobs.Pop();
        ATextureLibrary *pLibrary = pJob->m_pLibrary;
        m_oTextures.Push(pLibrary);
        pStreaming->FreeJob(pJob);
    }
    return TFALSE;
}

TBOOL TUnk80135084::IsKeyLibrary(const TCHAR *a_szFile)
{
    TINT iLength = TStringManager::String8Length(a_szFile);
    return a_szFile[iLength - 3] == 't' && a_szFile[iLength - 2] == 'k' && a_szFile[iLength - 1] == 'l';
}

TBOOL TUnk80135084::IsTextures(const TCHAR *a_szFile)
{
    TINT iLength = TStringManager::String8Length(a_szFile);
    return a_szFile[iLength - 3] == 't' && a_szFile[iLength - 2] == 't' && a_szFile[iLength - 1] == 'l';
}

TBOOL TUnk80135084::IsModel(const TCHAR *a_szFile)
{
    TINT iLength = TStringManager::String8Length(a_szFile);
    return a_szFile[iLength - 3] == 't' && a_szFile[iLength - 2] == 'r' && a_szFile[iLength - 1] == 'b';
}

TBOOL TUnk80135084::LoadModel(const TCHAR *a_szModel)
{
    AAssetStreaming *pStreaming = AAssetStreaming::ms_pSingleton;
    AModelFactory *pModelManager = AModelFactory::ms_pSingleton;
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        TUnk7F0065B4 &rCharacter = m_aCharacters.At(i);
        TINT iNumModels = rCharacter.m_iNumModels;
        for (TINT j = 0; j < iNumModels; j++) {
            TBOOL bFound = IsSameModel(a_szModel, rCharacter.m_aModels.At(j).m_szName);
            if (bFound == TTRUE) {
                if (!rCharacter.m_oKeyLibrary.m_bLoading) {
                    m_oKeyLibraryJobs.Push(static_cast<AKeyLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_KeyframeLibStream)));
                    m_oKeyLibraryJobs.Top()->InitJob(rCharacter.m_oKeyLibrary.m_szName, TNULL);
                    pStreaming->AddMainThreadJob(m_oKeyLibraryJobs.Top());
                    rCharacter.m_oKeyLibrary.m_bLoading = bFound;
                }
                if (!rCharacter.m_oTextures.m_bLoading) {
                    m_oTextureJobs.Push(static_cast<AMatLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_MatLib)));
                    m_oTextureJobs.Top()->InitJob(rCharacter.m_oTextures.m_szName, new TTRB());
                    pStreaming->AddMainThreadJob(m_oTextureJobs.Top());
                    rCharacter.m_oTextures.m_bLoading = bFound;
                }
                if (!rCharacter.m_aModels.At(j).m_bLoading) {
                    const TCHAR *szModel = TUnk7F0B070C::ms_pSingleton->GetBaseModel(rCharacter.m_aModels.At(j).m_szName);
                    m_oModels.Push(pModelManager->CreateInstance(rCharacter.m_aModels.At(j).m_szName, szModel, 0));
                    m_oModels.Top()->SetVisible(TFALSE);
                    rCharacter.m_aModels.At(j).m_bLoading = bFound;
                }
                return TTRUE;
            }
        }
    }
    return TFALSE;
}

TBOOL TUnk80135084::IsSameModel(const TCHAR *a_szModel, const TCHAR *a_szFile)
{
    return TStringManager::String8CompareNoCase(a_szModel, TUnk7F0B070C::ms_pSingleton->GetBaseModel(a_szFile)) == 0;
}

TBOOL TUnk80135084::HasModel(const TCHAR *a_szFile)
{
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        for (TINT j = 0; j < m_aCharacters.At(i).m_iNumModels; j++) {
            const TCHAR *szPath = m_aCharacters[i].m_aModels.At(j).m_szName;
            const TCHAR *szSlash = szPath;
            const TCHAR *szFile = szPath;
            if (szPath != TNULL && strlen(szPath) != 0) {
                // The part after the last slash.
                while ((szSlash = TStringManager::String8FindChar(szSlash, '/')) != TNULL) {
                    szFile = szSlash + 1;
                    szSlash = szFile;
                }
                if (stricmp(szFile, a_szFile) == 0)
                    return TTRUE;
            }
        }
    }
    return TFALSE;
}

TBOOL TUnk80135084::HasTextures(const TCHAR *a_szFile)
{
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        const TCHAR *szPath = m_aCharacters.At(i).m_oTextures.m_szName;
        const TCHAR *szSlash = szPath;
        const TCHAR *szFile = szPath;
        if (szPath != TNULL && strlen(szPath) != 0) {
            // The part after the last slash.
            while ((szSlash = TStringManager::String8FindChar(szSlash, '/')) != TNULL) {
                szFile = szSlash + 1;
                szSlash = szFile;
            }
            if (stricmp(szFile, a_szFile) == 0)
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL TUnk80135084::HasKeyLibrary(const TCHAR *a_szFile)
{
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        const TCHAR *szPath = m_aCharacters.At(i).m_oKeyLibrary.m_szName;
        const TCHAR *szSlash = szPath;
        const TCHAR *szFile = szPath;
        if (szPath != TNULL && strlen(szPath) != 0) {
            // The part after the last slash.
            while ((szSlash = TStringManager::String8FindChar(szSlash, '/')) != TNULL) {
                szFile = szSlash + 1;
                szSlash = szFile;
            }
            if (stricmp(szFile, a_szFile) == 0)
                return TTRUE;
        }
    }
    return TFALSE;
}

TBOOL Unk7F007474(const TCHAR *a_szFile)
{
    TBOOL bResult = TFALSE;
    if (TStringManager::String8FindString(a_szFile, "avatars") || TStringManager::String8FindString(a_szFile, "players"))
        bResult = TTRUE;
    return bResult;
}

template <> void FileVector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F006554 *)m_poElements + i)->~TUnk7F006554();
    m_iNumElements = 0;
}

template <> void CharacterVector::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        ((TUnk7F0065B4 *)m_poElements + i)->~TUnk7F0065B4();
    m_iNumElements = 0;
}

template <> TUnk7F0065B4 *CharacterVector::PushBack()
{
    Grow(1, sizeof(TUnk7F0065B4));
    new (&((TUnk7F0065B4 *)m_poElements)[m_iNumElements]) TUnk7F0065B4();
    return &((TUnk7F0065B4 *)m_poElements)[m_iNumElements++];
}

template <> TUnk7F006554 *FileVector::PushBack()
{
    Grow(1, sizeof(TUnk7F006554));
    new (&((TUnk7F006554 *)m_poElements)[m_iNumElements]) TUnk7F006554();
    return &((TUnk7F006554 *)m_poElements)[m_iNumElements++];
}

template <> void KeyJobsStack::Push(AKeyLibLoaderJob *const &a_rItem)
{
    m_iTop++;
    if (m_iTop >= 256)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <> AKeyLibLoaderJob *&KeyJobsStack::Top()
{
    return m_aItems[m_iTop];
}

template <> void TextureJobsStack::Push(AMatLibLoaderJob *const &a_rItem)
{
    m_iTop++;
    if (m_iTop >= 256)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <> AMatLibLoaderJob *&TextureJobsStack::Top()
{
    return m_aItems[m_iTop];
}

template <> void ModelsStack::Push(AModelInstance *const &a_rItem)
{
    m_iTop++;
    if (m_iTop >= 256)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <> AModelInstance *&ModelsStack::Top()
{
    return m_aItems[m_iTop];
}

template <> TBOOL ModelsStack::IsEmpty() const
{
    return m_iTop < 0;
}

template <> AModelInstance *&ModelsStack::Pop()
{
    return m_aItems[m_iTop--];
}

template <> TBOOL KeyLibsStack::IsEmpty() const
{
    return m_iTop < 0;
}

template <> TKeyframeLibrary *&KeyLibsStack::Pop()
{
    return m_aItems[m_iTop--];
}

template <> TBOOL TexturesStack::IsEmpty() const
{
    return m_iTop < 0;
}

template <> ATextureLibrary *&TexturesStack::Pop()
{
    return m_aItems[m_iTop--];
}

template <> TINT KeyJobsStack::Count() const
{
    return m_iTop + 1;
}

template <> AKeyLibLoaderJob *&KeyJobsStack::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <> TINT TextureJobsStack::Count() const
{
    return m_iTop + 1;
}

template <> AMatLibLoaderJob *&TextureJobsStack::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <> TINT ModelsStack::Count() const
{
    return m_iTop + 1;
}

template <> AModelInstance *&ModelsStack::AtUnsafe(TINT a_iIndex)
{
    return m_aItems[a_iIndex];
}

template <> TBOOL KeyJobsStack::IsEmpty() const
{
    return m_iTop < 0;
}

template <> AKeyLibLoaderJob *&KeyJobsStack::Pop()
{
    return m_aItems[m_iTop--];
}

template <> void KeyLibsStack::Push(TKeyframeLibrary *const &a_rItem)
{
    m_iTop++;
    if (m_iTop >= 256)
        return;
    m_aItems[m_iTop] = a_rItem;
}

template <> TBOOL TextureJobsStack::IsEmpty() const
{
    return m_iTop < 0;
}

template <> AMatLibLoaderJob *&TextureJobsStack::Pop()
{
    return m_aItems[m_iTop--];
}

template <> void TexturesStack::Push(ATextureLibrary *const &a_rItem)
{
    m_iTop++;
    if (m_iTop >= 256)
        return;
    m_aItems[m_iTop] = a_rItem;
}
