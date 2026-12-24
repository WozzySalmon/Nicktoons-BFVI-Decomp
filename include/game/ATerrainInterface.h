#ifndef GAME_ATERRAININTERFACE_H
#define GAME_ATERRAININTERFACE_H

#include "game/AMainThreadJob.h"
#include "game/ATerrainVIS.h"
#include "game/TStaticSingleton.h"

// Runs after a group's models are loaded (0x20 bytes).
class ASectionDoneJob : public AMainThreadJob {
public:
    ASectionDoneJob() TSTRIPPED;
    virtual ~ASectionDoneJob() {}
    virtual TINT GetType() { return 8; }
    virtual void BeginJob();
    virtual TBOOL RunJob();
    virtual TBOOL CancelJob();

    void InitJob(ATerrainVISGroup *a_pGroup, TINT a_eLODType);

    ATerrainVISGroup *m_pGroup; // 0x14
    TINT m_eLODType;            // 0x18
    TBOOL m_bCancelled;         // 0x1C
};

inline ASectionDoneJob::ASectionDoneJob() {}

// Runs after a group's collision is loaded (0x60 bytes).
class ACollisionDoneJob : public AMainThreadJob {
public:
    ACollisionDoneJob() TSTRIPPED;
    virtual ~ACollisionDoneJob() {}
    virtual TINT GetType() { return 9; }
    virtual void BeginJob();
    virtual TBOOL RunJob();
    virtual TBOOL CancelJob();

    void InitJob(ATerrainVISGroup *a_pGroup, const TCHAR *a_szAssetName);

    ATerrainVISGroup *m_pGroup; // 0x14
    TBOOL m_bCancelled;         // 0x18
    TCHAR m_szAssetName[0x40];  // 0x1C
    TBOOL m_bHasAssetName;      // 0x5C
};

inline ACollisionDoneJob::ACollisionDoneJob() {}

// Loads and draws the level's terrain (0xC480 bytes), kept in lbl_801352EC.
// The class's functions have OpenBarnyard's names. Code in
// game/ATerrainSection.cpp and game/ATerrainLODBlock.cpp.
class ATerrainInterface : public TStaticSingleton<ATerrainInterface> {
public:
    enum {
        MAX_NUM_MODEL_LOADER_JOBS = 128,
        MAX_NUM_MATLIB_LOADER_JOBS = 10,
        MAX_NUM_KEYLIB_LOADER_JOBS = 10,
        MAX_NUM_SECTION_LOADER_JOBS = 32,
        MAX_NUM_COLLISION_LOADER_JOBS = 64,
        NUM_TOTAL_JOBS = 244
    };

    // What the current group is found by (lbl_80135304).
    enum POSITION {
        POSITION_Camera = 1,
        POSITION_Player,
        POSITION_Start
    };

    // A job in one of the lists.
    struct JobSlot : public T2SList<JobSlot>::Node {
        JobSlot() : m_pJob(TNULL) {}

        AMainThreadJob *m_pJob; // 0x4
    };
    typedef T2SList<JobSlot> JobList;

    typedef TINT (*t_GetCurrentVISGroup)();
    typedef void (*t_OnVISGroupChanged)(ATerrainVISGroup *a_pCurrent, ATerrainVISGroup *a_pPrevious);
    typedef void (*t_OnModelReady)(ATerrainSection *a_pModel);

    ATerrainInterface(TINT a_iStartGroup);
    virtual ~ATerrainInterface();

    TBOOL IsLoaded();
    void WaitUntilLoaded();
    // Loads the level's terrain. a_bOneCollisionFile: the collision of all
    // groups is in the file whose TTRB it returns; LoadCollision reads it.
    TTRB *LoadFromFile(const TCHAR *a_szPath, TBOOL a_bOneCollisionFile);
    void LoadCollision();
    void Destroy();
    ATerrainVISGroup *FindGroup(const TCHAR *a_szName);
    // Makes the model's parts after it is loaded.
    ATerrainSection *CreateModelInstance(ATerrainSection *a_pModel, const TCHAR *a_szFileName, const TCHAR *a_szType);
    TBOOL HasAnyLODsQueued();
    TBOOL HasAnyLODsLoading();
    void Update(TFLOAT a_fDeltaTime);
    void CancelUnrequiredJobs();
    void UpdateUsedBlocks(TINT a_eLODType);
    void Render();
    void DestroyModelData(ATerrainSection *a_pModel);

