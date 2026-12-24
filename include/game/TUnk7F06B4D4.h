#ifndef GAME_TUNK7F06B4D4_H
#define GAME_TUNK7F06B4D4_H

#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F0705DC.h"
#include "game/TUnk7F07347C.h"
#include "toshi/T2Vector.h"

class TUnk7F0683D0;
class TUnk7F06CE24;
class TUnk7F06DE8C;
class TUnk7F06EA74;
class TUnk7F06F088;
class TUnk7F071B74;
class TUnk7F0A7C28Record;

// A menu (0x264 bytes; ABaseMenuState holds one): a box with texts and
// entries one below the other, of which one is marked. It opens and closes
// with an animation. Code in game/Unk7F06B4D4.cpp.
class TUnk7F06B4D4 : public TUnk7F07347C {
public:
    enum {
        STATE_Animate,  // to the end of the animations
        STATE_Closed,   // for a time
        STATE_Opening,
        STATE_Open
    };

    enum {
        SOUND_Open,
        SOUND_Back,
        SOUND_Move
    };

    TUnk7F06B4D4();
    TUnk7F06B4D4(const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F06B4D4Style *a_pStyle);
    virtual ~TUnk7F06B4D4();
    virtual void Tick(TFLOAT a_fDeltaTime);
    virtual void SetAlpha(TFLOAT a_fAlpha);
    virtual void SetEnabled(TBOOL a_bEnabled);
    // Whether an entry has been pressed (GetPressed is which).
    virtual TBOOL IsPressed();
    virtual void Release();
    virtual void SetLocked(TBOOL a_bLocked);

    void RemoveAll();
    void Init();

    // Add an element at the bottom and give it back.
    TUnk7F0683D0 *AddButton(const TWCHAR *a_wszText, const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F0683D0Style *a_pTextStyle);
    TUnk7F071B74 *AddText(const TWCHAR *a_wszText, const TUnk7F071B74Style *a_pStyle);
    TUnk7F06EA74 *AddBar(const TWCHAR *a_wszLabel, const TUnk7F071360Style *a_pBarStyle, const TUnk7F06EA74Style *a_pNumberStyle, const TUnk7F06E174Style *a_pStyle);
    TUnk7F06DE8C *AddChoice(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle);
    TUnk7F06F088 *AddList(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const TUnk7F06A4D8Style *a_pValueStyle, const TUnk7F06E174Style *a_pStyle);
    TUnk7F06CE24 *AddSaveSlot(TINT a_iNumber, TUnk7F0A7C28Record *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bUnk);

    // Places the elements. a_iCurrent is the entry to mark, or -1.
    void Layout(TINT a_iCurrent);
    void SetCurrent(TINT a_iCurrent);
    // The entries don't work until the menu is open.
    void LockUntilOpen(TBOOL a_bLock);
    void SelectEntry(TINT a_iEntry, TBOOL a_bSelect);
    TUnk7F07347C *GetEntry(TINT a_iEntry);
    // Marks the current entry, or the first that is enabled.
    void MarkCurrent();
    void UpdateInput(TFLOAT a_fDeltaTime);
    void PlayBackSound();
    void SetMenuStyle(const TUnk7F06B4D4Style *a_pStyle);
    void SetStyles(const TUnk7F07347CStyle *a_pFrameStyle, const TUnk7F07347CStyle *a_pEntryFrameStyle, const TUnk7F06B4D4Style *a_pStyle);
    void PlaySound(TINT a_iSound);
    void SetState(TINT a_iState);
    void InitAnimations();
    void UpdateAnimation(TFLOAT a_fDeltaTime);
    void UpdateTransform();
    void InitRotation();
    // Whether the pad works.
    TBOOL IsReady();

    void EnableSounds(TBOOL a_bEnable) TSTRIPPED;
    TINT GetCurrent() const TSTRIPPED;
    TINT GetPressed() const TSTRIPPED;
    TINT GetState() const TSTRIPPED;

    const TUnk7F06B4D4Style *m_pMenuStyle;     // 0xD8
    T2Vector<TUnk7F07347C *, 10> m_aEntries;   // 0xDC: what can be marked
    T2Vector<T2GUIElement *, 10> m_aElements;  // 0x108: these and the texts
    TINT m_iCurrent;                           // 0x134: the entry that is marked
    TFLOAT m_fDelay;                           // 0x138: until the pad counts again
    TINT m_iLastPressed;                       // 0x13C
    TINT m_iPressed;                           // 0x140: the entry that is pressed, or -1
    TBOOL m_bSounds;                           // 0x144
    TBOOL m_bLockUntilOpen;                    // 0x148
    TUnk7F0677D4 m_oShortSide;                 // 0x14C: the scale of its shorter side
    TUnk7F0677D4 m_oLongSide;                  // 0x190: and of the longer one
    TUnk7F0705DC m_oRotation;                  // 0x1D4
    TINT m_iState;                             // 0x25C
    TFLOAT m_fTime;                            // 0x260
};

inline void TUnk7F06B4D4::EnableSounds(TBOOL a_bEnable) { m_bSounds = a_bEnable; }
inline TINT TUnk7F06B4D4::GetCurrent() const { return m_iCurrent; }
inline TINT TUnk7F06B4D4::GetPressed() const { return m_iPressed; }
inline TINT TUnk7F06B4D4::GetState() const { return m_iState; }

#endif
