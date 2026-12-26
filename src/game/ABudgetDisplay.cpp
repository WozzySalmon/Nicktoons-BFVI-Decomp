// A display of what the game's parts cost. Nothing makes it: only its
// destructor and Tick are left.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/ASkinShader.h"
#include "game/AWorldShader.h"
#include "game/AStaticInstanceShader.h"
#include "toshi/T2GUITextBox.h"

// What the display warns about.
const TWCHAR *g_awszBudgetWarnings[] = {
    TS16_LITERAL("\000F\000r\000a\000m\000e\000R\000a\000t\000e\000 \000D\000r\000o\000p\000!\000"),
    TS16_LITERAL("\000E\000n\000e\000m\000y\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000P\000r\000o\000p\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000F\000X\000 \000M\000o\000d\000e\000l\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000P\000l\000a\000y\000e\000r\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000B\000o\000s\000s\000 \000U\000p\000d\000a\000t\000e\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000S\000k\000i\000n\000 \000V\000e\000r\000t\000s\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000W\000o\000r\000l\000d\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000P\000a\000r\000t\000i\000c\000l\000e\000 \000B\000u\000d\000g\000e\000t\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"),
    TS16_LITERAL("\000E\000m\000i\000t\000t\000e\000r\000 \000B\000u\000d\000g\000e\000t\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000")
};

class ABudgetDisplay : public T2GUIElement {
public:
    enum {
        NUM_BUDGETS = 12,
        NUM_WARNINGS = 10
    };

    struct Budget {
        T2GUITextBox m_oElement; // 0x0
        TWCHAR m_wszText[0x100]; // 0x7C: as in ASoundList::Line, which has the same size
    };

    struct Warning {
        T2GUITextBox m_oElement; // 0x0
        TUINT8 m_aUnk7C[0x10];
    };

    ABudgetDisplay() TSTRIPPED;
    virtual ~ABudgetDisplay();
    virtual void Tick(TFLOAT a_fDeltaTime);

    Budget m_aBudgets[NUM_BUDGETS];    // 0x54
    TUINT8 m_aUnk1E24[8];
    Warning m_aWarnings[NUM_WARNINGS]; // 0x1E2C
};

// Removed functions; only their texts and numbers are left.
ABudgetDisplay::ABudgetDisplay()
{
    m_aBudgets[0].m_oElement.SetText(TS16_LITERAL("\000N\000/\000A\000"));
}
static TSTRIPPED TFLOAT ABudgetDisplay_Stripped1(TINT a_iIndex, TFLOAT a_fValue)
{
    if (a_fValue < 0.0f)
        a_fValue = 1.0f;
    return (a_fValue * 640.0f + 0.8f) * a_iIndex + -13.0f;
}
static TSTRIPPED TFLOAT ABudgetDisplay_Stripped2() { return -1.0f; }

ABudgetDisplay::~ABudgetDisplay()
{
    for (TINT i = 0; i < NUM_BUDGETS; i++)
        m_aBudgets[i].m_oElement.RemoveSelf();
    for (TINT i = 0; i < NUM_WARNINGS; i++)
        m_aWarnings[i].m_oElement.RemoveSelf();
}

void ABudgetDisplay::Tick(TFLOAT a_fDeltaTime) {}
