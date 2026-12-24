#ifndef GAME_AAPPLICATION_H
#define GAME_AAPPLICATION_H

#include "toshi/TApplication.h"

class ARenderer;
class ASavedGame;
class ASaveFile;
class AGameStateController;

// The game (Nicktoons Unite!'s AApplication, 0x64 bytes). Code in
// game/AApplication.cpp and game/AApplicationStart.cpp.
class AApplication : public TApplication {
public:
    AApplication();
    virtual ~AApplication();
    virtual TBOOL OnCreate(TINT argc, TCHAR **argv);
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual TBOOL OnDestroy();

    // Stops everything and restarts the console, or goes to its menu.
    void Exit(TBOOL a_bToMenu);
    // Whether the world is drawn.
    void SetRenderWorld(TBOOL a_bRender);
    void SetPaused(TBOOL a_bPaused);
    void Unk7F004D64();
    void ParseCommandLine(TINT argc, TCHAR **argv);
    TFLOAT UnkStripped() TSTRIPPED; // removed by the linker; its -1.0f is left
    void UpdateSound(TFLOAT a_fDeltaTime);
    void SetSlot(TINT a_iSlot);
    void CreateSaveData();

    TINT m_iUnk1C;              // 0x1C
    ARenderer *m_pRenderer;     // 0x20
    AGameStateController *m_pStates;    // 0x24
    ASaveFile *m_pSaveFile;     // 0x28: the save file
    ASavedGame *m_pCurrentGame;     // 0x2C: the current game
    TINT m_iIndex;              // 0x30: its slot
    TBOOL m_bRenderWorld;       // 0x34
    TBOOL m_bPaused;            // 0x38
    TBOOL m_bCreated;           // 0x3C
    TFLOAT m_fMaxDeltaTime;     // 0x40
    TFLOAT m_fTime;             // 0x44: since the game started
    TINT m_iUnk48;              // 0x48
    TINT m_iWidth;              // 0x4C: these are from the command line
    TINT m_iHeight;             // 0x50
    TBOOL m_bFullScreen;        // 0x54
    TBOOL m_bLevelEditor;       // 0x58
    TBOOL m_bModelView;         // 0x5C
    TBOOL m_bFXView;            // 0x60
};

extern AApplication g_oTheApp __asm__("lbl_800AD55C");

#endif
