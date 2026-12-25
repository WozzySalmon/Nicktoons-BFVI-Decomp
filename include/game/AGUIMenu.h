#ifndef GAME_AGUIMENU_H
#define GAME_AGUIMENU_H

#include "game/AAnimatedValue.h"
#include "game/AGUIRotateAnimation.h"
#include "game/AGUIFrame.h"
#include "toshi/T2Vector.h"

class AGUIButton;
class AGUISaveSlot;
class AGUIMenuChoice;
class AGUIMenuSlider;
class AGUIMenuList;
class AGUIText;
class ASaveSlot;

// A menu (0x264 bytes; ABaseMenuState holds one): a box with texts and
// entries one below the other, of which one is marked. It opens and closes
// with an animation. Code in game/AGUIMenu.cpp.
class AGUIMenu : public AGUIFrame {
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

    AGUIMenu();
    AGUIMenu(const AGUIFrameStyle *a_pFrameStyle, const AGUIMenuStyle *a_pStyle);
    virtual ~AGUIMenu();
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
    AGUIButton *AddButton(const TWCHAR *a_wszText, const AGUIFrameStyle *a_pFrameStyle, const AGUIButtonStyle *a_pTextStyle);
    AGUIText *AddText(const TWCHAR *a_wszText, const AGUITextStyle *a_pStyle);
    AGUIMenuSlider *AddBar(const TWCHAR *a_wszLabel, const AGUISliderStyle *a_pBarStyle, const AGUIMenuSliderStyle *a_pNumberStyle, const AGUIMenuEntryStyle *a_pStyle);
    AGUIMenuChoice *AddChoice(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle);
    AGUIMenuList *AddList(const TWCHAR *a_wszLabel, TINT a_iNumVisible, const AGUIValueListStyle *a_pValueStyle, const AGUIMenuEntryStyle *a_pStyle);
    AGUISaveSlot *AddSaveSlot(TINT a_iNumber, ASaveSlot *a_pSlot, const TWCHAR *a_wszEmpty, TBOOL a_bNewGame);

    // Places the elements. a_iCurrent is the entry to mark, or -1.
    void Layout(TINT a_iCurrent);
    void SetCurrent(TINT a_iCurrent);
    // The entries don't work until the menu is open.
    void LockUntilOpen(TBOOL a_bLock);
    void SelectEntry(TINT a_iEntry, TBOOL a_bSelect);
    AGUIFrame *GetEntry(TINT a_iEntry);
    // Marks the current entry, or the first that is enabled.
    void MarkCurrent();
    void UpdateInput(TFLOAT a_fDeltaTime);
    void PlayBackSound();
    void SetMenuStyle(const AGUIMenuStyle *a_pStyle);
    void SetStyles(const AGUIFrameStyle *a_pFrameStyle, const AGUIFrameStyle *a_pEntryFrameStyle, const AGUIMenuStyle *a_pStyle);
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

    const AGUIMenuStyle *m_pMenuStyle;     // 0xD8
    T2Vector<AGUIFrame *, 10> m_aEntries;   // 0xDC: what can be marked
    T2Vector<T2GUIElement *, 10> m_aElements;  // 0x108: these and the texts
    TINT m_iCurrent;                           // 0x134: the entry that is marked
    TFLOAT m_fDelay;                           // 0x138: until the pad counts again
    TINT m_iLastPressed;                       // 0x13C
    TINT m_iPressed;                           // 0x140: the entry that is pressed, or -1
    TBOOL m_bSounds;                           // 0x144
    TBOOL m_bLockUntilOpen;                    // 0x148
    AAnimatedValue m_oShortSide;                 // 0x14C: the scale of its shorter side
    AAnimatedValue m_oLongSide;                  // 0x190: and of the longer one
    AGUIRotateAnimation m_oRotation;                  // 0x1D4
    TINT m_iState;                             // 0x25C
    TFLOAT m_fTime;                            // 0x260
};

inline void AGUIMenu::EnableSounds(TBOOL a_bEnable) { m_bSounds = a_bEnable; }
inline TINT AGUIMenu::GetCurrent() const { return m_iCurrent; }
inline TINT AGUIMenu::GetPressed() const { return m_iPressed; }
inline TINT AGUIMenu::GetState() const { return m_iState; }

#endif
