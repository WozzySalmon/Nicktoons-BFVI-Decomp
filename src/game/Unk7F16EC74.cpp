// Stub written by tools/gen_class_stubs.py: only the registration of
// class TTask: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TTask.h"
#include "toshi/TStringManager.h"

// The C library functions used here (in main.dol's .text).
extern "C" {
unsigned int fn_80009404(const char *a_szString) __asm__("fn_80009404");
char *strstr(const char *a_szString, const char *a_szFind) __asm__("fn_8000971C");
int atoi(const char *a_szString) __asm__("fn_80008310");
}

// In src/game/Unk7F17910C.cpp: the integer to text conversion.
TCHAR *fn_7F17923C(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix) __asm__("fn_7F17923C");

// newlib's ctype table.
extern const TCHAR lbl_8007B7D9[];

// The string pools holder (0xC bytes), as in Nicktoons Unite!'s
// TUnk80196050.
class TUnk80135688 {
public:
    TUnk80135688();
    ~TUnk80135688();

    static void Destroy();

    static TUnk80135688 *ms_pInstance __asm__("lbl_80135688");

    TINT m_iUnk00;                   // 0x0: not used here
    TPString8Pool *m_pString8Pool;   // 0x4
    TPString16Pool *m_pString16Pool; // 0x8
};

TDEFINE_CLASS_NORUNTIME(TTask, TObject, 0x10000, 1);

TBOOL TTask::IsActive() const
{
    return (m_State >> 1) & 1;
}

TBOOL TTask::IsDying() const
{
    return (m_State >> 2) & 1;
}

TBOOL TTask::OnCreate()
{
    return TTRUE;
}

TBOOL TTask::OnUpdate(TFLOAT a_fDeltaTime)
{
    return TTRUE;
}

void TTask::OnPreDestroy()
{
}

void TTask::OnDestroy()
{
}

TBOOL TTask::OnChildDying(TTask *a_pChild)
{
    return TTRUE;
}

void TTask::OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask)
{
}

void TTask::OnActivate()
{
}

void TTask::OnDeactivate()
{
}

TBOOL TTask::IsCreated() const
{
    return (m_State & State_Created) ? TTRUE : TFALSE;
}

TUnk80135688 *TUnk80135688::ms_pInstance = TNULL;

TUnk80135688::TUnk80135688()
{
    ms_pInstance = this;
    m_pString8Pool = TNULL;
    m_pString16Pool = TNULL;
}

TUnk80135688::~TUnk80135688()
{
    ms_pInstance = TNULL;
}

void TUnk80135688::Destroy()
{
    delete ms_pInstance;
}

TINT TStringManager::String8Length(const TCHAR *a_szString)
{
    return fn_80009404(a_szString);
}

const TCHAR *TStringManager::String8FindChar(const TCHAR *a_szString, TCHAR a_cChar)
{
    TCHAR cChar;
    while ((cChar = *a_szString) != '\0') {
        if (cChar == a_cChar)
            return a_szString;
        a_szString++;
    }
    return TNULL;
}

const TCHAR *TStringManager::String8FindString(const TCHAR *a_szString, const TCHAR *a_szFind)
{
    return strstr(a_szString, a_szFind);
}

TCHAR *TStringManager::String8IntToString(TINT a_iValue, TCHAR *a_szString, TINT a_iRadix)
{
    return fn_7F17923C(a_iValue, a_szString, a_iRadix);
}

TCHAR TStringManager::CharToLower(TINT a_iChar)
{
    if (*(lbl_8007B7D9 + (TUINT)a_iChar) & 1)
        a_iChar += 0x20;
    return a_iChar;
}

TINT TStringManager::String8ToInt(const TCHAR *a_szString)
{
    return atoi(a_szString);
}
