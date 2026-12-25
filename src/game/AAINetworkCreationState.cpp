// Unit 0x7F153938-0x7F15616C: AAINetworkCreationState, the AI network editor
// (include/game/AAINetworkCreationState.h), from Nicktoons Unite!'s.
#include <new>
#include "toshi/TTextureNames.h"
#include "game/AAINetworkCreationState.h"
#include "game/AAINetwork.h"
#include "game/AStaticCVars.h"
#include "game/GameWorld.h"
#include "game/ACollisionManager2.h"
#include "game/AInputManager2.h"
#include "game/ACameraManager.h"
#include "game/AGUIManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"

extern T2GlobalAllocator g_oGlobalAllocator;

TDEFINE_CLASS(AAINetworkCreationState, AGameState, 0x10000, 16);

TINT AAINetworkCreationState::ms_iNumInstances = 0;
// The pointer is on a node closer than this, else on the link it points
// along (the cosine of the largest angle).
static TFLOAT s_fNodePickDistance = 0.3f;
static TFLOAT s_fLinkPickCos = 0.9f;

// The link move types' button names. External, so it is written here, before
// the functions' strings, as in the original.
struct AAIMoveTypeName {
    const TWCHAR *wszName;
    AAILink::MOVETYPE eMoveType;
};
extern const AAIMoveTypeName s_aAINetworkMoveTypes[] = {
    { TS16_LITERAL("\000W\000a\000l\000k\000"), AAILink::MOVETYPE_Walk },
    { TS16_LITERAL("\000J\000u\000m\000p\000"), AAILink::MOVETYPE_Jump },
};

AAINetworkCreationState::AAINetworkCreationState()
    : m_iMode(MODE_SELECT), m_pCamera(TNULL), m_vCameraForward(TVector4::VEC_POSZ), m_pHoverNode(TNULL),
      m_pHoverLink(TNULL), m_pSelectedNode(TNULL), m_pSelectedLink(TNULL), m_iOldNetworkShow(0),
      m_bSnapToGrid(TFALSE), m_bFreeCamera(TFALSE), m_bEntitiesHidden(TFALSE), m_oHiddenEntities(&g_oGlobalAllocator, 0x40, 0x40),
      m_bDeletedByHand(TFALSE), m_bQuit(TFALSE)
{
    ms_iNumInstances++;
    m_pMouseButtons = new AInputButtons(3, TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceMouse::ms_oClass, 0));
    m_pKeys = new AInputButtons(5, TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceKeyboard::ms_oClass, 0));
    m_pMouseButtons->AddButton(TInputDeviceMouse::BUTTON_1);
    m_pMouseButtons->AddButton(TInputDeviceMouse::BUTTON_2);
    m_pKeys->AddButton(TInputDeviceKeyboard::KEY_C);
    m_pKeys->AddButton(TInputDeviceKeyboard::KEY_L);
    m_pKeys->AddButton(TInputDeviceKeyboard::KEY_DECIMAL);
    m_pKeys->AddButton(TInputDeviceKeyboard::KEY_ADD);
    m_pKeys->AddButton(TInputDeviceKeyboard::KEY_SUBTRACT);
    AInputManager2::ms_pSingleton->SetContext(0);
    TUtil::MemClear(m_apButtons, sizeof(m_apButtons));
    m_pSelf = this;
}

AAINetworkCreationState::~AAINetworkCreationState()
{
    ms_iNumInstances--;
    delete m_pMouseButtons;
    delete m_pKeys;
}

// TTRUE to leave the state.
TBOOL AAINetworkCreationState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_bQuit)
        return TTRUE;

    m_pMouseButtons->Update();
    m_pKeys->Update();
    UpdateInput();
    if (m_iMode == MODE_SELECT || m_iMode == MODE_NEW_LINK) {
        if (!m_bFreeCamera)
            UpdateHover();
    }
    if (!m_bFreeCamera) {
        TVector4 vUnused;
        PickGround(vUnused, TNULL, TNULL);
    }
    AAINetwork::GetSingleton()->Unk7F150830(a_fDeltaTime);

    for (TINT i = 0; i < 2; i++) {
        if (m_aPointerButtons[i].m_bHeld)
            m_aPointerButtons[i].m_fTime += a_fDeltaTime;
        else
            m_aPointerButtons[i].m_fTime = 0.0f;
    }
    return TFALSE;
}

