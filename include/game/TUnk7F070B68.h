#ifndef GAME_TUNK7F070B68_H
#define GAME_TUNK7F070B68_H

#include "game/TUnk7F008A70.h"
#include "game/TUnk7F0677D4.h"
#include "game/TUnk7F18BD34.h"
#include "toshi/T2Array.h"

// Up to four pages one of which is on the screen; the others slide in (0x36C
// bytes). Code in game/Unk7F070B68.cpp.
class TUnk7F070B68 : public TUnk7F18BD34 {
public:
    enum {
        MAX_PAGES = 4
    };

    enum {
        STATE_ToNext,
        STATE_ToPrevious,
        STATE_Still
    };

    struct Page {
        TUnk7F18BD34 m_oContent; // 0x0: what is on the page
        TUnk7F18BD34 m_oFrame;   // 0x54: as large as the screen
    };

    TUnk7F070B68();
    virtual ~TUnk7F070B68();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void InitAnimation();
    void SetNumPages(TINT a_iNumPages);
    TUnk7F18BD34 *GetPage(TINT a_iPage);
    void UpdateInput(TFLOAT a_fDeltaTime);
    void ShowNext();
    void ShowPrevious();
    void UpdateSlide(TFLOAT a_fDeltaTime);
    // Removes all pages but two.
    void RemoveOthers(TINT a_iPage1, TINT a_iPage2);

    T2Array<Page, MAX_PAGES> m_aPages; // 0x54
    TINT m_iNumPages;                  // 0x2F4
    TINT m_iPage;                      // 0x2F8
    TINT m_iState;                     // 0x2FC
    TFLOAT m_fUnk300;                  // 0x300
    TBOOL m_bClosed;                   // 0x304
    TUnk7F008A70 m_oInput;             // 0x308
    TUnk7F0677D4 m_oSlide;             // 0x328
};

#endif
