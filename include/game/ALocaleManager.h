#ifndef GAME_ALOCALEMANAGER_H
#define GAME_ALOCALEMANAGER_H

#include "toshi/T2Locale.h"

// The game's locale (OpenBarnyard's and Unite's ALocaleManager, 0x15C bytes):
// it gives the file name of each of the seven languages and owns the buffer of
// the texts. Code in game/ALocaleManager.cpp.
class ALocaleManager : public T2Locale {
public:
    ALocaleManager();
    virtual ~ALocaleManager();
    virtual const TCHAR *GetLanguageFilename(TINT a_iLang);

    // The letters of a language in file names.
    const TCHAR *GetLanguageName(TINT a_iLang);
    const TCHAR *GetLanguageName();
    const TCHAR *GetLanguageCode(TINT a_iLang) TSTRIPPED;
    // The audio track of a language in the movies.
    TINT GetMovieLanguage(TINT a_iLang);
    TINT GetMovieLanguage();

    // Creates this and the table of text names, and loads English.
    static void Create();
    // Deletes both.
    static void Destroy();
    // The language the console is set to.
    static TINT GetConsoleLanguage();

    static ALocaleManager *GetSingleton() TSTRIPPED;

    void *m_pLocaleBuffer; // 0x158
};

inline ALocaleManager *ALocaleManager::GetSingleton() { return static_cast<ALocaleManager *>(ms_pSingleton); }

#endif