void AAINetworkCreationState::CreateButtons()
{
    static const struct {
        const TWCHAR *wszText;
        void (*pfnCallback)(Button *a_pButton, CallbackData *a_pData);
    } s_aButtons[NUM_BUTTONS] = {
        { TS16_LITERAL("\000Q\000u\000i\000t\000"), OnQuitButton },
        { TS16_LITERAL("\000D\000e\000l\000e\000t\000e\000 \000L\000i\000n\000k\000"), OnDeleteLinkButton },
        { TS16_LITERAL("\000D\000e\000l\000e\000t\000e\000 \000N\000o\000d\000e\000"), OnDeleteNodeButton },
        { TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000 \000N\000o\000d\000e\000"), OnTeleportNodeButton },
        { TS16_LITERAL("\000N\000e\000w\000 \000N\000o\000d\000e\000"), OnNewNodeButton },
        { TS16_LITERAL("\000N\000e\000w\000 \000L\000i\000n\000k\000"), OnNewLinkButton },
        { TS16_LITERAL("\000S\000a\000v\000e\000"), OnSaveButton },
        { TS16_LITERAL("\000A\000u\000t\000o\000 \000L\000i\000n\000k\000"), OnAutoLinkButton },
        { TS16_LITERAL("\000C\000l\000e\000a\000r\000 \000A\000u\000t\000o\000 \000L\000i\000n\000k\000s\000"), OnClearAutoLinksButton },
        { TS16_LITERAL("\000C\000l\000e\000a\000r\000 \000L\000i\000n\000k\000s\000"), OnClearLinksButton },
        { TS16_LITERAL("\000D\000e\000l\000e\000t\000e\000 \000A\000l\000l\000 \000N\000o\000d\000e\000s\000"), OnDeleteAllNodesButton },
        { TS16_LITERAL("\000F\000l\000o\000o\000d\000 \000C\000h\000e\000c\000k\000"), OnFloodCheckButton },
        { TS16_LITERAL("\000T\000o\000g\000g\000l\000e\000 \000E\000n\000t\000i\000t\000y\000 \000V\000i\000s\000"), OnToggleEntityVisButton },
        { TS16_LITERAL("\000S\000n\000a\000p\000 \000T\000o\000 \000G\000r\000i\000d\000"), OnSnapToGridButton },
        { TS16_LITERAL("\000A\000u\000t\000o\000 \000B\000u\000i\000l\000t\000"), OnAutoBuiltButton },
        { TS16_LITERAL("\000W\000a\000l\000k\000a\000b\000l\000e\000 \000L\000i\000n\000k\000"), OnWalkableLinkButton },
    };

    TFLOAT fX = 0.0f;
    TFLOAT fY = 0.0f;
    TFLOAT fMaxWidth = 0.0f;
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        m_apButtons[i] = new Button(&AGUIManager::ms_pSingleton->m_pData->m_oButtonFrame, &AGUIManager::ms_pSingleton->m_pData->m_oEditorButtonText);
        m_apButtons[i]->SetEnabled(TTRUE);
        m_apButtons[i]->SetText(s_aButtons[i].wszText);
        m_apButtons[i]->SetCallback((Button::t_Callback)s_aButtons[i].pfnCallback, &m_pSelf);
        m_apButtons[i]->SetAnchors(0, 0);
        m_apButtons[i]->SetTransform(fX, fY, 0.0f);
        TFLOAT fWidth, fHeight;
        m_apButtons[i]->GetDimensions(fWidth, fHeight);
        fY += fHeight + 2.0f;
        fMaxWidth = TMath::Max(fMaxWidth, fWidth);
        AGUIManager::ms_pSingleton->GetSafeArea()->AddChildTail(m_apButtons[i]);
    }
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        m_apButtons[i]->GetDimensions(fX, fY);
        m_apButtons[i]->SetDimensions(fMaxWidth, fY);
    }
}

void AAINetworkCreationState::DestroyButtons()
{
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        Button *pButton = m_apButtons[i];
        pButton->RemoveSelf();
        delete m_apButtons[i];
        m_apButtons[i] = TNULL;
    }
}

