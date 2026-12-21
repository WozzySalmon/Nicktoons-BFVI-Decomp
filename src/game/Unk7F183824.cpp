// Unit 0x7F183824-0x7F184240: TOrderTable, TRegMaterial, TRenderPacket,
// ported from Nicktoons Unite.

#include <new>
#include "toshi/TOrderTable.h"
#include "toshi/TRenderPacket.h"
#include "toshi/TMemory.h"
#include "toshi/TDebug.h"
#include "toshi/TObject.h"

class TTexture;

class TShader : public TObject {
public:
    static TClass ms_oClass;
    virtual ~TShader();
    virtual void OnDestroy();
    virtual void Flush();
    virtual void StartFlush() = 0;
    virtual void EndFlush() = 0;
    virtual TBOOL Create();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual const TCHAR *GetShaderPrefix() = 0;
    virtual void Render(void *a_pRenderPacket) = 0;

    TUINT32 m_State;
    TShader *m_pNextShader;
};

class TMaterial : public TObject {
public:
    static TClass ms_oClass;
    virtual ~TMaterial();
    virtual void OnDestroy();
    virtual TBOOL Create();
    virtual void PreRender();
    virtual void PostRender();

    TUINT32 m_Flags;
    TShader *m_pShader;
    TRegMaterial *m_pRegMaterial;
    TUINT32 m_iNumTex;
    TTexture *m_pTextures[6];
    TCHAR m_szName[0x20];
};

class TMesh : public TObject {
public:
    virtual ~TMesh();
    virtual TBOOL Validate();
    virtual void Invalidate();
    virtual TBOOL Create();
    virtual TBOOL Render();
    virtual void OnDestroy();

    TMaterial *m_pMaterial;
    TShader *m_pOwnerShader;
    TUINT32 m_State;
};

class TRenderGCInterface {
public:
    static TRenderGCInterface *ms_pSingleton __asm__("lbl_80136944");

    TUINT8 m_aPad[0x6A8];
    TPriList<TOrderTable> m_oOrderTables; // 0x6A8
};

TUINT TOrderTable::s_uiMaxRenderPackets = 0;
TUINT TOrderTable::s_uiNumRenderPackets = 0;
TRenderPacket *TOrderTable::s_pRenderPackets = TNULL;
TUINT TOrderTable::s_uiMaxMaterials = 0;
TRegMaterial *TOrderTable::s_pRegMaterials = TNULL;
TUINT TOrderTable::s_uiMaxNumRenderPackets = 0;
TUINT TOrderTable::s_uiOrigMaxRenderPackets;
TNodeList<TRegMaterial> TOrderTable::s_llRegMatRegisteredList;
TNodeList<TRegMaterial> TOrderTable::s_llRegMatFreeList;

TOrderTable::TOrderTable()
{
    m_pShader = TNULL;
    m_pLastRegMat = TNULL;
}

TOrderTable::~TOrderTable()
{
    if (s_pRegMaterials) {
        DeregisterAllMaterials();
        s_llRegMatFreeList.RemoveAll();
        delete[] s_pRegMaterials;
        s_pRegMaterials = TNULL;
    }
    if (s_pRenderPackets) {
        delete[] s_pRenderPackets;
        s_pRenderPackets = TNULL;
    }
}

TBOOL TOrderTable::CreateStaticData(TUINT a_uiMaxMaterials, TUINT a_uiMaxRenderPackets)
{
    s_uiMaxRenderPackets = a_uiMaxRenderPackets;
    s_uiNumRenderPackets = 0;
    s_pRenderPackets = TNULL;
    s_pRenderPackets = (TRenderPacket *)TMemalign(32, a_uiMaxRenderPackets * sizeof(TRenderPacket));
    s_uiOrigMaxRenderPackets = s_uiMaxRenderPackets;
    s_pRegMaterials = TNULL;
    s_uiMaxMaterials = a_uiMaxMaterials;
    s_pRegMaterials = new TRegMaterial[a_uiMaxMaterials];

    for (TUINT i = 0; i < s_uiMaxMaterials; i++) {
        s_pRegMaterials[i].SetOrderTable(TNULL);
        s_llRegMatFreeList.InsertHead(&s_pRegMaterials[i]);
    }

    return TTRUE;
}

TBOOL TOrderTable::Create(TShader *a_pShader, TINT a_iPriority)
{
    m_pShader = a_pShader;
    m_pLastRegMat = TNULL;
    SetPriority(a_iPriority);
    TRenderGCInterface::ms_pSingleton->m_oOrderTables.Insert(this);
    return TTRUE;
}

TRegMaterial *TOrderTable::RegisterMaterial(TMaterial *a_pMat)
{
    TRegMaterial *pCurrentRegMat = a_pMat->m_pRegMaterial;
    if (pCurrentRegMat != TNULL)
        return pCurrentRegMat;

    TRegMaterial *pRegMat = TNULL;
    if (!s_llRegMatFreeList.IsEmpty()) {
        pRegMat = s_llRegMatFreeList.Remove(s_llRegMatFreeList.Head());
        s_llRegMatRegisteredList.InsertTail(pRegMat);
        pRegMat->SetFlags(TRegMaterial::State_Registered);
        pRegMat->SetMaterial(a_pMat);
        pRegMat->SetOrderTable(this);
        a_pMat->m_pRegMaterial = pRegMat;
    }

    return pRegMat;
}

