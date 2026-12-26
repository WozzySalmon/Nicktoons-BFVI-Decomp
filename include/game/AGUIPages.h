#ifndef GAME_AGUIPAGES_H
#define GAME_AGUIPAGES_H

#include "game/AInputHelper.h"
#include "game/AAnimatedValue.h"
#include "toshi/T2GUIElement.h"
#include "toshi/T2Array.h"

// Up to four pages one of which is on the screen; the others slide in (0x36C
// bytes). Code in game/AGUIPages.cpp.
class AGUIPages : public T2GUIElement {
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
        T2GUIElement m_oContent; // 0x0: what is on the page
        T2GUIElement m_oFrame;   // 0x54: as large as the screen
    };

    AGUIPages();
    virtual ~AGUIPages();
    virtual void Tick(TFLOAT a_fDeltaTime);

    void Init();
    void InitAnimation();
    void SetNumPages(TINT a_iNumPages);
    T2GUIElement *GetPage(TINT a_iPage);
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
    TFLOAT m_fUnused300;                  // 0x300
    TBOOL m_bClosed;                   // 0x304
    AInputHelper m_oInput;             // 0x308
    AAnimatedValue m_oSlide;             // 0x328
};

#endif