void AAINetworkCreationState::OnInsertion()
{
    CreateButtons();
    m_iOldCameraIndex = TSingleton<ACameraManager>::ms_pSingleton->m_iCurrentCamera;
    TMatrix44 mCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->GetMatrix();
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(2);
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->Lock(m_bFreeCamera ^ 1);
    TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->SetMatrix(mCamera);
    m_apButtons[BUTTON_DELETE_LINK]->SetEnabled(TFALSE);
    m_apButtons[BUTTON_DELETE_NODE]->SetEnabled(TFALSE);
    m_apButtons[BUTTON_FLOOD_CHECK]->SetEnabled(TFALSE);
    m_apButtons[BUTTON_TELEPORT_NODE]->SetEnabled(TFALSE);
    m_apButtons[BUTTON_WALKABLE_LINK]->SetVisible(TFALSE);
    m_apButtons[BUTTON_AUTO_BUILT]->SetVisible(TFALSE);
    AGameState::OnInsertion();
}

void AAINetworkCreationState::OnRemoval()
{
    DestroyButtons();
    TSingleton<ACameraManager>::ms_pSingleton->SetCurrentCamera(m_iOldCameraIndex);
    AGameState::OnRemoval();
}

void AAINetworkCreationState::OnActivate()
{
    AGameState::OnActivate();
    m_pCamera = TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera();
    m_vCameraForward = m_pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    m_vCameraForward.NormaliseXZ();
    m_iOldNetworkShow = AStaticCVars::cvNetworkRender.GetBool();
    AStaticCVars::cvNetworkRender.SetBool(TTRUE);
    TUtil::MemSet(m_aPointerButtons, 0, sizeof(m_aPointerButtons));
}

void AAINetworkCreationState::OnDeactivate()
{
    m_pCamera = TNULL;
    AGameState::OnDeactivate();
    AStaticCVars::cvNetworkRender.SetBool(m_iOldNetworkShow);
}

// C switches between the free camera and the pointer. The pointer does
// nothing while it holds a button down. Delete, L, + and - on the number pad:
// delete the selected node, build the links, and move the node up and down.
void AAINetworkCreationState::UpdateInput()
{
    if (m_pKeys->IsButtonPressed(TInputDeviceKeyboard::KEY_C)) {
        m_bFreeCamera ^= 1;
        TSingleton<ACameraManager>::ms_pSingleton->GetCurrentCamera()->Lock(m_bFreeCamera ^ 1);
        if (!m_bFreeCamera) {
            m_vCameraForward = m_pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
            m_vCameraForward.NormaliseXZ();
        }
    }

    if (m_bFreeCamera) {
        m_aPointerButtons[0].m_bHeld = TFALSE;
        m_aPointerButtons[1].m_bHeld = TFALSE;
        return;
    }

    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        if (m_apButtons[i]->IsFlagged(2))
            return;
    }

    if (m_pMouseButtons->IsButtonPressed(TInputDeviceMouse::BUTTON_1)) {
        m_aPointerButtons[0].m_bHeld = TTRUE;
        OnPointerButtonDown(0);
    } else if (m_pMouseButtons->IsButtonHeld(TInputDeviceMouse::BUTTON_1)) {
        OnPointerButtonHeld(0);
    } else if (m_pMouseButtons->IsButtonReleased(TInputDeviceMouse::BUTTON_1)) {
        m_aPointerButtons[0].m_bHeld = TFALSE;
        OnPointerButtonUp(0);
    }

    if (m_pMouseButtons->IsButtonPressed(TInputDeviceMouse::BUTTON_2)) {
        m_aPointerButtons[1].m_bHeld = TTRUE;
        OnPointerButtonDown(1);
    } else if (m_pMouseButtons->IsButtonHeld(TInputDeviceMouse::BUTTON_2)) {
        OnPointerButtonHeld(1);
    } else if (m_pMouseButtons->IsButtonReleased(TInputDeviceMouse::BUTTON_2)) {
        m_aPointerButtons[1].m_bHeld = TFALSE;
        OnPointerButtonUp(1);
    }

    if (m_pKeys->IsButtonPressed(TInputDeviceKeyboard::KEY_DECIMAL)) {
        OnDeleteNode(TNULL, TNULL);
    } else if (m_pKeys->IsButtonPressed(TInputDeviceKeyboard::KEY_L)) {
        AAINetwork::GetSingleton()->BuildLinks();
        m_bDeletedByHand = TFALSE;
    } else if (m_pKeys->IsButtonPressed(TInputDeviceKeyboard::KEY_ADD)) {
        if (m_pSelectedNode) {
            TVector4 vPosition = m_pSelectedNode->m_vPosition;
            vPosition.y += 0.1f;
            m_pSelectedNode->m_vPosition = vPosition;
        }
    } else if (m_pKeys->IsButtonPressed(TInputDeviceKeyboard::KEY_SUBTRACT)) {
        if (m_pSelectedNode) {
            TVector4 vPosition = m_pSelectedNode->m_vPosition;
            vPosition.y -= 0.1f;
            m_pSelectedNode->m_vPosition = vPosition;
        }
    }
}

