#ifndef GAME_ALOADLEVELSTATE_H
#define GAME_ALOADLEVELSTATE_H

#include "game/AGameState.h"
#include "game/AGUIText.h"
#include "game/T2GUIRectangle.h"
#include "toshi/TString8.h"
#include "toshi/TVector4.h"

class AModelInstance;
class ATRBLoaderJob;
class TTRB;
class AEntityLoader;
class ACharacterLoader;
class ACharacterStreamer;

// The loading screen (0x4F0 bytes): loads a level, one thing after the other,
// while a model turns in front of a picture. Code in game/ALoadLevelState.cpp.
class ALoadLevelState : public AGameState {
    TDECLARE_CLASS();

public:
    enum STATE {
        STATE_CreatePicture,
        STATE_CreateTexts,
        STATE_LoadPlayers,
        STATE_WaitForModel,
        STATE_CreateModel,
        STATE_LoadModels,
        STATE_WaitForModels,
        STATE_LoadCharacters,
        STATE_FindCollision,
        STATE_LoadCollision,
        STATE_WaitForCollision,
        STATE_LoadTerrain,
        STATE_WaitForTerrain,
        STATE_LoadParticles,
        STATE_WaitForBonusData,
        STATE_WaitForTerrainTextures,
        STATE_LoadNetwork,
        STATE_CreateNetwork,
        STATE_LoadCameras,
        STATE_WaitForPaths,
        STATE_WaitForEffects,
        STATE_WaitForProjectiles,
        STATE_LoadSounds,
        STATE_WaitForSounds,
        STATE_WaitForLibraries,
        STATE_StartEntities,
        STATE_CreateEntities,
        STATE_FadeOutModel,
        STATE_FadeOut
    };

    ALoadLevelState(const TCHAR *a_szLevel = "Level1");
    virtual ~ALoadLevelState();
    virtual void Unk7F045AF8();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnInsertion();
    virtual void OnRemoval();

    // The path of one of the level's files.
    void GetPath(const TCHAR *a_szName, TString8 &a_rOut);
    void SetState(STATE a_eState);
    void Unk7F04116C();
    static TBOOL IsTestLevel(const TString8 &a_rcLevel);
    static TBOOL IsBonusLevel(const TString8 &a_rcLevel);
    void UpdateModels(TFLOAT a_fDeltaTime);
    void LoadTerrain(TFLOAT a_fDeltaTime);
    void LoadCameras(TFLOAT a_fDeltaTime);
    void UpdateNetwork(TFLOAT a_fDeltaTime);
    void CreatePicture();
    void GetPictureName(TCHAR *a_szOut);
    void CreateTexts();
    void CreateModel();
    // Whether the level has no characters of its own.
    static TBOOL IsLevelWithoutCharacters(const TCHAR *a_szLevel);
    void LoadPlayers();
    void WaitForModel(TFLOAT a_fDeltaTime);
    void FadeOutModel(TFLOAT a_fDeltaTime);
    // TTRUE when it is done.
    TBOOL FadeOut(TFLOAT a_fDeltaTime);
    // The numbers of the level's name and of a hint, or -1.
    void GetTexts(TINT &a_riName, TINT &a_riHint);
    void RemoveAll();
    void PlayAnimation(const TCHAR *a_szName);

    TBOOL m_bNoCharacters;           // 0x2C
    ACharacterLoader *m_pModels;         // 0x30
    ACharacterStreamer *m_pCharacters;     // 0x34
    TINT m_eState;                   // 0x38
    AEntityLoader *m_pEntities;       // 0x3C
    TString8 m_strLevel;             // 0x40
    ATRBLoaderJob *m_pJob;           // 0x4C
    TTRB *m_pTRB;                    // 0x50
    ATRBLoaderJob *m_pTexturesJob;   // 0x54
    TTRB *m_pTexturesTRB;            // 0x58
    TTRB *m_pTerrainTRB;             // 0x5C
    TBOOL m_bCollision;              // 0x60: whether the level has a collision file
    AGUIText m_oName;            // 0x64
    AGUIText m_oHint;            // 0x1D8
    AModelInstance *m_pModel;        // 0x34C
    TCHAR m_szModel[0x100];          // 0x350
    TFLOAT m_fFade;                  // 0x450
    T2GUIRectangle m_oPicture;         // 0x454
    TVector4 m_vAngles;              // 0x4D0
    TVector4 m_vSpeeds;              // 0x4E0
};

#endif
