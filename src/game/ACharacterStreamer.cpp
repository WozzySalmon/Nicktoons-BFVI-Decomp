// The characters that are always loaded, and those of the level.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/ACharacterStreamer.h"
#include "game/AAssetStreaming.h"
#include "game/ATextureLibraryManager.h"
#include "game/ACostumeManager.h"
#include "game/ACharacterLoader.h"
#include "toshi/TFile.h"
#include "toshi/TKeyframeLibraryManager.h"
#include "game/AModelFactory.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TStringManager.h"
#include "string.h"

extern "C" int fn_80007FF0(char *a_szBuffer, const char *a_szFormat, ...); // sprintf

ACharacterStreamer *g_pLevelStreamer = TNULL;
ACharacterStreamer *g_pCommonStreamer = TNULL;

ACharacterStreamer::ACharacterStreamer(TBOOL a_bCommon) : m_pKeyLibraryJob(TNULL), m_pTRBJob(TNULL), m_iUnused8(-1)
{
    m_iNumCharacters = 0;
    m_iCurrent = 0;
    m_eState = STATE_None;
    if (a_bCommon)
        g_pCommonStreamer = this;
    else
        g_pLevelStreamer = this;
}

ACharacterStreamer::~ACharacterStreamer()
{
    if (this == g_pLevelStreamer)
        g_pLevelStreamer = TNULL;
    else if (this == g_pCommonStreamer)
        g_pCommonStreamer = TNULL;
}

void ACharacterStreamer::ReadFileList(const TCHAR *a_szFolder)
{
    TString8 strList(a_szFolder);
    TString8 strFile;
    strList += "/FileList.txt";
    TFile *pFile = TFile::Create(TString8(strList.GetBuffer()), TFILEMODE_READ);
    if (pFile == TNULL)
        return;

    ACharacterStreamerFiles *pCharacter = TNULL;
    TCHAR szLine[256];
    TCHAR szMessage[256];
    while (pFile->ReadLine(szLine, sizeof(szLine))) {
        strFile.Format("%s%/%s", a_szFolder, szLine);
        if (IsKeyLibrary(szLine)) {
            pCharacter = &m_aCharacters[m_iNumCharacters++];
            if (HasKeyLibrary(szLine))
                fn_80007FF0(szMessage, "The file [%s] is being loaded twice, is it in Common already?", szLine);
            pCharacter->m_strKeyLibrary = strFile;
            pCharacter->m_iNumModels = 0;
        } else if (IsTextures(szLine)) {
            if (HasTextures(szLine))
                fn_80007FF0(szMessage, "The file [%s] is being loaded twice, is it in Common already?", szLine);
            pCharacter->m_strTextures = strFile;
        } else if (IsModel(szLine)) {
            if (HasModel(szLine))
                fn_80007FF0(szMessage, "The model [%s] is being loaded twice, is it in Common already?", szLine);
            if (!IsPlayerFile(pCharacter->m_strKeyLibrary) || ACostumeManager::ms_pSingleton->IsModelUsed(szLine))
                pCharacter->m_astrModels[pCharacter->m_iNumModels++] = strFile;
        }
    }
    pFile->Destroy();
}

TBOOL ACharacterStreamer::StartLoading()
{
    m_eState = STATE_StartKeyLibrary;
    m_iCurrent = 0;
    return TTRUE;
}

void ACharacterStreamer::Unload()
{
    TKeyframeLibraryManager *pKeyLibraries = &TRenderInterface::ms_pSingleton->m_oKeyframeLibraryManager;
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        ACharacterStreamerFiles &rCharacter = m_aCharacters[i];
        ATextureLibraryManager::ms_pSingleton->DestroyLibrary(rCharacter.m_pTextures);
        TBOOL bPlayer = IsPlayerFile(rCharacter.m_strKeyLibrary);
        for (TINT j = 0; j < rCharacter.m_iNumModels; j++) {
            const TCHAR *szModel;
            if (bPlayer)
                szModel = ACostumeManager::ms_pSingleton->GetBaseModel(rCharacter.m_astrModels[j]);
            else
                szModel = rCharacter.m_astrModels[j].GetBuffer();
            AModelFactory::ms_pSingleton->RemoveModel(szModel);
        }
        rCharacter.m_iNumModels = 0;
        pKeyLibraries->UnloadLibrary(rCharacter.m_pKeyLibrary);
    }
    m_iNumCharacters = 0;
}

const TCHAR *ACharacterStreamer::GetName(const TCHAR *a_szFile)
{
    static TCHAR s_szName[0x100];

    TString8 strFile(a_szFile);
    TINT iSlash = strFile.FindReverse('/');
    if (iSlash < 0) {
        iSlash = strFile.FindReverse('\\');
        if (iSlash < 0)
            iSlash = -1;
    }
    TINT iEnd = strFile.Find(".");
    iSlash++;
    TString8 strName = strFile.Mid(iSlash, iEnd - iSlash);
    strName.MakeLower();
    strcpy(s_szName, strName.GetBuffer());
    return s_szName;
}