void AAINetworkCreationState::SetMode(TINT a_iMode)
{
    switch (a_iMode) {
    case MODE_NEW_LINK:
    case MODE_NEW_NODE:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetEnabled(TFALSE);
        break;
    case MODE_FLOOD_CHECK:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetEnabled(TFALSE);
        break;
    case MODE_SELECT:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetEnabled(TTRUE);
        m_apButtons[BUTTON_DELETE_LINK]->SetEnabled(m_pSelectedLink != TNULL);
        m_apButtons[BUTTON_DELETE_NODE]->SetEnabled(m_pSelectedNode != TNULL);
        m_apButtons[BUTTON_FLOOD_CHECK]->SetEnabled(m_pSelectedNode != TNULL);
        m_apButtons[BUTTON_TELEPORT_NODE]->SetEnabled(m_pSelectedNode != TNULL);
        break;
    default:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetEnabled(TFALSE);
    }
    m_iMode = a_iMode;
}

void AAINetworkCreationState::OnQuitButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnQuit(a_pButton, a_pData);
}

// Shows the entities that Toggle Entity Vis hid, and quits.
TBOOL AAINetworkCreationState::OnQuit(Button *a_pButton, CallbackData *a_pData)
{
    if (m_bEntitiesHidden) {
        for (TINT i = 0; i < m_oHiddenEntities.Size(); i++) {
            m_oHiddenEntities.At(i).m_pEntity->SetVisible(m_oHiddenEntities.At(i).m_bVisible);
            m_oHiddenEntities.At(i).m_pEntity->SetHash(m_oHiddenEntities.At(i).m_bHashed);
        }
        m_bEntitiesHidden = TFALSE;
        m_oHiddenEntities.Clear();
    }
    m_bQuit = TTRUE;
    return TTRUE;
}

