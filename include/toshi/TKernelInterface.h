#ifndef TOSHI_TKERNELINTERFACE_H
#define TOSHI_TKERNELINTERFACE_H

#include "toshi/TEvent.h"
#include "toshi/THPTimer.h"
#include "toshi/TNodeList.h"
#include "toshi/TSingleton.h"
#include "toshi/TString8.h"

class TScheduler;

// Toshi's DLL (OpenJPOG's TDLL). On the GameCube
// it does nothing. The code is in game/Unk7F1901C0.cpp.
class TDLL {
public:
    TDLL();
    virtual ~TDLL();

    TBOOL Load(const TString8 &a_rFileName) __asm__("fn_7F190260");
    void Unload() __asm__("fn_7F190268");
    const TString8 &GetFileName() const __asm__("fn_7F19026C");

    TString8 m_oFileName; // 0x0
    TINT m_iUnk0C;        // 0xC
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
    TINT m_iUnk24;                                // 0x24
    THPTimer m_oSysTimer;                         // 0x28
    TFLOAT m_fDeltaTime;                          // 0x38
    TFLOAT m_fAvgFPS;                             // 0x3C
    TUINT m_uiNumFrames;                          // 0x40
    TINT m_iUnk44;                                // 0x44
};

#endif
