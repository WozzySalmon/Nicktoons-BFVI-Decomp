#ifndef GAME_APROPHINT_H
#define GAME_APROPHINT_H

#include "game/AProp.h"
#include "game/TUnk7F090298.h"

class TUnk7F07A048;
class TUnk7F07A9E0;

// The data of the APropHint.
struct APropHintData {
    TUINT8 m_aUnk00[0x4];
    TFLOAT m_fTextTime; // 0x04
};

// Something that gives the players a hint, with a voice, and may then
// disappear (0x1D0 bytes). Code in game/Unk7F133234.cpp.
class APropHint : public AProp {
    TDECLARE_CLASS();

public:
    enum HINTSTATE {
        HINTSTATE_Idle,
        HINTSTATE_Spawn,
        HINTSTATE_Hint,
        HINTSTATE_Wait, // until it is destroyed
        HINTSTATE_Destroy
    };

    APropHint();
    virtual ~APropHint();

    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void OnLODChanging(TINT a_iLOD);
    virtual void PostCreate();
    virtual void ProcessParams(AEntityParams *a_pProperties);
    virtual void SetVisible(TBOOL a_bVisible);
    virtual void HandleEntityIO(ABaseEntity *a_pCaller, const AEntityIOPacket &a_rcPacket);
    virtual TINT Unk7F0C2990() { return 1; }
    // Asks the player first if it has a question.
    virtual void Unk7F0CBAC4(ABaseEntity *a_pEntity);

    void StartHint();
    // The icon that shows what kind of hint it is.
    void ShowIcon(TBOOL a_bShow);
    void SetHasNews(TBOOL a_bHasNews);
    // The icon for the button.
    void ShowInteractIcon(TBOOL a_bShow);
    void Unk7F134088(); // does nothing
    void Hide() TSTRIPPED;

    APropHintData *GetData() const TSTRIPPED;

    TUnk7F090298 m_oShadow;                // 0x140
    TUINT8 m_aUnk16C[0x4];
    TINT m_eState;                         // 0x170
    const TCHAR *m_szLevelComplete;        // 0x174: hidden until this level is done
    const TCHAR *m_szLevelEnd;             // 0x178: hidden once this one is
    TINT m_iVoice;                         // 0x17C
    TINT m_iText;                          // 0x180
    TINT m_iAnimSpawn;                     // 0x184
    TINT m_iAnimIdle;                      // 0x188
    TINT m_iAnimInteract;                  // 0x18C
    TINT m_iAnimDestroy;                   // 0x190
    TBOOL m_bStartHidden;                  // 0x194
    TBOOL m_bDestroyAfterHint;             // 0x198
    TFLOAT m_fDestroyDelay;                // 0x19C
    TFLOAT m_fDestroyTimer;                // 0x1A0
    TUnk7F07A9E0 *m_pIcon;                 // 0x1A4
    TBOOL m_bHasNews;                      // 0x1A8
    TINT m_iIconFrames;                    // 0x1AC: since it came near
    TUnk7F07A048 *m_pInteractIcon;         // 0x1B0
    TBOOL m_bCanShowInteractIcon;          // 0x1B4
    TINT m_iQuestion;                      // 0x1B8: its text, or -1
    TINT m_iAnswer;                        // 0x1BC
    TBOOL m_bAsking;                       // 0x1C0
    TINT m_iIconType;                      // 0x1C4: -1 for none
    TFLOAT m_fVoiceTime;                   // 0x1C8: how much of the voice is left
};

inline APropHintData *APropHint::GetData() const { return (APropHintData *)GetTypeData(); }

#endif