void AAINetworkCreationState::OnDeleteLinkButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnDeleteLink(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnDeleteLink(Button *a_pButton, CallbackData *a_pData)
{
    if (m_pSelectedLink) {
        AAINetwork::GetSingleton()->DeleteLink(m_pSelectedLink);
        m_pSelectedLink = TNULL;
        m_apButtons[BUTTON_DELETE_LINK]->SetEnabled(TFALSE);
        m_bDeletedByHand = TTRUE;
    }
    return TTRUE;
}

void AAINetworkCreationState::OnDeleteNodeButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnDeleteNode(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnDeleteNode(Button *a_pButton, CallbackData *a_pData)
{
    if (m_pSelectedNode) {
        AAINetwork::GetSingleton()->DeleteNode(m_pSelectedNode);
        m_pSelectedNode = TNULL;
        m_apButtons[BUTTON_DELETE_NODE]->SetEnabled(TFALSE);
        m_apButtons[BUTTON_FLOOD_CHECK]->SetEnabled(TFALSE);
        m_bDeletedByHand = TTRUE;
    }
    return TTRUE;
}

void AAINetworkCreationState::OnNewNodeButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnNewNode(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnNewNode(Button *a_pButton, CallbackData *a_pData)
{
    if (m_iMode == MODE_SELECT)
        SetMode(MODE_NEW_NODE);
    return TTRUE;
}

void AAINetworkCreationState::OnNewLinkButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnNewLink(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnNewLink(Button *a_pButton, CallbackData *a_pData)
{
    if (m_iMode == MODE_SELECT)
        SetMode(MODE_NEW_LINK);
    return TTRUE;
}

void AAINetworkCreationState::OnSaveButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnSave(a_pButton, a_pData);
}

// Saving does nothing.
TBOOL AAINetworkCreationState::OnSave(Button *a_pButton, CallbackData *a_pData)
{
    return TTRUE;
}

void AAINetworkCreationState::OnAutoLinkButton(Button *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->BuildLinks();
    (*a_pData)->m_bDeletedByHand = TFALSE;
}

void AAINetworkCreationState::OnClearAutoLinksButton(Button *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->DeleteFlaggedLinks();
    (*a_pData)->m_bDeletedByHand = TFALSE;
}

void AAINetworkCreationState::OnClearLinksButton(Button *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->DeleteAllLinks();
    (*a_pData)->m_bDeletedByHand = TFALSE;
}

void AAINetworkCreationState::OnDeleteAllNodesButton(Button *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->Clear();
    (*a_pData)->m_bDeletedByHand = TFALSE;
}

void AAINetworkCreationState::OnSnapToGridButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->m_bSnapToGrid ^= 1;
}

// Switches the selected link between auto and manual linked (its flag 1).
void AAINetworkCreationState::OnAutoBuiltButton(Button *a_pButton, CallbackData *a_pData)
{
    if ((*a_pData)->m_pSelectedLink) {
        if ((*a_pData)->m_pSelectedLink->IsFlagged(1)) {
            a_pButton->SetText(TS16_LITERAL("\000M\000a\000n\000u\000a\000l\000 \000l\000i\000n\000k\000e\000d\000"));
            (*a_pData)->m_pSelectedLink->ClearFlag(1);
        } else {
            a_pButton->SetText(TS16_LITERAL("\000A\000u\000t\000o\000 \000l\000i\000n\000k\000e\000d\000"));
            (*a_pData)->m_pSelectedLink->SetFlag(1);
        }
    }
}

void AAINetworkCreationState::OnWalkableLinkButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnWalkableLink(a_pButton, a_pData);
}

void AAINetworkCreationState::OnFloodCheckButton(Button *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->SetMode(MODE_FLOOD_CHECK);
}

// Switches the selected node's flag 0x100 (teleport). The label says
// the opposite of the flag.
void AAINetworkCreationState::OnTeleportNodeButton(Button *a_pButton, CallbackData *a_pData)
{
    AAINode *pNode = (*a_pData)->m_pSelectedNode;
    if (pNode) {
        if (!pNode->IsFlagged(0x100))
            pNode->SetFlag(0x100);
        else
            pNode->ClearFlag(0x100);
        (*a_pData)->m_apButtons[BUTTON_TELEPORT_NODE]->SetText((*a_pData)->m_pSelectedNode->IsFlagged(0x100) ? TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000f\000a\000l\000s\000e\000")
                                                                                                    : TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000t\000r\000u\000e\000"));
    }
}

// Gives the selected link the next move type, and shows its name.
TBOOL AAINetworkCreationState::OnWalkableLink(Button *a_pButton, CallbackData *a_pData)
{
    if (!m_pSelectedLink)
        return TFALSE;

    TINT i;
    for (i = 0; i < 2; i++) {
        if (TStringManager::String16CompareNoCase(s_aAINetworkMoveTypes[i].wszName, a_pButton->m_wszText) == 0)
            break;
    }
    if (i == 2)
        i = -1;
    i++;
    if (i > 1)
        i = 0;
    a_pButton->SetText(s_aAINetworkMoveTypes[i].wszName);
    m_pSelectedLink->SetMoveType(s_aAINetworkMoveTypes[i].eMoveType);
    return TTRUE;
}

// Hides every entity, or shows those it hid.
void AAINetworkCreationState::OnToggleEntityVisButton(Button *a_pButton, CallbackData *a_pData)
{
    if ((*a_pData)->m_bEntitiesHidden) {
        for (TINT i = 0; i < (*a_pData)->m_oHiddenEntities.Size(); i++) {
            (*a_pData)->m_oHiddenEntities.At(i).m_pEntity->SetVisible((*a_pData)->m_oHiddenEntities.At(i).m_bVisible);
            (*a_pData)->m_oHiddenEntities.At(i).m_pEntity->SetHash((*a_pData)->m_oHiddenEntities.At(i).m_bHashed);
        }
        (*a_pData)->m_bEntitiesHidden = TFALSE;
        (*a_pData)->m_oHiddenEntities.Clear();
        a_pButton->SetText(TS16_LITERAL("\000H\000i\000d\000e\000 \000E\000n\000t\000i\000t\000i\000e\000s\000"));
    } else {
        a_pButton->SetText(TS16_LITERAL("\000S\000h\000o\000w\000 \000E\000n\000t\000i\000t\000i\000e\000s\000"));
        T2DList<ABaseEntity> &rEntities = AEntityFactory::ms_pSingleton->m_oEntities;
        T2DList<ABaseEntity>::Iterator it = rEntities.Begin();
        T2DList<ABaseEntity>::Iterator end = rEntities.End();
        for (; it != end; ++it) {
            ABaseEntity *pEntity = it;
            HiddenEntity oHidden;
            oHidden.m_pEntity = pEntity;
            oHidden.m_bHashed = (pEntity->GetFlags() >> 1) & 1;
            oHidden.m_bVisible = pEntity->IsFlagged(AEntityFlags::FLAG_Visible);
            (*a_pData)->m_oHiddenEntities.PushBack(oHidden);
            pEntity->SetHash(TFALSE);
            pEntity->SetVisible(TFALSE);
        }
        (*a_pData)->m_bEntitiesHidden = TTRUE;
    }
}

void AAINetworkCreationState::SelectLink(AAILink *a_pLink)
{
    m_pSelectedLink = a_pLink;
    if (a_pLink) {
        m_apButtons[BUTTON_AUTO_BUILT]->SetText(TS16_LITERAL("\000A\000u\000t\000o\000 \000l\000i\000n\000k\000e\000d\000"));
        m_apButtons[BUTTON_AUTO_BUILT]->SetVisible(TTRUE);
        for (TINT i = 0; i < 2; i++) {
            if ((TINT8)m_pSelectedLink->m_uiMoveType == s_aAINetworkMoveTypes[i].eMoveType) {
                m_apButtons[BUTTON_WALKABLE_LINK]->SetText(s_aAINetworkMoveTypes[i].wszName);
                m_apButtons[BUTTON_WALKABLE_LINK]->SetVisible(TTRUE);
                return;
            }
        }
    } else {
        m_apButtons[BUTTON_WALKABLE_LINK]->SetVisible(TFALSE);
        m_apButtons[BUTTON_AUTO_BUILT]->SetVisible(TFALSE);
    }
}

// Casts a ray from the pointer into the world; a_rOut is where it hits the
// ground (on the grid when it snaps). The ray isn't made from the pointer
// position: it stays at zero, so nothing is ever hit.
TBOOL AAINetworkCreationState::PickGround(TVector4 &a_rOut, TVector4 *a_pRayStart, TVector4 *a_pRayDirection)
{
    TVector4 vStart = TVector4::VEC_ZERO;
    TVector4 vDirection = TVector4::VEC_ZERO;
    TINT iPointerX = 0;
    TINT iPointerY = 0;
    AInputManager2::ms_pSingleton->GetCursorXY(&iPointerX, &iPointerY);
    TVector2 vPointer(iPointerX, iPointerY);

    if (a_pRayStart)
        *a_pRayStart = vStart;
    if (a_pRayDirection)
        *a_pRayDirection = vDirection;

    TFLOAT fDistance = 100.0f;
    ACollisionRayHits oHits;
    ACollisionObject *pHit = ACollisionManager2::GetSingleton()->CollideRay(vStart, vDirection, fDistance, &oHits, TNULL, TNULL, 1, 0x40, 0x2F);
    if (pHit && pHit->m_iType == 0) {
        a_rOut = vStart + vDirection * fDistance;
        if (m_bSnapToGrid)
            SnapToGrid(a_rOut);
        return TTRUE;
    }
    return TFALSE;
}

void AAINetworkCreationState::OnPointerButtonDown(TINT a_iButton)
{
    if (a_iButton != 0)
        return;

    switch (m_iMode) {
    case MODE_SELECT:
    case MODE_NEW_LINK:
        if (m_pHoverNode) {
            m_pSelectedNode = m_pHoverNode;
            SelectLink(TNULL);
            if (m_iMode == MODE_SELECT) {
                m_apButtons[BUTTON_DELETE_LINK]->SetEnabled(TFALSE);
                m_apButtons[BUTTON_DELETE_NODE]->SetEnabled(TTRUE);
                m_apButtons[BUTTON_FLOOD_CHECK]->SetEnabled(TTRUE);
                m_apButtons[BUTTON_TELEPORT_NODE]->SetEnabled(TTRUE);
                m_apButtons[BUTTON_TELEPORT_NODE]->SetText(m_pSelectedNode->IsFlagged(0x100) ? TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000f\000a\000l\000s\000e\000")
                                                                                                    : TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000t\000r\000u\000e\000"));
            }
        } else if (m_pHoverLink && m_iMode != MODE_NEW_LINK) {
            m_pSelectedNode = TNULL;
            SelectLink(m_pHoverLink);
            if (m_iMode == MODE_SELECT) {
                m_apButtons[BUTTON_DELETE_LINK]->SetEnabled(TTRUE);
                m_apButtons[BUTTON_DELETE_NODE]->SetEnabled(TFALSE);
                m_apButtons[BUTTON_FLOOD_CHECK]->SetEnabled(TFALSE);
            }
        } else {
            m_pSelectedNode = TNULL;
            SelectLink(TNULL);
            m_apButtons[BUTTON_DELETE_LINK]->SetEnabled(TFALSE);
            m_apButtons[BUTTON_DELETE_NODE]->SetEnabled(TFALSE);
            m_apButtons[BUTTON_FLOOD_CHECK]->SetEnabled(TFALSE);
            m_apButtons[BUTTON_TELEPORT_NODE]->SetEnabled(TFALSE);
        }
        break;
    case MODE_NEW_NODE: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL)) {
            AAINode *pNode = AAINetwork::GetSingleton()->CreateNode();
            pNode->m_vPosition = vPosition;
            AAINodeHash::GetSingleton()->Hash(pNode);
            m_bDeletedByHand = TTRUE;
        }
        break;
    }
    case MODE_FLOOD_CHECK: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL)) {
            TINT iPathLength;
            AAINode *pGoal = AAINetwork::GetSingleton()->GetClosestNode(vPosition, 10.0f, TNULL, 0);
            AAINetwork::GetSingleton()->FindPath(m_pSelectedNode, pGoal, TNULL, iPathLength, -1, 1, TNULL);
        }
        break;
    }
    }
}

