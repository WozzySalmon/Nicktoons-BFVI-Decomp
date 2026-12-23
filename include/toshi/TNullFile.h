#ifndef TOSHI_TNULLFILE_H
#define TOSHI_TNULLFILE_H

#include "toshi/TFile.h"

// A file system whose files take everything and give nothing ("null" in
// TFileManager::Destroy, which is where the names come from). Nothing in the
// game makes one any more. Code in game/Unk7F190270.cpp.
class TNullFileSystem : public TFileSystem {
public:
    TNullFileSystem(const TCHAR *a_szName) TSTRIPPED;
    virtual ~TNullFileSystem();
    virtual TFile *CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode);
    virtual void DestroyFile(TFile *a_pFile);
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath);

    static TNullFileSystem *ms_pInstance __asm__("lbl_8013578C");
};

class TNullFile : public TFile {
public:
    TNullFile(TNullFileSystem *a_pFileSystem);
    virtual TUINT Read(void *a_pDst, TUINT a_uiSize);
    virtual TUINT Write(const void *a_pSrc, TUINT a_uiSize);
    virtual TBOOL Seek(TINT a_iOffset, TSEEK a_eOrigin = TSEEK_CUR);
    virtual TUINT Tell();
    virtual TINT GetSize();
    virtual TINT GetCChar();
    virtual TINT GetWChar();
    virtual TINT PutCChar(TCHAR a_cChar);
    virtual TINT PutWChar(TWCHAR a_wcChar);
    virtual TINT VCPrintf(const TCHAR *a_szFormat, va_list a_vArgs);
    virtual TINT VWPrintf(const TWCHAR *a_wszFormat, va_list a_vArgs);
    virtual ~TNullFile();

    TBOOL Open(const TString8 &a_rcFileName, TFILEMODE a_eMode);
    void Close();

    TINT m_iUnk08;   // 0x8
    TINT m_iWritten; // 0xC
};

#endif
