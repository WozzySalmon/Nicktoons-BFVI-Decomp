#ifndef GAME_AAINETWORKCREATIONSTATE_H
#define GAME_AAINETWORKCREATIONSTATE_H

#include "game/AAINode.h"
#include "game/ABaseEntity.h"
#include "game/ACamera.h"
#include "game/AGameState.h"
#include "game/TUnk7F009968.h"
#include "game/TUnk7F0683D0.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/TVector4.h"

// The AI network editor (0xF0 bytes), a game state with a free camera and 16
// debug buttons, as in Nicktoons Unite!. The pointer selects and drags the
// nodes of the AI network (AAINetwork) and links them; the buttons delete,
// create and build them. Code in game/Unk7F153938.cpp.
class AAINetworkCreationState : public AGameState {
    TDECLARE_CLASS();

public:
    enum MODE {
        MODE_SELECT = 0,
        MODE_DRAG = 1,
        MODE_NEW_LINK = 2,
        MODE_NEW_NODE = 3,
        MODE_FLOOD_CHECK = 5
    };

    enum BUTTON {
        BUTTON_QUIT,
        BUTTON_DELETE_LINK,
        BUTTON_DELETE_NODE,
        BUTTON_TELEPORT_NODE,
        BUTTON_NEW_NODE,
        BUTTON_NEW_LINK,
        BUTTON_SAVE,
        BUTTON_AUTO_LINK,
        BUTTON_CLEAR_AUTO_LINKS,
        BUTTON_CLEAR_LINKS,
        BUTTON_DELETE_ALL_NODES,
        BUTTON_FLOOD_CHECK,
        BUTTON_TOGGLE_ENTITY_VIS,
        BUTTON_SNAP_TO_GRID,
        BUTTON_AUTO_BUILT,
        BUTTON_WALKABLE_LINK,
        NUM_BUTTONS
    };

    typedef TUnk7F0683D0 Button;

    // A pointer button: held, and for how long.
    struct PointerButton {
        TBOOL m_bHeld;
        TFLOAT m_fTime;
    };

    // An entity that Toggle Entity Vis hid, with what to restore.
    struct HiddenEntity {
        TBOOL m_bFlag4;         // 0x0: for Unk7F0C2808
        TBOOL m_bFlag2;         // 0x4: for Unk7F0C2134
        ABaseEntity *m_pEntity; // 0x8
    };

    // The buttons' user data points at m_pSelf, which holds the state.
    typedef AAINetworkCreationState *CallbackData;

    AAINetworkCreationState();
    virtual ~AAINetworkCreationState();

    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();

    // Creates the buttons in a column at the top left, all as wide as the
    // widest.
    void CreateButtons();
    void DestroyButtons();
    // Reads the mouse and the keyboard.
    void UpdateInput();
    // Shows the buttons of the mode (all of them in MODE_SELECT, those of
    // the selection only if something is selected).
    void SetMode(TINT a_iMode);

    // The buttons. The static functions are the callbacks; most of them
    // call the member of the same name.
    TBOOL OnQuit(Button *a_pButton, CallbackData *a_pData);
    TBOOL OnDeleteLink(Button *a_pButton, CallbackData *a_pData);
    TBOOL OnDeleteNode(Button *a_pButton, CallbackData *a_pData);
    TBOOL OnNewNode(Button *a_pButton, CallbackData *a_pData);
    TBOOL OnNewLink(Button *a_pButton, CallbackData *a_pData);
    TBOOL OnSave(Button *a_pButton, CallbackData *a_pData);
    TBOOL OnWalkableLink(Button *a_pButton, CallbackData *a_pData);
    static void OnQuitButton(Button *a_pButton, CallbackData *a_pData);
    static void OnDeleteLinkButton(Button *a_pButton, CallbackData *a_pData);
    static void OnDeleteNodeButton(Button *a_pButton, CallbackData *a_pData);
    static void OnTeleportNodeButton(Button *a_pButton, CallbackData *a_pData);
    static void OnNewNodeButton(Button *a_pButton, CallbackData *a_pData);
    static void OnNewLinkButton(Button *a_pButton, CallbackData *a_pData);
    static void OnSaveButton(Button *a_pButton, CallbackData *a_pData);
    static void OnAutoLinkButton(Button *a_pButton, CallbackData *a_pData);
    static void OnClearAutoLinksButton(Button *a_pButton, CallbackData *a_pData);
    static void OnClearLinksButton(Button *a_pButton, CallbackData *a_pData);
    static void OnDeleteAllNodesButton(Button *a_pButton, CallbackData *a_pData);
    static void OnFloodCheckButton(Button *a_pButton, CallbackData *a_pData);
    static void OnToggleEntityVisButton(Button *a_pButton, CallbackData *a_pData);
    static void OnSnapToGridButton(Button *a_pButton, CallbackData *a_pData);
    static void OnAutoBuiltButton(Button *a_pButton, CallbackData *a_pData);
    static void OnWalkableLinkButton(Button *a_pButton, CallbackData *a_pData);

    // Shows the labels of the selected link (TNULL: hides them).
    void SelectLink(AAILink *a_pLink);
    // Where the pointer's ray hits the ground (TFALSE: nothing hit).
    TBOOL PickGround(TVector4 &a_rOut, TVector4 *a_pRayStart, TVector4 *a_pRayDirection);
    // Moves a_rPosition to the grid, onto the ground above or below.
    void SnapToGrid(TVector4 &a_rPosition);
    void OnPointerButtonDown(TINT a_iButton);
    void OnPointerButtonHeld(TINT a_iButton);
    void OnPointerButtonUp(TINT a_iButton);
    // Finds the node or link under the pointer.
    void UpdateHover();

    static TINT ms_iNumInstances;

    TINT m_iMode;                                             // 0x2C
    ACamera *m_pCamera;                                       // 0x30
    TVector4 m_vCameraForward __attribute__((aligned(16)));   // 0x40
    AAINode *m_pHoverNode;                                    // 0x50
    AAILink *m_pHoverLink;                                    // 0x54
    AAINode *m_pSelectedNode;                                 // 0x58
    AAILink *m_pSelectedLink;                                 // 0x5C
    PointerButton m_aPointerButtons[2];                       // 0x60
    TINT m_iOldNetworkShow;                                   // 0x70: network_render before the editor
    TBOOL m_bSnapToGrid;                                      // 0x74
    TBOOL m_bFreeCamera;                                      // 0x78: the camera takes the input
    AAINetworkCreationState *m_pSelf;                         // 0x7C
    Button *m_apButtons[NUM_BUTTONS];                         // 0x80
    TBOOL m_bEntitiesHidden;                                  // 0xC0
    T2DynamicVector<HiddenEntity> m_oHiddenEntities;          // 0xC4
    TBOOL m_bUnkDC;                                           // 0xDC: cleared by the build buttons
    TBOOL m_bQuit;                                            // 0xE0
    TUnk7F009968 *m_pMouseButtons;                            // 0xE4
    TUnk7F009968 *m_pKeys;                                    // 0xE8
    TINT m_iOldCameraIndex;                                   // 0xEC
};

#endif
