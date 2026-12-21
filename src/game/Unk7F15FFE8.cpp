// Stub written by tools/gen_class_stubs.py: only the registration of
// class AAIBaseSchedules: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAIBaseSchedules : public TObject {
    TDECLARE_CLASS();
};

TClass *AAIBaseSchedules::GetClass() const { return &ms_oClass; }
TObject *AAIBaseSchedules::CreateTObject() { return (TObject *)new AAIBaseSchedules(); }
TObject *AAIBaseSchedules::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AAIBaseSchedules(); }
void AAIBaseSchedules::DeinitialiseClass() {}
TClass AAIBaseSchedules::ms_oClass("AAIBaseSchedules", &TObject::ms_oClass, AAIBaseSchedules::CreateTObject, AAIBaseSchedules::CreateTObjectInPlace,
                       AAIBaseSchedules::InitialiseClass, AAIBaseSchedules::DeinitialiseClass, 0x10000,
                       sizeof(AAIBaseSchedules), 4);

struct TScheduleTask {
    TINT m_iTask;
    TFLOAT m_fTime;
};

struct TScheduleEntry {
    const TScheduleTask *m_pTasks;
    TINT m_iNumTasks;
    TINT m_iUnk8;
    const TCHAR *m_pName;

    void Set(TINT a_iId, const TScheduleTask *a_pTasks, TINT a_iNumTasks, TINT a_iUnk8, const TCHAR *a_pName) __asm__("fn_7F161D44");
};

class TScheduleTable {
public:
    TINT m_iBase;
    TScheduleEntry m_aEntries[10];

    TScheduleTable() : m_iBase(-1) {}

    TScheduleEntry *Get(TINT a_iId) { return &m_aEntries[a_iId - m_iBase]; }
};

TScheduleTable s_aSchedules __asm__("lbl_800CF9EC");

extern const TScheduleTask lbl_80136C88[] __asm__("lbl_80136C88");
extern const TScheduleTask lbl_80136C90[] __asm__("lbl_80136C90");
extern const TScheduleTask lbl_80072154[] __asm__("lbl_80072154");
extern const TScheduleTask lbl_8007216C[] __asm__("lbl_8007216C");
extern const TScheduleTask lbl_80072184[] __asm__("lbl_80072184");
extern const TScheduleTask lbl_800721AC[] __asm__("lbl_800721AC");
extern const TScheduleTask lbl_80136C98[] __asm__("lbl_80136C98");
extern const TScheduleTask lbl_80136CA0[] __asm__("lbl_80136CA0");
extern const TScheduleTask lbl_800721BC[] __asm__("lbl_800721BC");
extern const TScheduleTask lbl_800721CC[] __asm__("lbl_800721CC");

extern const TCHAR lbl_800721DC[] __asm__("lbl_800721DC");
extern const TCHAR lbl_800721E8[] __asm__("lbl_800721E8");
extern const TCHAR lbl_800721F4[] __asm__("lbl_800721F4");
extern const TCHAR lbl_80072200[] __asm__("lbl_80072200");
extern const TCHAR lbl_8007220C[] __asm__("lbl_8007220C");
extern const TCHAR lbl_80072218[] __asm__("lbl_80072218");
extern const TCHAR lbl_80072224[] __asm__("lbl_80072224");
extern const TCHAR lbl_80072234[] __asm__("lbl_80072234");
extern const TCHAR lbl_80072244[] __asm__("lbl_80072244");
extern const TCHAR lbl_80072250[] __asm__("lbl_80072250");

void AAIBaseSchedules::InitialiseClass()
{
    s_aSchedules.m_iBase = 1;
    s_aSchedules.m_aEntries[1 - s_aSchedules.m_iBase].Set(1, lbl_80136C88, 1, 0, lbl_800721DC);
    s_aSchedules.m_aEntries[2 - s_aSchedules.m_iBase].Set(2, lbl_80136C90, 1, 0, lbl_800721E8);
    s_aSchedules.m_aEntries[3 - s_aSchedules.m_iBase].Set(3, lbl_80072154, 3, 1, lbl_800721F4);
    s_aSchedules.m_aEntries[4 - s_aSchedules.m_iBase].Set(4, lbl_8007216C, 3, 4, lbl_80072200);
    s_aSchedules.m_aEntries[5 - s_aSchedules.m_iBase].Set(5, lbl_80072184, 5, 2, lbl_8007220C);
    s_aSchedules.m_aEntries[6 - s_aSchedules.m_iBase].Set(6, lbl_800721AC, 2, 5, lbl_80072218);
    s_aSchedules.m_aEntries[7 - s_aSchedules.m_iBase].Set(7, lbl_80136C98, 1, 1, lbl_80072224);
    s_aSchedules.m_aEntries[8 - s_aSchedules.m_iBase].Set(8, lbl_80136CA0, 1, 1, lbl_80072234);
    s_aSchedules.m_aEntries[9 - s_aSchedules.m_iBase].Set(9, lbl_800721BC, 2, 1, lbl_80072244);
    s_aSchedules.m_aEntries[10 - s_aSchedules.m_iBase].Set(10, lbl_800721CC, 2, 6, lbl_80072250);
}
