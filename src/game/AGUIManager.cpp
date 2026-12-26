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
#include "toshi/T2GUITextureSectionManager.h"
#include "game/AViewportBorders.h"
#include "toshi/T2GUIElement.h"
#include "game/AGUIManager.h"
#include "toshi/T2GUI.h"

AGUIManager *AGUIManager::ms_pSingleton = TNULL;

// The margins of the screens.
TINT g_iSafeAreaTop = 16;
TINT g_iSafeAreaLeft = 16;
TINT g_iSafeAreaRight = 16;
TINT g_iSafeAreaBottom = 16;

const TCHAR *g_apszGUILibraries[AGUIManager::NUM_LIBRARIES] = {
    "data/matlibs/GUI_Fonts.ttl",
    "data/matlibs/GUI_Dialogs.ttl",
    "data/matlibs/GUI_InGame.ttl",
    "data/matlibs/GUI_Pickups.ttl",
    "data/matlibs/GUI_Salvage.ttl",
    "data/matlibs/GUI_Medals.ttl",
};

AGUIManager::AGUIManager()
    : m_pViewportLines(TNULL), m_pRootElement(TNULL), m_pTRB(TNULL), m_pData(TNULL)
{
    TUtil::MemClear(m_apLibraries, sizeof(m_apLibraries));
    for (TINT i = 0; i < NUM_LIBRARIES; i++) {
        m_aJobs[i].m_bLoading = TFALSE;
        m_aJobs[i].m_pJob = new AMatLibLoaderJob();
    }
    m_pViewportLines = new AViewportBorders(ARenderer::ms_pSingleton->m_pViewportManager);
    g_pGUI->GetRootElement()->AddChildTail(m_pViewportLines);
    CreateSafeArea();
    SetRenderMask(0xFD);
}

AGUIManager::~AGUIManager()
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

void AGUIManager::LoadTRB()
{
    TString8 strFile("data/gui/guimanagerdata.trb");
    m_pTRB = new TTRB();
    if (m_pTRB->Load(strFile.GetBuffer(), 0) != TTRB::ERROR_OK)
        return;
    m_pData = static_cast<AGUIManagerData *>(m_pTRB->GetSymbolAddress("Main"));
}

void AGUIManager::UnloadTRB()
{
    if (m_pTRB)
        delete m_pTRB;
    m_pTRB = TNULL;
    m_pData = TNULL;
}

void AGUIManager::Update(TFLOAT a_fDeltaTime)
{
    for (TINT i = 0; i < NUM_LIBRARIES; i++) {
        if (m_aJobs[i].m_bLoading && m_aJobs[i].m_pJob->IsFinished()) {
            m_apLibraries[i] = m_aJobs[i].m_pJob->m_pLibrary;
            m_aJobs[i].m_bLoading = TFALSE;
            T2GUITextureSectionManager::UpdateMaterials();
        }
    }
}

void AGUIManager::LoadLibrary(TINT a_iLibrary)
{
    m_aJobs[a_iLibrary].m_pJob->InitJob(g_apszGUILibraries[a_iLibrary], new TTRB());
    m_aJobs[a_iLibrary].m_bLoading = TTRUE;
    AAssetStreaming::ms_pSingleton->AddMainThreadJob(m_aJobs[a_iLibrary].m_pJob);
}

void AGUIManager::UnloadLibrary(TINT a_iLibrary)
{
    if (m_apLibraries[a_iLibrary]) {
        ATextureLibraryManager::ms_pSingleton->DestroyLibrary(m_apLibraries[a_iLibrary]);
        m_apLibraries[a_iLibrary] = TNULL;
        T2GUITextureSectionManager::UpdateMaterials();
    }
}

void AGUIManager::CreateSafeArea()
{
    m_pRootElement = new T2GUIElement();
    m_pRootElement->SetVisible(TTRUE);
    m_pRootElement->SetAnchors(T2GUIATTACHMENT_MIDDLECENTER, T2GUIATTACHMENT_MIDDLECENTER);
    T2GUIElement *pRoot = g_pGUI->GetRootElement();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pRootElement->SetDimensions(fWidth - (TFLOAT)g_iSafeAreaLeft - (TFLOAT)g_iSafeAreaRight,
                                  fHeight - (TFLOAT)g_iSafeAreaTop - (TFLOAT)g_iSafeAreaBottom);
    pRoot->AddChildTail(m_pRootElement);
    m_pRootElement->SetGroups(0xFD);
}

T2GUIElement *AGUIManager::GetSafeArea()
{
    return m_pRootElement;
}

void AGUIManager::ShowViewportLines(TBOOL a_bShow)
{
    m_pViewportLines->SetVisible(a_bShow);
}
