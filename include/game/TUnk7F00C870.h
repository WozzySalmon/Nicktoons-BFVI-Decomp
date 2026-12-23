#ifndef GAME_TUNK7F00C870_H
#define GAME_TUNK7F00C870_H

#include "game/TUnk7F18B6C0.h"
#include "game/TUnk80135098.h"
#include "game/TUnkSingletonBase.h"

// The vibration of the controllers (0x49C bytes; TUnk801956B8 in Nicktoons
// Unite!), kept in lbl_8013509C. Code in game/TUnk7F00C870.cpp.
class TUnk7F00C870 : public TUnkSingletonBase<TUnk7F00C870> {
public:
    typedef TInputGCDeviceController::MotorCommand MotorCommand;

    enum {
        FLAG_ENABLED = 1,
        FLAG_PAUSED = 2
    };

    enum { NUM_MOTORS = 2, MAX_REQUESTS = 32, NUM_EFFECTS = 10 };

    // An effect to play (0x24 bytes).
    struct Request {
        Request()
            : m_pController(TNULL), m_iPlayer(-1), m_fTime(-1.0f), m_fLength(0.0f), m_iPriority(0), m_bLoop(TFALSE),
              m_iEffect(-1), m_pSteps(TNULL), m_iNumSteps(0)
        {
        }

        Request &operator=(const Request &a_rcOther)
        {
            m_pController = a_rcOther.m_pController;
            m_iPlayer = a_rcOther.m_iPlayer;
            m_fTime = a_rcOther.m_fTime;
            m_fLength = a_rcOther.m_fLength;
            m_iPriority = a_rcOther.m_iPriority;
            m_bLoop = a_rcOther.m_bLoop;
            m_iEffect = a_rcOther.m_iEffect;
            m_pSteps = a_rcOther.m_pSteps;
            m_iNumSteps = a_rcOther.m_iNumSteps;
            return *this;
        }

        void Reset()
        {
            m_pController = TNULL;
            m_iPlayer = -1;
            m_fTime = -1.0f;
            m_fLength = 0.0f;
            m_iPriority = 0;
            m_bLoop = TFALSE;
            m_iEffect = -1;
            m_pSteps = TNULL;
            m_iNumSteps = 0;
        }

        TUnk80135098Controller *m_pController; // 0x0
        TINT m_iPlayer;                  // 0x4: or -1
        TFLOAT m_fTime;                  // 0x8: what is left; below 0 when it isn't used
        TFLOAT m_fLength;                // 0xC
        TINT m_iPriority;                // 0x10
        TBOOL m_bLoop;                   // 0x14
        TINT m_iEffect;                  // 0x18
        MotorCommand *m_pSteps;          // 0x1C
        TINT m_iNumSteps;                // 0x20
    };

    TUnk7F00C870();
    virtual ~TUnk7F00C870();

    void Update(TFLOAT a_fDeltaTime);
    void Pause();
    void Reset();
    // Plays an effect. Returns the request's number, or -1.
    TINT Play(TINT a_iController, TINT a_iEffect, TINT a_iPlayer, TINT a_iPriority, TBOOL a_bLoop);
    // Whether a request goes before one with a_iPriority.
    TBOOL Unk7F00CF24(TINT a_iPriority, TINT a_iNewPriority);
    TINT AddRequest(const Request &a_rcRequest);
    TINT FindFreeRequest();
    TFLOAT GetEffectLength(TINT a_iEffect);
    TBOOL GetEffect(TUINT a_uiEffect, MotorCommand *&a_rpSteps, TINT &a_riNumSteps);
    void CreateMotors();
    // Whether the controllers can vibrate: all of them, or one.
    void SetEnabled(TBOOL a_bEnabled);
    TBOOL IsMotorEnabled(TINT a_iMotor);
    TBOOL IsMotorEnabled(TUnk80135098Controller *a_pController);
    TBOOL SetMotorEnabled(TBOOL a_bEnabled, TINT a_iMotor);
    TBOOL SetMotorEnabled(TBOOL a_bEnabled, TUnk80135098Controller *a_pController);
    TINT FindMotor(TUnk80135098Controller *a_pController);
    TUnk7F18B6C0 *AddController(TInputGCDeviceController *a_pController);
    TUnk7F18B6C0 *GetMotor(TInputGCDeviceController *a_pController);
    TUnk7F18B6C0 *GetMotor(TINT a_iMotor);
    // Plays an effect for the players.
    void PlayForPlayers(TINT a_iEffect);
    TBOOL AreMotorsOff();
    TBOOL IsMotorOff(TINT a_iMotor);

    TBOOL IsFlagged(TUINT32 a_uiFlag) const TSTRIPPED;

    static TUnk7F00C870 *ms_pSingleton __asm__("lbl_8013509C");

    Request m_aRequests[MAX_REQUESTS]; // 0x4
    TINT m_iLastRequest;               // 0x484
    TUnk7F18B6C0 *m_pMotors;           // 0x488
    TINT m_iNumMotors;                 // 0x48C
    TUINT32 m_uiFlags;                 // 0x490
    TINT m_iPlayers;                   // 0x494: whose vibrate: the first, the second or both (2)
};

inline TBOOL TUnk7F00C870::IsFlagged(TUINT32 a_uiFlag) const { return (m_uiFlags & a_uiFlag) != 0; }

#endif
