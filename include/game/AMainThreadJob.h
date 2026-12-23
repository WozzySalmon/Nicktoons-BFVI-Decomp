#ifndef GAME_AMAINTHREADJOB_H
#define GAME_AMAINTHREADJOB_H

#pragma interface

#include "toshi/TMemory.h"
#include "toshi/T2DList.h"
#include "toshi/TFileStream.h"
#include "toshi/TString8.h"

class ATextureLibrary;
class TKeyframeLibrary;
class TManagedModel;
class TModel;
class TTRB;

// The jobs of AAssetStreaming (OpenBarnyard's AMainThreadJob and its
// classes): each has a file read on the stream's thread and does the rest on
// the main one. Code in game/AMainThreadJob.cpp.
class AMainThreadJob : public T2DList<AMainThreadJob>::Node {
public:
    // Which of AAssetStreaming's lists a job comes from.
    enum TYPE {
        TYPE_MatLib,
        TYPE_KeyframeLib,
        TYPE_Model,
        TYPE_TRB,
        TYPE_KeyframeLibStream,
        NUM_TYPES,
        TYPE_Unk7 = 7
    };

    AMainThreadJob() TSTRIPPED;
    virtual ~AMainThreadJob() {}
    virtual TINT GetType() = 0;
    virtual void BeginJob() = 0;
    // TTRUE when it is done.
    virtual TBOOL RunJob() = 0;
    virtual TBOOL CancelJob() { return TFALSE; }

    TBOOL IsFinished() const TSTRIPPED;
    void SetCanBeCancelled(TBOOL a_bCanBeCancelled) TSTRIPPED;

    TBOOL m_bIsFinished;     // 0x8
    TBOOL m_bCanBeCancelled; // 0xC
};

inline AMainThreadJob::AMainThreadJob() : m_bIsFinished(TFALSE), m_bCanBeCancelled(TFALSE) {}
inline void AMainThreadJob::SetCanBeCancelled(TBOOL a_bCanBeCancelled) { m_bCanBeCancelled = a_bCanBeCancelled; }
inline TBOOL AMainThreadJob::IsFinished() const { return m_bIsFinished; }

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
class TUnk7F006274 : public AMainThreadJob {
public:
    TUnk7F006274() TSTRIPPED;
    virtual ~TUnk7F006274() {}
    virtual TINT GetType() { return TYPE_KeyframeLibStream; }
    virtual void BeginJob();
    virtual TBOOL RunJob();

    // Puts the library in *a_ppLibrary (or doesn't, for TNULL).
    void InitJob(const TCHAR *a_szFileName, TKeyframeLibrary **a_ppLibrary);

    AKeyframeLibStreamJob m_oStreamJob; // 0x14
    TKeyframeLibrary **m_ppLibrary;     // 0x64
};

inline TUnk7F006274::TUnk7F006274() {}

// Loads a library of textures into a memory block (0xC0 bytes).
class TUnk7F005FCC : public AMainThreadJob {
public:
    TUnk7F005FCC();
    virtual ~TUnk7F005FCC();
    virtual TINT GetType() { return TYPE_Unk7; }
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