    ATerrainLODBlock *AllocateLODBlock(TINT a_eLODType, ATerrainVISGroup *a_pGroup);
    AModelLoaderJob *GetFreeModelLoaderJob();
    ASectionDoneJob *GetFreeSectionLoaderJob();
    AKeyLibLoaderJob *GetFreeKeylibLoaderJob();
    AMatLibBlockLoaderJob *GetFreeMatlibLoaderJob();
    ACollisionDoneJob *GetFreeCollisionLoaderJob();

    static TINT GetGroupPlayerIsIn();
    static TINT GetNoOpVISGroup();
    static TINT GetForcedVISGroup();

    TBOOL IsUnkC45C() const TSTRIPPED;

    static ATerrainInterface *ms_pSingleton __asm__("lbl_801352EC");
    static TINT ms_iForcedGroup __asm__("lbl_801352FC");
    static t_GetCurrentVISGroup ms_fnUnforcedGetCurrentVISGroup __asm__("lbl_80135300");

private:
    void MoveAllFinishedJobs(JobList &a_rFreeJobs, JobList &a_rUsedJobs);
    AMainThreadJob *GetFreeJob(JobList &a_rFreeJobs, JobList &a_rUsedJobs);

public:
    T2SList<ATerrainSection> m_llModels;           // 0x4
    t_OnModelReady m_cbOnCollisionModelLoaded;     // 0x8
    t_OnModelReady m_cbOnModelLoaded;              // 0xC
    t_OnVISGroupChanged m_cbOnVISGroupChanged;     // 0x10
    AModelLoaderJob m_aModelLoaderJobs[MAX_NUM_MODEL_LOADER_JOBS];           // 0x14
    AMatLibBlockLoaderJob m_aMatlibLoaderJobs[MAX_NUM_MATLIB_LOADER_JOBS];            // 0x9A14
    AKeyLibLoaderJob m_aKeylibLoaderJobs[MAX_NUM_KEYLIB_LOADER_JOBS];            // 0xA194
    ASectionDoneJob m_aSectionDoneJobs[MAX_NUM_SECTION_LOADER_JOBS];         // 0xA5A4
    ACollisionDoneJob m_aCollisionDoneJobs[MAX_NUM_COLLISION_LOADER_JOBS];   // 0xA9A4
    JobSlot *m_pJobs;                              // 0xC1A4
    JobList m_llUsedModelLoaderJobs;               // 0xC1A8
    JobList m_llFreeModelLoaderJobs;               // 0xC1AC
    JobList m_llUsedUnknownLoaderJobs;             // 0xC1B0
    JobList m_llFreeUnknownLoaderJobs;             // 0xC1B4
    JobList m_llUsedSectionLoaderJobs;             // 0xC1B8
    JobList m_llFreeSectionLoaderJobs;             // 0xC1BC
    JobList m_llUsedKeylibLoaderJobs;              // 0xC1C0
    JobList m_llFreeKeylibLoaderJobs;              // 0xC1C4
    JobList m_llUsedMatlibLoaderJobs;              // 0xC1C8
    JobList m_llFreeMatlibLoaderJobs;              // 0xC1CC
    JobList m_llUsedCollisionLoaderJobs;           // 0xC1D0
    JobList m_llFreeCollisionLoaderJobs;           // 0xC1D4
    TBOOL m_bIsLoaded;                             // 0xC1D8
    TTRB m_oVISTRB;                                // 0xC1DC
    TTRB m_oUnkC31C;                               // 0xC31C
    ATerrainVIS *m_pVIS;                           // 0xC45C
    ATerrainOrderDVIS *m_pOrderDVIS;               // 0xC460: TNULL if the file has none
    TTRB *m_pCollisionTRB;                         // 0xC464
    TINT m_iCurrentGroup;                          // 0xC468
    TINT m_iPreviousGroup;                         // 0xC46C
    TINT m_iGroupBefore;                           // 0xC470: the one before m_iPreviousGroup
    TFLOAT m_fTimeBack;                            // 0xC474: since the player went back to it
    t_GetCurrentVISGroup m_fnGetCurrentVISGroup;   // 0xC478
    // 0xC47C: vtable
};

inline TBOOL ATerrainInterface::IsUnkC45C() const { return m_pVIS != TNULL; }

extern ATerrainInterface *lbl_801352EC __asm__("lbl_801352EC");

#endif
