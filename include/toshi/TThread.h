#ifndef TOSHI_TTHREAD_H
#define TOSHI_TTHREAD_H

#include "toshi/TDList.h"
#include "toshi/TMutex.h"

struct OSThread;

// Toshi's thread (names as in OpenBarnyard/OpenJPOG), on the GameCube's OS
// threads. The vtable pointer is at 0x328, after the data.
class TThread : public TDList<TThread>::TNode {
public:
    typedef TUINT8 FLAGS;
    enum FLAGS_ {
        FLAGS_NONE = 0,
        FLAGS_SUSPENDED = 1, // don't start the thread after creating it
    };

    virtual void Main() = 0;

    TBOOL Create(TUINT a_uiStackSize, TINT a_iPriority, FLAGS a_eFlags) __asm__("fn_7F178C04");
    TBOOL Destroy();
    static void *ThreadEntry(void *a_pThread) __asm__("fn_7F178CF8");
    static void ExitCurrent();
    static void Exit(TThread *a_pThread);
    static void Sleep(TUINT a_uiMilliseconds) __asm__("fn_7F178DC4");
    TBOOL SetPriority(TINT a_iPriority);
    static TBOOL SetPriority(void *a_hThreadHnd, TINT a_iPriority);

    TUINT m_oThread[0x318 / 4] __attribute__((aligned(8))); // 0x008, OSThread
    void *m_pStack;             // 0x320
    OSThread *m_hThreadHnd;     // 0x324, &m_oThread while the thread exists
};

// Keeps the list of threads (OpenBarnyard's TThreadManager), 0x20 bytes.
class TThreadManager {
public:
    TThreadManager() { Create(); }
    ~TThreadManager() { Delete(); }

    void Create();
    void Delete();
    void InsertThread(TThread *a_pThread) __asm__("fn_7F178F00");
    void RemoveThread(TThread *a_pThread) __asm__("fn_7F178F58");
    TThread *FindThread(OSThread *a_hThreadHnd) __asm__("fn_7F178FB4");

    static TThreadManager *ms_pSingleton __asm__("lbl_8013694C");

    TMutex m_oMutex;            // 0x00
    TDList<TThread> m_Threads; // 0x18
};

#endif
