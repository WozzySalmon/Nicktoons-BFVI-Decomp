#ifndef TOSHI_TORDERTABLE_H
#define TOSHI_TORDERTABLE_H

#include "toshi/TDList.h"
#include "toshi/TNodeList.h"
#include "toshi/TRenderPacket.h"

class TShader;
class TMaterial;
class TMesh;
class TOrderTable;

class TRenderPacket;

class TRegMaterial : public TNodeList<TRegMaterial>::TNode {
public:
    enum {
        State_Registered = 1,
        State_Used = 2,
    };

    TRegMaterial();
    ~TRegMaterial();

    void SetOrderTable(TOrderTable *a_pOrderTable);
    void SetFlags(TUINT32 a_eFlags);
    void SetMaterial(TMaterial *a_pMaterial);
    TRenderPacket *AddRenderPacket(TMesh *a_pMesh);
    void SetNextRegMat(TRegMaterial *a_pRegMat);
    void Render();

    TUINT32 GetFlags() const { return m_State; }
    TMaterial *GetMaterial() const { return m_pMaterial; }
    TRegMaterial *GetNextRegMat() const { return m_pNextRegMat; }

    TUINT32 m_State;                    // 0xC
    TOrderTable *m_pOrderTable;         // 0x10
    TMaterial *m_pMaterial;             // 0x14
    TRenderPacket *m_pLastRenderPacket; // 0x18
    TRegMaterial *m_pNextRegMat;        // 0x1C
};

class TOrderTable : public TGenericPriList::TNode {
public:
    TOrderTable();
    ~TOrderTable();

    static TBOOL CreateStaticData(TUINT a_uiMaxMaterials, TUINT a_uiMaxRenderPackets);
    TBOOL Create(TShader *a_pShader, TINT a_iPriority);
    TRegMaterial *RegisterMaterial(TMaterial *a_pMat);
    void DeregisterMaterial(TRegMaterial *a_pRegMat);
    void DeregisterAllMaterials();
    TRenderPacket *AllocRenderPacket();
    void UseMaterial(TRegMaterial *a_pRegMat);
    void Render();
    void Flush();

    static TUINT s_uiMaxRenderPackets __asm__("lbl_80135730");
    static TUINT s_uiNumRenderPackets __asm__("lbl_80135734");
    static TRenderPacket *s_pRenderPackets __asm__("lbl_80135738");
    static TUINT s_uiMaxMaterials __asm__("lbl_8013573C");
    static TRegMaterial *s_pRegMaterials __asm__("lbl_80135740");
    static TUINT s_uiMaxNumRenderPackets __asm__("lbl_80135744");
    static TUINT s_uiOrigMaxRenderPackets __asm__("lbl_80136948");
    static TNodeList<TRegMaterial> s_llRegMatRegisteredList __asm__("lbl_800D3800");
    static TNodeList<TRegMaterial> s_llRegMatFreeList __asm__("lbl_800D3810");

    TShader *m_pShader;          // 0xC
    TRegMaterial *m_pLastRegMat; // 0x10
};

#endif
