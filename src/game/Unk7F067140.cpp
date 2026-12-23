// The GUI's manager.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "toshi/TString8.h"
#include "toshi/TTRB.h"
#include "toshi/TUtil.h"
#include "game/AAssetStreaming.h"
#include "game/ARenderer.h"
#include "game/ATextureLibraryManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/TUnk7F0748AC.h"
#include "game/TUnk7F18BD34.h"
#include "game/TUnk80135224.h"
#include "game/TUnk80135760.h"

TUnk80135224 *TUnk80135224::ms_pSingleton = TNULL;

// The margins of the screens.
TINT lbl_80135228 = 16;
TINT lbl_8013522C = 16;
TINT lbl_80135230 = 16;
TINT lbl_80135234 = 16;

const TCHAR *lbl_8007C3D8[TUnk80135224::NUM_LIBRARIES] = {
    "data/matlibs/GUI_Fonts.ttl",
    "data/matlibs/GUI_Dialogs.ttl",
    "data/matlibs/GUI_InGame.ttl",
    "data/matlibs/GUI_Pickups.ttl",
    "data/matlibs/GUI_Salvage.ttl",
    "data/matlibs/GUI_Medals.ttl",
};

TUnk80135224::TUnk80135224()
    : m_pViewportLines(TNULL), m_pRootElement(TNULL), m_pTRB(TNULL), m_pUnk58(TNULL)
{
    TUtil::MemClear(m_apLibraries, sizeof(m_apLibraries));
    for (TINT i = 0; i < NUM_LIBRARIES; i++) {
        m_aJobs[i].m_bLoading = TFALSE;
        m_aJobs[i].m_pJob = new AMatLibLoaderJob();
    }
    m_pViewportLines = new TUnk7F0748AC(ARenderer::ms_pSingleton->m_pViewportManager);
    lbl_80135760->GetRootElement()->AddChildTail(m_pViewportLines);
    CreateRootElement();
    Unk7F18C6E4(0xFD);
}

TUnk80135224::~TUnk80135224()
{
    UnloadTRB();
    if (m_pViewportLines)
        delete m_pViewportLines;
    for (TINT i = 0; i < NUM_LIBRARIES; i++) {
        if (m_aJobs[i].m_pJob)
            delete m_aJobs[i].m_pJob;
    }
    if (m_pRootElement) {
        m_pRootElement->RemoveSelf();
        delete m_pRootElement;
        m_pRootElement = TNULL;
    }
}

void TUnk80135224::LoadTRB()
{
    TString8 strFile("data/gui/guimanagerdata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strFile.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pUnk58 = static_cast<TUnk80135224Data *>(m_pTRB->GetSymbolAddress("Main"));
}

void TUnk80135224::UnloadTRB()
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pUnk58 = TNULL;
}

void TUnk80135224::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < NUM_LIBRARIES; i++) {
        if (m_aJobs[i].m_bLoading && m_aJobs[i].m_pJob->IsFinished()) {
            m_apLibraries[i] = m_aJobs[i].m_pJob->m_pLibrary;
            m_aJobs[i].m_bLoading = TFALSE;
            T2GUITextureSectionManager::UpdateMaterials();
        }
    }
}

void TUnk80135224::LoadLibrary(TINT a_iLibrary)
{
    m_aJobs[a_iLibrary].m_pJob->InitJob(lbl_8007C3D8[a_iLibrary], new TTRB());
    m_aJobs[a_iLibrary].m_bLoading = TTRUE;
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_aJobs[a_iLibrary].m_pJob);
}

void TUnk80135224::UnloadLibrary(TINT a_iLibrary)
{
    if (m_apLibraries[a_iLibrary]) {
        ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_apLibraries[a_iLibrary]);
        m_apLibraries[a_iLibrary] = TNULL;
        T2GUITextureSectionManager::UpdateMaterials();
    }
}

void TUnk80135224::CreateRootElement()
{
    m_pRootElement = new TUnk7F18BD34();
    m_pRootElement->SetVisible(TTRUE);
    m_pRootElement->SetAnchors(4, 4);
    TUnk7F18BD34 *pRoot = lbl_80135760->GetRootElement();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pRootElement->SetDimensions(fWidth - (TFLOAT)lbl_8013522C - (TFLOAT)lbl_80135230,
                                  fHeight - (TFLOAT)lbl_80135228 - (TFLOAT)lbl_80135234);
    pRoot->AddChildTail(m_pRootElement);
    m_pRootElement->SetUnk50(0xFD);
}

TUnk7F18BD34 *TUnk80135224::GetRootElement()
{
    return m_pRootElement;
}

void TUnk80135224::ShowViewportLines(TBOOL a_bShow)
{
    m_pViewportLines->SetVisible(a_bShow);
}
