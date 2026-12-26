#ifndef TOSHI_TKERNELINTERFACE_H
#define TOSHI_TKERNELINTERFACE_H

#include "toshi/TEvent.h"
#include "toshi/THPTimer.h"
#include "toshi/TNodeList.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"

class TScheduler;

// Toshi's DLL (OpenJPOG's TDLL). On the GameCube
// it does nothing. The code is in toshi/TDLL.cpp.
class TDLL {
public:
    TDLL();
    virtual ~TDLL();

    TBOOL Load(const TString8 &a_rFileName);
    void Unload();
    const TString8 &GetFileName() const;

    TString8 m_oFileName; // 0x0
    TINT m_iUnused0C;        // 0xC
};

class TKernelInterfaceDLL : public TDLL, public TNodeList<TKernelInterfaceDLL>::TNode {
public:
    TKernelInterfaceDLL() {}
    virtual ~TKernelInterfaceDLL() {}
};

class TKernelInterface : public TSingleton<TKernelInterface> {
public:
    TKernelInterface();
    ~TKernelInterface();

    static TBOOL Create();
    static void Destroy();
    void Update();
    TKernelInterfaceDLL *LoadInterface(const TString8 &a_rFileName);
    TKernelInterfaceDLL *FindInterface(const TString8 &a_rFileName);

    THPTimer *GetSystemTimer() { return &m_oSysTimer; }

    TGenericEmitter m_oEmitter;                   // 0x4
    TScheduler *m_pScheduler;                     // 0x10
    TNodeList<TKernelInterfaceDLL> m_Interfaces;  // 0x14
    TINT m_iSkipUpdate;                                // 0x24
    THPTimer m_oSysTimer;                         // 0x28
    TFLOAT m_fDeltaTime;                          // 0x38
    TFLOAT m_fAvgFPS;                             // 0x3C
    TUINT m_uiNumFrames;                          // 0x40
    TINT m_iUnused44;                                // 0x44
};

#endif
