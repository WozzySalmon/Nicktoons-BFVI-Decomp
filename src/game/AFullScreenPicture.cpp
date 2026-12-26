// A picture that fills the screen.
#include "dolphin/gxenum.h"
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "game/A2GUIMaterial.h"
#include "game/AAssetStreaming.h"
#include "game/ATextureLibraryManager.h"
#include "game/AFullScreenPicture.h"
#include "toshi/TTextureResourceHAL.h"
#include "game/PoolBlocks.h"
#include "toshi/T2GUI.h"

// Never set: with 1 the libraries with "16" in their names are loaded.
TINT g_iUse16BitPictures = 0;
TFLOAT g_fPictureOffsetX = 0.0f;
TFLOAT g_fPictureOffsetY = 0.0f;

// The sizes of the textures; the last row is only used to 192 of its 256.
extern const TINT g_aiPictureColumnWidths[AFullScreenPicture::NUM_COLUMNS] = { 256, 256, 128 };
static const TINT s_aiRowHeights[AFullScreenPicture::NUM_ROWS] = { 256, 192 };

AFullScreenPicture::AFullScreenPicture()
    : m_pLibrary(TNULL), m_pJob(TNULL), m_eState(STATE_Idle)
{
    TUtil::MemClear(m_apPictures, sizeof(m_apPictures));
}

AFullScreenPicture::~AFullScreenPicture()
{
    Unload();
}

void AFullScreenPicture::SetPicture(const TCHAR *a_szName, TBOOL a_bInBackground)
{
    Unload();
    TStringManager::String8Copy(m_szName, a_szName, sizeof(m_szName));
    if (!a_bInBackground) {
        ATextureLibraryManager::ms_pSingleton->m_bUnused1C = TFALSE;
        LoadLibrary(a_szName, TFALSE);
        CreatePictures();
        ATextureLibraryManager::ms_pSingleton->m_bUnused1C = TTRUE;
        m_eState = STATE_Idle;
    } else {
        m_eState = STATE_Waiting;
    }
}

void AFullScreenPicture::Unload()
{
    for (TINT i = 0; i < NUM_ROWS * NUM_COLUMNS; i++) {
        if (m_apPictures[i]) {
            g_pGUI->GetRenderer()->DestroyMaterial(m_apPictures[i]->m_pMaterial);
            m_apPictures[i]->RemoveSelf();
            delete m_apPictures[i];
            m_apPictures[i] = TNULL;
        }
    }
    if (m_pJob) {
        AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
        m_pJob = TNULL;
    }
    if (m_pLibrary) {
        ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_pLibrary);
        m_pLibrary = TNULL;
    }
}

void AFullScreenPicture::LoadLibrary(const TCHAR *a_szName, TBOOL a_bInBackground)
{
    TString8 strSuffix("16");
    TString8 strName(a_szName);
    ATextureLibraryManager *pLibraries = ATextureLibraryManager::ms_pSingleton;
    TCHAR szPath[0x100];
    if (g_iUse16BitPictures == 1) {
        TINT iDot = strName.FindReverse('.', -1);
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s%s%s.ttl", strName.Mid(0, iDot).GetBuffer(),
                                      strSuffix.GetBuffer(), strName.Mid(iDot, strName.Length()).GetBuffer());
    } else {
        TStringManager::String8Format(szPath, sizeof(szPath), "data/matlibs/%s.ttl", strName.GetBuffer());
    }

    if (a_bInBackground == TTRUE) {
        m_pJob = static_cast<AMatLibLoaderJob *>(AAssetStreaming::ms_pSingleton->GetJob(AMainThreadJob::TYPE_MatLib));
        m_pJob->InitJob(szPath, new TTRB());
        AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_pJob);
    } else {
        m_pLibrary = pLibraries->LoadLibrary(szPath);
    }
}

void AFullScreenPicture::Tick(TFLOAT a_fDeltaTime)
{
    switch (m_eState) {
    case STATE_Idle:
        break;
    case STATE_Waiting:
        LoadLibrary(m_szName, TTRUE);
        m_eState = STATE_Loading;
        break;
    case STATE_Loading:
        if (m_pJob->IsFinished() == TTRUE) {
            m_pLibrary = m_pJob->m_pLibrary;
            AAssetStreaming::ms_pSingleton->FreeJob(m_pJob);
            m_pJob = TNULL;
            CreatePictures();
            m_eState = STATE_Idle;
        }
        break;
    }
    T2GUIElement::Tick(a_fDeltaTime);
}

void AFullScreenPicture::CreatePictures()
{
    SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_TOPLEFT);
    TINT iY = 0;
    TINT iPicture = 0;
    TString8 strTexture;
    TFLOAT fWidth, fHeight;
    g_pGUI->GetRootElement()->GetDimensions(fWidth, fHeight);
    SetDimensions(fWidth, fHeight);
    TFLOAT fTotalHeight = 0.0f;
    TFLOAT fTotalWidth = 0.0f;
    for (TINT i = 0; i < NUM_ROWS; i++)
        fTotalHeight += s_aiRowHeights[i];
    for (TINT i = 0; i < NUM_COLUMNS; i++)
        fTotalWidth += g_aiPictureColumnWidths[i];
    for (TINT iRow = 0; iRow < NUM_ROWS; iRow++) {
        TINT iHeight = TMath::Round(fHeight * (s_aiRowHeights[iRow] / fTotalHeight));
        TINT iX = 0;
        for (TINT iColumn = 0; iColumn < NUM_COLUMNS; iColumn++) {
            TINT iWidth = TMath::Round(fWidth * (g_aiPictureColumnWidths[iColumn] / fTotalWidth));
            strTexture.Format("%s_%d.tga", m_szName, iPicture + 1);
            m_apPictures[iPicture] = new (g_apPoolBlocks[0]) T2GUIPolygon();
            m_apPictures[iPicture]->CreateBuffers(4);
            m_apPictures[iPicture]->SetAnchors(T2GUIATTACHMENT_TOPLEFT, T2GUIATTACHMENT_MIDDLECENTER);
            A2GUIMaterial *pMaterial =
                (A2GUIMaterial *)g_pGUI->GetRenderer()->CreateMaterial(strTexture.GetBuffer());
            pMaterial->SetBlendMode(1);
            m_apPictures[iPicture]->m_pMaterial = (T2GUIMaterial *)pMaterial;
            ((TTextureResourceHAL *)pMaterial->m_pTextures[0])->SetWrap(GX_CLAMP, GX_CLAMP);
            TFLOAT fV = 1.0f;
            TVector2 *pUVs = m_apPictures[iPicture]->m_pUVs;
            if (iRow > 0)
                fV = 0.75f;
            pUVs[0].Set(0.0f, 0.0f);
            pUVs[1].Set(1.0f, 0.0f);
            pUVs[2].Set(0.0f, fV);
            pUVs[3].Set(1.0f, fV);
            TINT iRight = iX + iWidth;
            TFLOAT fLeft = iX - g_fPictureOffsetX;
            TFLOAT fTop = iY - g_fPictureOffsetY;
            TFLOAT fRight = iRight;
            TINT iBottom = iY + iHeight;
            TFLOAT fBottom = iBottom;
            TVector2 *pPoints = m_apPictures[iPicture]->m_pPoints;
            pPoints[0].Set(fLeft, fTop);
            pPoints[1].Set(fRight, fTop);
            pPoints[2].Set(fLeft, fBottom);
            pPoints[3].Set(fRight, fBottom);
            AddChildTail(m_apPictures[iPicture]);
            iX = iRight;
            iPicture++;
        }
        iY += iHeight;
    }
}
