#ifndef GAME_AMAINTHREADJOB_H
#define GAME_AMAINTHREADJOB_H

#pragma interface

#include "game/AMainThreadJobBase.h"
#include "toshi/TMemory.h"
#include "toshi/TFileStream.h"
#include "toshi/TString8.h"

class ATextureLibrary;
class TKeyframeLibrary;
class TManagedModel;
class TModel;
class TTRB;

// Loads a library of animations (0x58 bytes).
class AKeyframeLibLoaderJob : public AMainThreadJob {
public:
    AKeyframeLibLoaderJob();
    virtual ~AKeyframeLibLoaderJob() {}
    virtual TINT GetType() { return TYPE_KeyframeLib; }
    virtual void BeginJob();
    virtual TBOOL RunJob();

    void InitJob(const TCHAR *a_szFileName);

    TKeyframeLibrary *m_pLibrary; // 0x14
    TCHAR m_szFileName[0x40];     // 0x18
};

// Loads a model (0x134 bytes).
class AModelLoaderJob : public AMainThreadJob {
public:
    AModelLoaderJob();
    virtual ~AModelLoaderJob();
    virtual TINT GetType() { return TYPE_Model; }
    virtual void BeginJob();
    virtual TBOOL RunJob();

    void InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName);
    // The model is in a file that is loaded already, under this name.
    void InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName, const TCHAR *a_szAssetName);

    TTRBStreamJob m_oStreamJob; // 0x14
    TManagedModel *m_pModelRef; // 0xA4
    TTRB *m_pTRB;               // 0xA8
    TModel *m_pModel;           // 0xAC
    TBOOL m_bStream;            // 0xB0: it has a file of its own
    TCHAR m_szFileName[0x40];   // 0xB4
    TCHAR m_szAssetName[0x40];  // 0xF4
};

// Loads a library of textures (0xEC bytes).
class AMatLibLoaderJob : public AMainThreadJob {
public:
    AMatLibLoaderJob();
    virtual ~AMatLibLoaderJob();
    virtual TINT GetType() { return TYPE_MatLib; }
    virtual void BeginJob();
    virtual TBOOL RunJob();

    void InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB);

    TTRBStreamJob m_oStreamJob;  // 0x14
    TTRB *m_pTRB;                // 0xA4
    ATextureLibrary *m_pLibrary; // 0xA8
    TCHAR m_szFileName[0x40];    // 0xAC
};

// Loads a TRB file (0x128 bytes).
class ATRBLoaderJob : public AMainThreadJob {
public:
    ATRBLoaderJob();
    virtual ~ATRBLoaderJob();
    virtual TINT GetType() { return TYPE_TRB; }
    virtual void BeginJob();
    virtual TBOOL RunJob();

    void InitJob(TTRB *a_pTRB, const TCHAR *a_szFileName);

    TTRB *GetTRB() const TSTRIPPED;

    TTRBStreamJob m_oStreamJob; // 0x14
    TTRB *m_pTRB;               // 0xA4
    TCHAR m_szFileName[0x80];   // 0xA8
};

inline TTRB *ATRBLoaderJob::GetTRB() const { return m_oStreamJob.m_pTRB; }

// Loads a library of animations on the stream's thread (0x50 bytes).
class AKeyframeLibStreamJob : public TFileStreamJob {
public:
    AKeyframeLibStreamJob();
    virtual ~AKeyframeLibStreamJob() {}
    virtual void Process();

    void InitJob(const TCHAR *a_szFileName);

    TKeyframeLibrary *m_pLibrary; // 0xC
    TCHAR m_szFileName[0x40];     // 0x10
};

// The same for the main thread (0x68 bytes).
class AKeyLibLoaderJob : public AMainThreadJob {
public:
    AKeyLibLoaderJob() TSTRIPPED;
    virtual ~AKeyLibLoaderJob() {}
    virtual TINT GetType() { return TYPE_KeyframeLibStream; }
    virtual void BeginJob();
    virtual TBOOL RunJob();

    // Puts the library in *a_ppLibrary (or doesn't, for TNULL).
    void InitJob(const TCHAR *a_szFileName, TKeyframeLibrary **a_ppLibrary);

    AKeyframeLibStreamJob m_oStreamJob; // 0x14
    TKeyframeLibrary **m_ppLibrary;     // 0x64
};

inline AKeyLibLoaderJob::AKeyLibLoaderJob() {}

// Loads a library of textures into a memory block (0xC0 bytes).
class AMatLibBlockLoaderJob : public AMainThreadJob {
public:
    AMatLibBlockLoaderJob();
    virtual ~AMatLibBlockLoaderJob();
    virtual TINT GetType() { return TYPE_MatLibBlock; }
    virtual void BeginJob();
    virtual TBOOL RunJob();
    virtual TBOOL CancelJob();

    void InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB, ATextureLibrary **a_ppLibrary, TMemory::MemBlock *a_pMemBlock);

    TTRBStreamJob m_oStreamJob;     // 0x14
    TString8 m_oFileName;           // 0xA4
    TTRB *m_pTRB;                   // 0xB0
    ATextureLibrary *m_pLibrary;    // 0xB4
    ATextureLibrary **m_ppLibrary;  // 0xB8
    TMemory::MemBlock *m_pMemBlock; // 0xBC
};

#endif
