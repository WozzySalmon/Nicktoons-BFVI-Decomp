// A display of what the game's parts cost. Nothing makes it: only its
// destructor and Tick are left.
#include <new>
#include "toshi/TTextureNames.h"
#include "toshi/TMemory.h"
#include "game/ASkinShader.h"
#include "game/AWorldShader.h"
#include "game/AStaticInstanceShader.h"
#include "game/TUnk7F18DF4C.h"

class TUnk7F08C21C : public TUnk7F18BD34 {
public:
    enum {
        NUM_BUDGETS = 12,
        NUM_WARNINGS = 10
    };

    struct Budget {
        TUnk7F18DF4C m_oElement; // 0x0
        TUINT8 m_aUnk7C[0x200];
    };

    struct Warning {
        TUnk7F18DF4C m_oElement; // 0x0
        TUINT8 m_aUnk7C[0x10];
    };

    TUnk7F08C21C() TSTRIPPED;
    virtual ~TUnk7F08C21C();
    virtual void Tick(TFLOAT a_fDeltaTime);

    Budget m_aBudgets[NUM_BUDGETS];    // 0x54
    TUINT8 m_aUnk1E24[8];
    Warning m_aWarnings[NUM_WARNINGS]; // 0x1E2C
};

// Removed functions; only their texts and numbers are left.
TUnk7F08C21C::TUnk7F08C21C()
{
    m_aWarnings[0].m_oElement.SetText(TS16_LITERAL("\000F\000r\000a\000m\000e\000R\000a\000t\000e\000 \000D\000r\000o\000p\000!\000"));
    m_aWarnings[1].m_oElement.SetText(TS16_LITERAL("\000E\000n\000e\000m\000y\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[2].m_oElement.SetText(TS16_LITERAL("\000P\000r\000o\000p\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[3].m_oElement.SetText(TS16_LITERAL("\000F\000X\000 \000M\000o\000d\000e\000l\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[4].m_oElement.SetText(TS16_LITERAL("\000P\000l\000a\000y\000e\000r\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[5].m_oElement.SetText(TS16_LITERAL("\000B\000o\000s\000s\000 \000U\000p\000d\000a\000t\000e\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[6].m_oElement.SetText(TS16_LITERAL("\000S\000k\000i\000n\000 \000V\000e\000r\000t\000s\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[7].m_oElement.SetText(TS16_LITERAL("\000W\000o\000r\000l\000d\000 \000R\000e\000n\000d\000e\000r\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[8].m_oElement.SetText(TS16_LITERAL("\000P\000a\000r\000t\000i\000c\000l\000e\000 \000B\000u\000d\000g\000e\000t\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aWarnings[9].m_oElement.SetText(TS16_LITERAL("\000E\000m\000i\000t\000t\000e\000r\000 \000B\000u\000d\000g\000e\000t\000 \000E\000x\000c\000e\000e\000d\000e\000d\000!\000"));
    m_aBudgets[0].m_oElement.SetText(TS16_LITERAL("\000N\000/\000A\000"));
}
static TSTRIPPED TFLOAT TUnk7F08C21C_Stripped1(TINT a_iIndex, TFLOAT a_fValue)
{
    if (a_fValue < 0.0f)
        a_fValue = 1.0f;
    return (a_fValue * 640.0f + 0.8f) * a_iIndex + -13.0f;
}
static TSTRIPPED TFLOAT TUnk7F08C21C_Stripped2() { return -1.0f; }

TUnk7F08C21C::~TUnk7F08C21C()
{
    for (TINT i = 0; i < NUM_BUDGETS; i++)
        m_aBudgets[i].m_oElement.RemoveSelf();
    for (TINT i = 0; i < NUM_WARNINGS; i++)
        m_aWarnings[i].m_oElement.RemoveSelf();
}

void TUnk7F08C21C::Tick(TFLOAT a_fDeltaTime) {}