void AAINetworkCreationState::OnPointerButtonHeld(TINT a_iButton)
{
    if (a_iButton != 0)
        return;

    switch (m_iMode) {
    case MODE_SELECT:
        // Held long enough on the selected node: drag it.
        if (m_pSelectedNode && m_aPointerButtons[a_iButton].m_fTime > 0.2f)
            SetMode(MODE_DRAG);
        break;
    case MODE_DRAG: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL)) {
            m_pSelectedNode->m_vPosition = vPosition;
            AAINodeHash::GetSingleton()->Release(m_pSelectedNode);
            AAINodeHash::GetSingleton()->Hash(m_pSelectedNode);
        }
        break;
    }
    case MODE_NEW_LINK: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL) && m_pSelectedNode && m_pHoverNode && m_pHoverNode != m_pSelectedNode)
            m_pSelectedNode->GetLinkTo(m_pHoverNode);
        break;
    }
    }
}

void AAINetworkCreationState::OnPointerButtonUp(TINT a_iButton)
{
    switch (a_iButton) {
    case 0:
        switch (m_iMode) {
        case MODE_DRAG:
            SetMode(MODE_SELECT);
            break;
        case MODE_NEW_LINK: {
            // Links the selected node to the node under the pointer.
            TVector4 vPosition;
            if (PickGround(vPosition, TNULL, TNULL) && m_pSelectedNode && m_pHoverNode &&
                !m_pSelectedNode->GetLinkTo(m_pHoverNode) && m_pHoverNode != m_pSelectedNode) {
                AAILink *pLink = AAINetwork::GetSingleton()->CreateLink(m_pSelectedNode, m_pHoverNode);
                pLink->SetFlag(2);
                m_bDeletedByHand = TTRUE;
            }
            break;
        }
        }
        break;
    case 1:
        // The right button cancels the graph tools.
        switch (m_iMode) {
        case MODE_NEW_LINK:
        case MODE_NEW_NODE:
        case MODE_FLOOD_CHECK:
            SetMode(MODE_SELECT);
            break;
        }
        break;
    }
}

