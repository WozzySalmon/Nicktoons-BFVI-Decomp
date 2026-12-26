#ifndef TOSHI_TISOFILE_H
#define TOSHI_TISOFILE_H

#include "toshi/TFile.h"

class TISOFile;

// A file system inside a disc image (0x124 bytes). The names are the ones that
// the PC game's DLL exports (OpenJPOG's list). Nothing in the game makes one
// any more. Code in toshi/TISOFileSystem.cpp.
class TISOFileSystem : public TFileSystem {
public:
    // A number as the image has it: twice, with the bytes in either order.
    struct ISO9660Number {
        TUINT32 m_auiValues[2];
    };

    // A file's directory record (0x34 bytes).
    class ISO9660File {
    public:
        void ReadFromBuffer(TUINT8 *a_pBuffer, TUINT8 a_uiSize);
        static void Swap(ISO9660File &a_rFile1, ISO9660File &a_rFile2);

        const TCHAR *GetName() const { return m_szName; }
        TUINT GetLocation() const { return m_Location.m_auiValues[0]; }
        TUINT GetLength() const { return m_Length.m_auiValues[0]; }

        ISO9660Number m_Location; // 0x0: its first block
        ISO9660Number m_Length;   // 0x8
        TCHAR m_szName[0x23];     // 0x10
    };

    // A directory (0x38 bytes). Its files are read when they are first needed.
    class ISO9660Directory {
    public:
        ISO9660Directory() : m_pSubDirs(TNULL), m_uiNumSubDirs(0), m_pFiles(TNULL), m_iNumFiles(-1) {}
        ~ISO9660Directory()
        {
            if (m_pFiles)
                delete[] m_pFiles;
        }

        ISO9660Directory *GetSubDir(const TString8 &a_rcName);
        ISO9660File *GetFile(const TString8 &a_rcName);
        void ReadFileList();

        const TCHAR *GetName() const { return m_szName; }

        static TISOFileSystem *m_pFileSys;

        TUINT16 m_uiLocation;         // 0x0: its first block
        ISO9660Directory *m_pSubDirs; // 0x4
        TUINT8 m_uiNumSubDirs;        // 0x8
        ISO9660File *m_pFiles;        // 0xC: sorted by name
        TINT m_iNumFiles;             // 0x10: -1 if they aren't read yet
        TCHAR m_szName[0x23];         // 0x14
    };

    // The image's primary volume descriptor (0xE4 bytes).
    class ISO9660PVD {
    public:
        TUINT GetBytePos(TUINT a_uiBlock) const { return m_uiBlockSize * a_uiBlock; }

        static TISOFileSystem *m_pFileSys;

        TUINT8 m_aUnk00[0xCE]; // 0x0
        TUINT16 m_uiBlockSize; // 0xCE
        TUINT8 m_aUnkD0[0x14]; // 0xD0
    };

    TISOFileSystem(const TCHAR *a_szName, const TString8 &a_rcFileName) TSTRIPPED;
    virtual ~TISOFileSystem();
    virtual TFile *CreateFile(const TString8 &a_rcFileName, TFILEMODE a_eFileMode);
    virtual void DestroyFile(TFile *a_pFile);
    virtual TString8 MakeInternalPath(const TString8 &a_rcPath);
    virtual TBOOL ToNative(const TString8 &a_rcPath, TNativeFileInfo &a_rOutInfo);

    // Points a_pFile at the file a_rcPath in the image.
    TBOOL GetSubISOFile(TISOFile *a_pFile, const TString8 &a_rcPath);

    // Not inline in the class: the unit would emit them.
    TFile *GetISOFile() TSTRIPPED;
    TUINT GetBytePos(TUINT a_uiBlock) const TSTRIPPED;

    ISO9660PVD m_PVD;                // 0x24
    TFile *m_pFile;                  // 0x108: the image
    ISO9660Directory *m_pDirectories; // 0x10C: the root is the first
    TUINT m_uiNumDirectories;        // 0x110
    TNativeFileInfo m_oNativeInfo;   // 0x114: where the image is
};

inline TFile *TISOFileSystem::GetISOFile()
{
    return m_pFile;
}

inline TUINT TISOFileSystem::GetBytePos(TUINT a_uiBlock) const
{
    return m_PVD.GetBytePos(a_uiBlock);
}

// A file in the image (0x28 bytes).
class TISOFile : public TFile {
public:
    enum { BUFFER_SIZE = 0x8000 };

    TISOFile(TISOFileSystem *a_pFileSystem);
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
    virtual ~TISOFile();

    TBOOL Open(const TString8 &a_rcFileName, TFILEMODE a_eMode);
    void Close();
    // Reads past the buffer.
    TINT ReadUnbuffered(void *a_pDst, TINT a_iSize);
    // Fills the buffer from a_iPosition in the file.
    TBOOL LoadBuffer(TINT a_iPosition);

    // Not inline in the class: the unit would emit them.
    void SetSubISOFile(TUINT a_uiStart, TUINT a_uiLength) TSTRIPPED;
    TISOFileSystem *GetFileSystem() const TSTRIPPED;

    TUINT m_uiStart;        // 0x8: where the file starts in the image
    TUINT m_uiLength;       // 0xC
    TINT m_iPosition;       // 0x10
    TUINT m_uiFlags;        // 0x14: from the mode it was opened with
    TINT m_iImagePosition;  // 0x18: where the image is, from the file's start
    TINT m_iBufferPosition; // 0x1C: what the buffer holds
    TINT m_iBufferSize;     // 0x20
    TUINT8 *m_pBuffer;      // 0x24
};

inline void TISOFile::SetSubISOFile(TUINT a_uiStart, TUINT a_uiLength)
{
    m_uiStart = a_uiStart;
    m_uiLength = a_uiLength;
}

inline TISOFileSystem *TISOFile::GetFileSystem() const
{
    return static_cast<TISOFileSystem *>(m_pFileSystem);
}

#endif
