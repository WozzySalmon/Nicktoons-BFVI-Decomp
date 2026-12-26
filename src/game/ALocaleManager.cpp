// The game's language files (Unite's game/ALocaleManager.cpp).
#include <new>
#include "game/ALocaleManager.h"
#include "game/ALocaleEnumMap.h"
#include "toshi/TMemory.h"

// The SDK's OSGetLanguage (0: English, 1: German, 2: French, 3: Spanish,
// 4: Italian, 5: Dutch).
TINT OSGetLanguage() __asm__("OSGetLanguage");

// The language files: English, UK English, Dutch, German, Italian, Spanish,
// French.
const TCHAR *g_apszLanguageFiles[7] = {"Data/Locale/eng.trb", "Data/Locale/eng-uk.trb", "Data/Locale/ned.trb",
                                       "Data/Locale/ger.trb", "Data/Locale/ita.trb",    "Data/Locale/spa.trb",
                                       "Data/Locale/fre.trb"};

// The console's number of each language.
static const TINT s_aiLanguages[7] = {-1, 0, 5, 1, 4, 3, 2};

// The size of the locale buffer: the TRB's header and symbol table (read
// first) and 0x40000 bytes of texts.
static inline TUINT LocaleBufferSize()
{
    TUINT uiHeader = TTRB::GetHeaderSize(1);
    TUINT uiTexts = TTRB::GetSymbolTableSize(1) + 0x40000;
    return uiHeader + uiTexts;
}

ALocaleManager::ALocaleManager()
    : T2Locale(7, 0x40000, m_pLocaleBuffer = TMalloc(LocaleBufferSize(), TNULL, TNULL, -1))
{
}

ALocaleManager::~ALocaleManager()
{
    TFree(m_pLocaleBuffer);
}

void ALocaleManager::Create()
{
    new ALocaleManager;
    new ALocaleEnumMap("data/locale/enumMap.trb");
    T2Locale::ms_pSingleton->SetLanguage(0);
}

void ALocaleManager::Destroy()
{
    if (T2Locale::ms_pSingleton != TNULL)
        delete T2Locale::ms_pSingleton;
    if (ALocaleEnumMap::ms_pSingleton != TNULL)
        delete ALocaleEnumMap::ms_pSingleton;
}

const TCHAR *ALocaleManager::GetLanguageName(TINT a_iLang)
{
    switch (a_iLang) {
    case LANGUAGE_French:
        return "FR";
    case LANGUAGE_German:
        return "DE";
    case LANGUAGE_Italian:
        return "IT";
    case LANGUAGE_Spanish:
        return "ES";
    case LANGUAGE_Dutch:
        return "NL";
    case LANGUAGE_English:
    default:
        return "ENG";
    }
}

const TCHAR *ALocaleManager::GetLanguageName()
{
    return GetLanguageName(m_iLangId);
}

// The linker dropped this one; only its "EN" is left.
const TCHAR *ALocaleManager::GetLanguageCode(TINT a_iLang)
{
    switch (a_iLang) {
    case LANGUAGE_French:
        return "FR";
    case LANGUAGE_German:
        return "DE";
    case LANGUAGE_Italian:
        return "IT";
    case LANGUAGE_Spanish:
        return "ES";
    case LANGUAGE_Dutch:
        return "NL";
    default:
        return "EN";
    }
}

TINT ALocaleManager::GetMovieLanguage(TINT a_iLang)
{
    switch (a_iLang) {
    case LANGUAGE_German:
        return 1;
    case LANGUAGE_French:
        return 2;
    case LANGUAGE_Dutch:
        return 3;
    case LANGUAGE_English:
    case LANGUAGE_EnglishUK:
    default:
        return 0;
    }
}

TINT ALocaleManager::GetMovieLanguage()
{
    return GetMovieLanguage(m_iLangId);
}

const TCHAR *ALocaleManager::GetLanguageFilename(TINT a_iLang)
{
    return g_apszLanguageFiles[a_iLang];
}

TINT ALocaleManager::GetConsoleLanguage()
{
    TINT iLanguage = OSGetLanguage();
    for (TINT i = 1; i < 7; i++) {
        if (s_aiLanguages[i] == iLanguage)
            return i;
    }
    return 1;
}
