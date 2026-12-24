// Unit 0x7F175768: the GameCube file systems, as in Nicktoons Unite!.
#include <new>
#include "toshi/TNativeFile.h"
#include "toshi/TMemory.h"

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