// The grid size, 4.0f, a constant in .sdata2 that the code reads (the
// division isn't folded); this compile can't place it there.
extern const TFLOAT g_fNetworkGridSize;

void AAINetworkCreationState::SnapToGrid(TVector4 &a_rPosition)
{
    const TFLOAT fGridSize = g_fNetworkGridSize;
    TFLOAT fZ = a_rPosition.z / fGridSize;
    a_rPosition.x = TMath::Round(a_rPosition.x / fGridSize) * fGridSize;
    a_rPosition.z = TMath::Round(fZ) * fGridSize;

    // Onto the ground above, or else below.
    TVector4 vDirection = TVector4::VEC_POSY;
    TFLOAT fDistance = 5.0f;
    if (!ACollisionManager2::GetSingleton()->CollideRaySolidFast(a_rPosition, vDirection, fDistance, TNULL, TNULL, 1, -0xB1, 0x27)) {
        vDirection = TVector4::VEC_NEGY;
        if (!ACollisionManager2::GetSingleton()->CollideRaySolidFast(a_rPosition, vDirection, fDistance, TNULL, TNULL, 1, -0xB1, 0x27))
            return;
    }
    a_rPosition.Add(vDirection * fDistance);
}

// Finds what the pointer is on: a node its ray goes through (one of those
// near the camera), else the node under it if it is close enough, else the
// link of that node it points along.
void AAINetworkCreationState::UpdateHover()
{
    m_pHoverNode = TNULL;
    m_pHoverLink = TNULL;

    TVector4 vRayStart, vPosition, vRayDirection;
    TBOOL bOnGround = PickGround(vPosition, &vRayStart, &vRayDirection);

    ACamera *pCamera = m_pCamera;
    AAINetwork::ClosestNodes oNodes;
    AAINetwork::GetSingleton()->GetClosestNodes(pCamera->GetMatrix().AsBasisVector4(BASISVECTOR_TRANSLATION) + vRayDirection * 10.0f, oNodes, 500, 20.0f, 0xFF);

    AAINetwork::ClosestNodes::Iterator it;
    AAINetwork::ClosestNodes::Iterator itEnd = oNodes.End();
    for (it = oNodes.Begin(); it != itEnd; ++it) {
        static TVector4 s_vNodeSize(0.12f, 0.12f, 0.12f, 1.0f);
        TFLOAT fDistance = 100.0f;
        if (TMath::RayVsAABB(vRayStart, vRayDirection, it.Value().m_pNode->m_vPosition, s_vNodeSize, fDistance)) {
            m_pHoverNode = it.Value().m_pNode;
            return;
        }
    }

    if (!bOnGround)
        return;

    AAINetwork::ClosestNodes oNearNodes;
    AAINode *pNode = AAINetwork::GetSingleton()->GetClosestNode(vPosition, 20.0f, TNULL, 0);
    if (!pNode)
        return;

    TVector4 vToPointer = vPosition - pNode->m_vPosition;
    AAILink *pLink = TNULL;
    TBOOL bOnNode = TTRUE;
    vToPointer.Normalise();
    if (TVector4::Distance(vPosition, pNode->m_vPosition) >= s_fNodePickDistance) {
        bOnNode = TFALSE;
        // Through a reference made before the loop: pNode->m_oLinks in the
        // loop test leaves GCSE inserting &m_oLinks inside the loop's
        // start, and loop.c then skips the loop as "phony".
        T2DynamicVector<AAILink *> &rLinks = pNode->m_oLinks;
        for (TINT i = 0; i < rLinks.Size(); i++) {
            AAILink *pCur = rLinks.At(i);
            AAINode *pOther = (pNode == pCur->m_pNodeA) ? pCur->m_pNodeB : pCur->m_pNodeA;
            TVector4 vLink = pOther->m_vPosition - pNode->m_vPosition;
            vLink.Normalise();
            if (TVector4::DotProduct3(vLink, vToPointer) >= s_fLinkPickCos) {
                pLink = rLinks.At(i);
                break;
            }
        }
    }

    if (pLink) {
        TVector4 vOffset = TVector4::VEC_NEGY * 0.05f;
        TVector4 vStart = pNode->m_vPosition + vOffset;
        AAINode *pOther = (pNode == pLink->m_pNodeA) ? pLink->m_pNodeB : pLink->m_pNodeA;
        TVector4 vEnd = pOther->m_vPosition + vOffset;
        m_pHoverLink = pLink;
    } else if (bOnNode) {
        TVector4 vNode = pNode->m_vPosition;
        m_pHoverNode = pNode;
    }
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT AAINetworkCreationState_StrippedConstant() { return -1.0f; }