TBOOL ACharacterStreamer::UpdateLoading(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_StartKeyLibrary: {
        AAssetStreaming *pStreaming = AAssetStreaming::ms_pSingleton;
        m_pKeyLibraryJob = static_cast<AKeyLibLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_KeyframeLibStream));
        m_pKeyLibraryJob->InitJob(m_aCharacters[m_iCurrent].m_strKeyLibrary.GetBuffer(), TNULL);
        pStreaming->AddMainThreadJob(m_pKeyLibraryJob);
        m_eState = STATE_LoadKeyLibrary;
        break;
    }
    case STATE_LoadKeyLibrary:
        if (m_pKeyLibraryJob->IsFinished()) {
            m_aCharacters[m_iCurrent].m_pKeyLibrary = m_pKeyLibraryJob->m_oStreamJob.m_pLibrary;
            AAssetStreaming::ms_pSingleton->FreeJob(m_pKeyLibraryJob);
            m_pKeyLibraryJob = TNULL;
            m_eState = STATE_StartTRB;
        }
        break;
    case STATE_StartTRB: {
        AAssetStreaming *pStreaming = AAssetStreaming::ms_pSingleton;
        m_pTRBJob = static_cast<ATRBLoaderJob *>(pStreaming->GetJob(AMainThreadJob::TYPE_TRB));
        m_aCharacters[m_iCurrent].m_pTRB = new TTRB();
        // Everything is in one file, with the name of the animations' one.
        TString8 strFile(m_aCharacters[m_iCurrent].m_strKeyLibrary);
        TINT iEnd = strFile.Find(".tkl");
        strFile[iEnd + 1] = 't';
        strFile[iEnd + 2] = 'r';
        strFile[iEnd + 3] = 'j';
        m_pTRBJob->InitJob(m_aCharacters[m_iCurrent].m_pTRB, strFile.GetBuffer());
        pStreaming->AddMainThreadJob(m_pTRBJob);
        m_eState = STATE_LoadTRB;
        break;
    }
    case STATE_LoadTRB:
        if (m_pTRBJob->IsFinished()) {
            AAssetStreaming::ms_pSingleton->FreeJob(m_pTRBJob);
            m_pTRBJob = TNULL;
            m_eState = STATE_Create;
        }
        break;
    case STATE_Create: {
        ATextureLibraryManager::ms_szPrefix = GetName(m_aCharacters[m_iCurrent].m_strTextures);
        m_aCharacters[m_iCurrent].m_pTextures = ATextureLibraryManager::ms_pSingleton->CreateLibraryFromTRB(m_aCharacters[m_iCurrent].m_pTRB);
        ATextureLibraryManager::ms_szPrefix = TNULL;

        TBOOL bPlayer = IsPlayerFile(m_aCharacters[m_iCurrent].m_strKeyLibrary);
        for (TINT i = 0; i < m_aCharacters[m_iCurrent].m_iNumModels; i++) {
            const TCHAR *szModel;
            if (bPlayer)
                szModel = ACostumeManager::ms_pSingleton->GetBaseModel(m_aCharacters[m_iCurrent].m_astrModels[i]);
            else
                szModel = m_aCharacters[m_iCurrent].m_astrModels[i].GetBuffer();
            AModelFactory::ms_pSingleton->AddModel(GetName(m_aCharacters[m_iCurrent].m_astrModels[i]), szModel, m_aCharacters[m_iCurrent].m_pTRB);
        }

        m_iCurrent++;
        if (m_iCurrent >= m_iNumCharacters)
            m_eState = STATE_Done;
        else
            m_eState = STATE_StartKeyLibrary;
        break;
    }
    case STATE_None:
        break;
    case STATE_Done:
    default:
        return TFALSE;
    }
    return TTRUE;
}

TBOOL ACharacterStreamer::IsKeyLibrary(const TCHAR *a_szFile)
{
    TINT iLength = TStringManager::String8Length(a_szFile);
    return a_szFile[iLength - 3] == 't' && a_szFile[iLength - 2] == 'k' && a_szFile[iLength - 1] == 'l';
}

TBOOL ACharacterStreamer::IsTextures(const TCHAR *a_szFile)
{
    TINT iLength = TStringManager::String8Length(a_szFile);
    return a_szFile[iLength - 3] == 't' && a_szFile[iLength - 2] == 't' && a_szFile[iLength - 1] == 'l';
}

TBOOL ACharacterStreamer::IsModel(const TCHAR *a_szFile)
{
    TINT iLength = TStringManager::String8Length(a_szFile);
    return a_szFile[iLength - 3] == 't' && a_szFile[iLength - 2] == 'r' && a_szFile[iLength - 1] == 'b';
}

TBOOL ACharacterStreamer::HasModel(const TCHAR *a_szFile)
{
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        for (TINT j = 0; j < m_aCharacters[i].m_iNumModels; j++) {
            const TCHAR *szSlash = m_aCharacters[i].m_astrModels[j].GetBuffer();
            const TCHAR *szPath = szSlash;
            const TCHAR *szFile = szSlash;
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

TBOOL ACharacterStreamer::HasTextures(const TCHAR *a_szFile)
{
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        const TCHAR *szPath = m_aCharacters[i].m_strTextures;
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

TBOOL ACharacterStreamer::HasKeyLibrary(const TCHAR *a_szFile)
{
    for (TINT i = 0; i < m_iNumCharacters; i++) {
        const TCHAR *szPath = m_aCharacters[i].m_strKeyLibrary;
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
