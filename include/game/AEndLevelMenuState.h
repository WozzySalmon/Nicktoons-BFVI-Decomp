#ifndef GAME_AENDLEVELMENUSTATE_H
#define GAME_AENDLEVELMENUSTATE_H

#include "game/AGameState.h"
#include "game/AInputHelper.h"
#include "game/T2GUIElement.h"
#include "toshi/TString8.h"

class TUnk7F062BD0;
class TUnk7F064078;
class TUnk7F0694B0;
class TUnk7F071B74;
class TUnk7F07347C;
class T2GUIRectangle;

// The end of a level (0x120 bytes): the pickups of both players, and then what
// has been found. Code in game/Unk7F04ACD4.cpp.
class AEndLevelMenuState : public AGameState {
    TDECLARE_CLASS();

public:
    enum {
        STATE_Loading,
        STATE_Pickups,
        STATE_Finds
    };

    AEndLevelMenuState(const TString8 &a_rString);
    virtual ~AEndLevelMenuState();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();
    virtual void OnActivate();
    virtual void OnDeactivate();
    virtual TINT CheckForControllerRemoval() { return 1; }

    void PlayEndLevelMusic();
    void CreatePickups();
    void RemovePickups();
    void CreateFinds();
    void RemoveFinds();
    void Unk7F04C818();

    TString8 m_strLevel;           // 0x2C
    TINT m_iState;                 // 0x38
    AInputHelper m_oInput;         // 0x3C
    TUnk7F07347C *m_pFrame;        // 0x5C
    TUnk7F071B74 *m_pLevelName;    // 0x60
    TUnk7F071B74 *m_pTitle;        // 0x64
    TUnk7F0694B0 *m_pPrompts;      // 0x68
    TUnk7F071B74 *m_pTotal;        // 0x6C
    // The first player:
    T2GUIRectangle *m_pPlayer1;      // 0x70: what the next are in
    TUnk7F062BD0 *m_pPickups1;     // 0x74
    T2GUIRectangle *m_pFace1;        // 0x78
    TUnk7F071B74 *m_pName1;        // 0x7C
    T2GUIRectangle *m_pBack1;        // 0x80: behind the face
    // The second:
    T2GUIRectangle *m_pPlayer2;      // 0x84
    TUnk7F062BD0 *m_pPickups2;     // 0x88
    T2GUIRectangle *m_pFace2;        // 0x8C
    TUnk7F071B74 *m_pName2;        // 0x90
    T2GUIRectangle *m_pBack2;        // 0x94
    TWCHAR m_awTotal1[4];          // 0x98
    TUnk7F071B74 *m_pTotal1;       // 0xA0
    TWCHAR m_awTotal2[4];          // 0xA4
    TUnk7F071B74 *m_pTotal2;       // 0xAC
    TUnk7F064078 *m_pFinds1;       // 0xB0
    TUnk7F064078 *m_pFinds2;       // 0xB4: the second row, or TNULL
    TWCHAR m_awNumFound[5];        // 0xB8
    TUnk7F071B74 *m_pNumFound;     // 0xC4
    TINT m_iUnkC8;                 // 0xC8
    T2GUIElement m_oRoot;          // 0xCC
};

#endif
