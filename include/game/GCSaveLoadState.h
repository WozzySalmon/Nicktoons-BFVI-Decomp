#ifndef GAME_GCSAVELOADSTATE_H
#define GAME_GCSAVELOADSTATE_H

#include "game/ALocaleString.h"
#include "game/AGameState.h"
#include "game/AButtonPromptBar.h"

class SaveLoadSKU;
class AGUIMenu;

// A memory-card job (0x1354 bytes; Nicktoons Unite! has it too): it runs one
// step of a save or load operation. SaveLoadSKU::OnUpdate calls Run until it
// returns TNULL. The base class shows a question as a menu, one to four
// answers under a text; choosing answer n sets m_iChoice to n. An answer's
// text is a locale text. The jobs are in the files before
// game/GCSaveLoadState.cpp (game/SaveLoadJobs.h).
class GCSaveLoadState : public AGameState {
    TDECLARE_CLASS();

public:
    // m_iChoice; else the number of the answer, from 1
    enum {
        ANSWER_None = 0
    };

    GCSaveLoadState();
    virtual ~GCSaveLoadState();

    // Runs a step and returns the job to run next: itself, a new one (after
    // deleting itself) or TNULL. The base class only updates the menu.
    virtual GCSaveLoadState *Run(TFLOAT a_fDeltaTime);
    // Finishes what is running on the card.
    virtual void Cancel() {}

    // A message with one answer.
    void ShowMessage(TINT a_iText, TINT a_iAnswer1);
    // The question menus. An answer's own text (a_iLabel) is used instead of
    // its a_iAnswer text, unless it is -1. a_iSelected is the answer selected
    // first and a_iTitle a text above the question (-1: none).
    void Ask2(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1,
              TINT a_iLabel2);
    void Ask2(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2);
    // The third answer isn't stored: without a label it shows what
    // m_iAnswer3 has.
    void Ask3(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iSelected, TINT a_iTitle,
              TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3);
    void Ask3(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iSelected, TINT a_iTitle,
              TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3);
    void Ask4(const TWCHAR *a_wszText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iAnswer4, TINT a_iSelected,
              TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3, TINT a_iLabel4);
    void Ask4(TINT a_iText, TINT a_iAnswer1, TINT a_iAnswer2, TINT a_iAnswer3, TINT a_iAnswer4, TINT a_iSelected,
              TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3, TINT a_iLabel4);

    // Whether the console's reset button was pressed.
    TBOOL IsResetPressed();
    void DeleteMenu();
    // Shows the button prompts a_iPrompts at the bottom of the screen.
    void ShowPrompts(TINT a_iPrompts);

    SaveLoadSKU *m_pSKU;      // 0x2C
    TINT m_iChoice;           // 0x30: the answer chosen (0: none yet)
    TINT m_iAnswer1;          // 0x34
    TINT m_iAnswer2;          // 0x38
    TINT m_iAnswer3;          // 0x3C
    TINT m_iAnswer4;          // 0x40
    AGUIMenu *m_pMenu;    // 0x44
    AButtonPromptBar m_oPrompts;  // 0x48
};

#endif
