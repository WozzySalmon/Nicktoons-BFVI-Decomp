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
    static TClass ms_oClass;
};

class TUnk7F203068;
class ANTWorldEntity;

class AAINetworkCreationState {
    TDECLARE_CLASS();

public:
    enum MODE {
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

    static void OnQuitButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnDeleteNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnNewNodeButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnNewLinkButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnFloodCheckButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);
    static void OnSnapToGridButton(TUnk7F203068 *a_pButton, CallbackData *a_pData);

    TUINT8 m_aUnk0[0x74];
    TBOOL m_bSnapToGrid; // 0x74
    TUINT8 m_aUnk1[0x4c];
    T2DynamicVector<HiddenEntity> m_oHiddenEntities; // 0xc4
    TUINT8 m_aUnk2[0x10];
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

template void T2DynamicVector<AAINetworkCreationState::HiddenEntity>::Clear();
template TINT T2DynamicVector<AAINetworkCreationState::HiddenEntity>::Size() const;
