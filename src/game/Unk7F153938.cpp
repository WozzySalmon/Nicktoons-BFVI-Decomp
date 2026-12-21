// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAINetworkCreationState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"
#include "toshi/T2DynamicVector.h"

class AGameState {
public:
    virtual TClass *GetClass() const;
    static TClass ms_oClass;
    void OnRemoval() __asm__("fn_7F0455CC");
    void OnDeactivate() __asm__("fn_7F0458D4");
};

class TUnk7F203068;
class ANTWorldEntity;
class AFreeCamera;
class AAINode;
class AAILink;

class TUnk7F029C54 {
public:
    void fn_7F029DD0(TINT a_iIndex) __asm__("fn_7F029DD0");
};

extern TUnk7F029C54 *lbl_80135134;
extern TINT lbl_800AD77C[];

class AAINetwork {
public:
    void fn_7F14E920() __asm__("fn_7F14E920");
    void fn_7F150834() __asm__("fn_7F150834");
    void fn_7F1508A4() __asm__("fn_7F1508A4");
    void fn_7F150914() __asm__("fn_7F150914");
};

extern AAINetwork *lbl_801355F8;

class AAINetworkCreationState : public AGameState {
    TDECLARE_CLASS();

public:
    enum MODE {
        MODE_SELECT = 0,
        MODE_NEW_LINK = 2,
        MODE_NEW_NODE = 3,
        MODE_FLOOD_CHECK = 5,
    };

    struct HiddenEntity {
        TINT m_iUnk0;
        TBOOL m_bUnk4;
        ANTWorldEntity *m_pEntity;
    };

    typedef AAINetworkCreationState *CallbackData;

    AAINetworkCreationState() __asm__("fn_7F1539A8");

    void SetMode(TINT a_iMode) __asm__("fn_7F154584");
    TBOOL OnQuit(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F1547B4");
    TBOOL OnDeleteLink(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154890");
    TBOOL OnDeleteNode(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F15492C");
    TBOOL OnNewNode(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F1549E8");
    TBOOL OnNewLink(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154A48");
    TBOOL OnSave(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    TBOOL OnWalkableLink(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154D34");

    void DestroyButtons() __asm__("fn_7F153F08");
    void OnRemoval() __asm__("fn_7F154134");
    void OnDeactivate() __asm__("fn_7F154208");

    static void OnQuitButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnNewNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnNewLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnSaveButton(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154A7C");
    static void OnAutoLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154AB0");
    static void OnClearAutoLinksButton(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154AEC");
    static void OnClearLinksButton(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154B28");
    static void OnDeleteAllNodesButton(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154B64");
    static void OnWalkableLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData) __asm__("fn_7F154C48");
    static void OnFloodCheckButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnSnapToGridButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);

    TUINT8 m_aUnk04[0x28];
    TINT m_iMode;                          // 0x2c
    AFreeCamera *m_pCamera;                // 0x30
    TUINT8 m_aUnk34[0x24];
    AAINode *m_pSelectedNode;              // 0x58
    AAILink *m_pSelectedLink;              // 0x5c
    TUINT8 m_aUnk60[0x10];
    TINT m_iOldNetworkShow;                // 0x70
    TBOOL m_bSnapToGrid;                   // 0x74
    TUINT8 m_aUnk78[0x4c];
    T2DynamicVector<HiddenEntity> m_oHiddenEntities; // 0xc4
    TBOOL m_bUnkDC;                        // 0xdc
    TBOOL m_bUnkE0;                        // 0xe0
    TUINT8 m_aUnkE4[8];
    TINT m_iOldCameraIndex;                // 0xec
};

TClass *AAINetworkCreationState::GetClass() const { return &ms_oClass; }
TObject *AAINetworkCreationState::CreateTObject() { return (TObject *)new AAINetworkCreationState(); }
TObject *AAINetworkCreationState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAINetworkCreationState(); }
void AAINetworkCreationState::InitialiseClass() {}
void AAINetworkCreationState::DeinitialiseClass() {}
TClass AAINetworkCreationState::ms_oClass("AAINetworkCreationState", &AGameState::ms_oClass, AAINetworkCreationState::CreateTObject, AAINetworkCreationState::CreateTObjectInPlace,
                       AAINetworkCreationState::InitialiseClass, AAINetworkCreationState::DeinitialiseClass, 0x10000,
                       sizeof(AAINetworkCreationState), 16);

void AAINetworkCreationState::OnQuitButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnQuit(a_pButton, a_pData);
}

void AAINetworkCreationState::OnDeleteLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnDeleteLink(a_pButton, a_pData);
}

void AAINetworkCreationState::OnDeleteNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnDeleteNode(a_pButton, a_pData);
}

void AAINetworkCreationState::OnNewNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnNewNode(a_pButton, a_pData);
}

void AAINetworkCreationState::OnNewLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnNewLink(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnSave(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    return TTRUE;
}

void AAINetworkCreationState::OnSnapToGridButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->m_bSnapToGrid ^= 1;
}

void AAINetworkCreationState::OnFloodCheckButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->SetMode(MODE_FLOOD_CHECK);
}

void AAINetworkCreationState::OnRemoval()
{
    DestroyButtons();
    lbl_80135134->fn_7F029DD0(m_iOldCameraIndex);
    AGameState::OnRemoval();
}

void AAINetworkCreationState::OnDeactivate()
{
    m_pCamera = TNULL;
    AGameState::OnDeactivate();
    lbl_800AD77C[0] = m_iOldNetworkShow;
}

TBOOL AAINetworkCreationState::OnNewNode(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    if (m_iMode == MODE_SELECT)
        SetMode(MODE_NEW_NODE);
    return TTRUE;
}

TBOOL AAINetworkCreationState::OnNewLink(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    if (m_iMode == MODE_SELECT)
        SetMode(MODE_NEW_LINK);
    return TTRUE;
}

void AAINetworkCreationState::OnSaveButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnSave(a_pButton, a_pData);
}

void AAINetworkCreationState::OnAutoLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    lbl_801355F8->fn_7F150914();
    (*a_pData)->m_bUnkDC = TFALSE;
}

void AAINetworkCreationState::OnClearAutoLinksButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    lbl_801355F8->fn_7F150834();
    (*a_pData)->m_bUnkDC = TFALSE;
}

void AAINetworkCreationState::OnClearLinksButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    lbl_801355F8->fn_7F1508A4();
    (*a_pData)->m_bUnkDC = TFALSE;
}

void AAINetworkCreationState::OnDeleteAllNodesButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    lbl_801355F8->fn_7F14E920();
    (*a_pData)->m_bUnkDC = TFALSE;
}

void AAINetworkCreationState::OnWalkableLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnWalkableLink(a_pButton, a_pData);
}

template void T2DynamicVector<AAINetworkCreationState::HiddenEntity>::Clear();
template TINT T2DynamicVector<AAINetworkCreationState::HiddenEntity>::Size() const;
