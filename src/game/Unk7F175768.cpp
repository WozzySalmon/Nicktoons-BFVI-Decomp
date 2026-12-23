// Unit 0x7F175768: the GameCube file systems, as in Nicktoons Unite!.
#include <new>
#include "toshi/TFile.h"
#include "toshi/TMemory.h"

class TNativeFileSystem : public TFileSystem {
public:
    TNativeFileSystem(const TCHAR *a_szName) __asm__("fn_7F191BBC");
    virtual ~TNativeFileSystem();
    virtual TFile *CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode);
    virtual void DestroyFile(TFile *a_pFile);
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath);
    virtual void SetPrefix(const TString8 &a_rcPrefix);

    TUINT32 m_uiFlags; // 0x24
};

TBOOL TFileManager::Create()
{
    CreateCommon();
    new TNativeFileSystem("local");
    GetSingleton()->SetSystemPath("local");
    return TTRUE;
}

void TFileManager::Destroy()
{
    delete GetSingleton()->FindFileSystem("mem");
    delete GetSingleton()->FindFileSystem("null");
    delete GetSingleton()->FindFileSystem("memcard");
    delete GetSingleton()->FindFileSystem("iso");
    delete GetSingleton()->FindFileSystem("abs");
    delete GetSingleton()->FindFileSystem("local");
    GetSingleton()->SetSystemPath("");
    DestroyCommon();
}