void TOrderTable::DeregisterMaterial(TRegMaterial *a_pRegMat)
{
    if (a_pRegMat->GetFlags() & TRegMaterial::State_Registered) {
        TMaterial *pMaterial = a_pRegMat->GetMaterial();
        a_pRegMat->Remove();
        s_llRegMatFreeList.InsertHead(a_pRegMat);
        a_pRegMat->SetFlags(0);
        a_pRegMat->SetMaterial(TNULL);
        a_pRegMat->SetOrderTable(TNULL);
        pMaterial->m_pRegMaterial = TNULL;
    }
}

void TOrderTable::DeregisterAllMaterials()
{
    while (!s_llRegMatRegisteredList.IsEmpty())
        DeregisterMaterial(s_llRegMatRegisteredList.Head());
}

TRenderPacket *TOrderTable::AllocRenderPacket()
{
    TRenderPacket *pPacket = &s_pRenderPackets[s_uiNumRenderPackets++];
    if (s_uiNumRenderPackets >= s_uiMaxRenderPackets)
        return TNULL;
    return pPacket;
}

void TOrderTable::UseMaterial(TRegMaterial *a_pRegMat)
{
    TUINT32 eFlags = a_pRegMat->GetFlags();
    if (!(eFlags & TRegMaterial::State_Used)) {
        a_pRegMat->SetFlags(eFlags | TRegMaterial::State_Used);
        a_pRegMat->SetNextRegMat(m_pLastRegMat);
        m_pLastRegMat = a_pRegMat;
    }
}

void TOrderTable::Render()
{
    for (TRegMaterial *pRegMat = m_pLastRegMat; pRegMat != TNULL; pRegMat = pRegMat->GetNextRegMat())
        pRegMat->Render();

    s_uiNumRenderPackets = 0;
    m_pLastRegMat = TNULL;
}

void TOrderTable::Flush()
{
    if (s_uiNumRenderPackets > s_uiMaxNumRenderPackets)
        s_uiMaxNumRenderPackets = s_uiNumRenderPackets;

    m_pShader->StartFlush();

    for (TRegMaterial *pRegMat = m_pLastRegMat; pRegMat != TNULL; pRegMat = pRegMat->GetNextRegMat())
        pRegMat->Render();

    m_pShader->EndFlush();

    s_uiNumRenderPackets = 0;
    m_pLastRegMat = TNULL;
}

TRegMaterial::TRegMaterial()
{
    m_State = 0;
    m_pOrderTable = TNULL;
    m_pMaterial = TNULL;
    m_pLastRenderPacket = TNULL;
    m_pNextRegMat = TNULL;
}

TRegMaterial::~TRegMaterial()
{
}

void TRegMaterial::SetOrderTable(TOrderTable *a_pOrderTable)
{
    m_pOrderTable = a_pOrderTable;
}

void TRegMaterial::SetFlags(TUINT32 a_eFlags)
{
    m_State = a_eFlags;
}

void TRegMaterial::SetMaterial(TMaterial *a_pMaterial)
{
    m_pMaterial = a_pMaterial;
}

TRenderPacket *TRegMaterial::AddRenderPacket(TMesh *a_pMesh)
{
    TRenderPacket *pPreviousPacket = m_pLastRenderPacket;
    m_pLastRenderPacket = m_pOrderTable->AllocRenderPacket();
    m_pLastRenderPacket->SetNextPacket(pPreviousPacket);
    m_pOrderTable->UseMaterial(this);
    m_pLastRenderPacket->SetMesh(a_pMesh);
    m_pLastRenderPacket->m_pUnk54 = a_pMesh->m_pMaterial;
    return m_pLastRenderPacket;
}

void TRegMaterial::SetNextRegMat(TRegMaterial *a_pRegMat)
{
    m_pNextRegMat = a_pRegMat;
}

void TRegMaterial::Render()
{
    m_pMaterial->PreRender();

    for (TRenderPacket *pPacket = m_pLastRenderPacket; pPacket != TNULL; pPacket = pPacket->GetNextPacket())
        pPacket->GetMesh()->m_pOwnerShader->Render(pPacket);

    m_pLastRenderPacket = TNULL;
    SetFlags(m_State & ~State_Used);
    m_pMaterial->PostRender();
}

TRenderPacket::~TRenderPacket()
{
}

TRenderPacket *TRenderPacket::SetNextPacket(TRenderPacket *a_pNextPacket)
{
    TRenderPacket *pOld = m_pNextPacket;
    m_pNextPacket = a_pNextPacket;
    return pOld;
}

void TRenderPacket::SetMesh(TMesh *a_pMesh)
{
    m_pMesh = a_pMesh;
}

void TRenderPacket::SetModelViewMatrix(const TMatrix44 &a_rMatrix)
{
    m_oModelViewMatrix = a_rMatrix;
}
