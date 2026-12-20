#ifndef TOSHI_TOBJECT_H
#define TOSHI_TOBJECT_H

#include "toshi/TClass.h"
#include "toshi/TMemory.h"

// Toshi's base class for objects with run-time type information. It has no
// data: the vtable pointer is at 0, and the vtable has GetClass, Delete, and
// the destructor.
class TObject {
public:
    TObject();
    virtual TClass *GetClass() const;
    virtual void Delete(); // calls the destructor with 3 (destroy and free)
    virtual ~TObject();

    static TObject *CreateTObject();
    static TObject *CreateTObjectInPlace(void *a_pPtr);
    static void InitialiseClass();
    static void DeinitialiseClass();
    static TClass ms_oClass; // "TObject"

    TBOOL IsExactly(const TClass *a_pClass) const TSTRIPPED;
    TBOOL IsA(const TClass *a_pClass) const TSTRIPPED;
};

inline TBOOL TObject::IsExactly(const TClass *a_pClass) const { return GetClass() == a_pClass; }
inline TBOOL TObject::IsA(const TClass *a_pClass) const { return GetClass()->IsA(a_pClass); }

#define TDECLARE_CLASS()                                     \
public:                                                      \
    virtual TClass *GetClass() const;                        \
    static TObject *CreateTObject();                         \
    static TObject *CreateTObjectInPlace(void *a_pPtr);      \
    static void InitialiseClass();                           \
    static void DeinitialiseClass();                         \
    static TClass ms_oClass

#define TDEFINE_CLASS_NORUNTIME(CLASS, PARENT, VERSION, ALIGNMENT)                                \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    TObject *CLASS::CreateTObject() { return TNULL; }                                          \
    TObject *CLASS::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }                       \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, &PARENT::ms_oClass, CLASS::CreateTObject,                  \
                            CLASS::CreateTObjectInPlace, CLASS::InitialiseClass,               \
                            CLASS::DeinitialiseClass, VERSION, sizeof(CLASS), ALIGNMENT)

#define TDEFINE_CLASS(CLASS, PARENT, VERSION, ALIGNMENT)                                          \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    TObject *CLASS::CreateTObject() { return new CLASS(); }                                    \
    TObject *CLASS::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) CLASS(); }        \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, &PARENT::ms_oClass, CLASS::CreateTObject,                  \
                            CLASS::CreateTObjectInPlace, CLASS::InitialiseClass,               \
                            CLASS::DeinitialiseClass, VERSION, sizeof(CLASS), ALIGNMENT)

#define TDEFINE_CLASS_EXTERN(CLASS, PARENT, VERSION, ALIGNMENT)                                   \
    TDEFINE_CLASS_EXTERN_P(CLASS, &PARENT::ms_oClass, VERSION, ALIGNMENT)
#define TDEFINE_CLASS_EXTERN_NOPARENT(CLASS, VERSION, ALIGNMENT)                                  \
    TDEFINE_CLASS_EXTERN_P(CLASS, TNULL, VERSION, ALIGNMENT)
#define TDEFINE_CLASS_EXTERN_P(CLASS, PARENTCLASS, VERSION, ALIGNMENT)                            \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, PARENTCLASS, CLASS::CreateTObject,                         \
                            CLASS::CreateTObjectInPlace, CLASS::InitialiseClass,               \
                            CLASS::DeinitialiseClass, VERSION, sizeof(CLASS), ALIGNMENT)

#define TDEFINE_CLASS_NORUNTIME_NOPARENT(CLASS, VERSION, ALIGNMENT)                               \
    TClass *CLASS::GetClass() const { return &ms_oClass; }                                     \
    TObject *CLASS::CreateTObject() { return TNULL; }                                          \
    TObject *CLASS::CreateTObjectInPlace(void *a_pPtr) { return TNULL; }                       \
    void CLASS::InitialiseClass() {}                                                           \
    void CLASS::DeinitialiseClass() {}                                                         \
    TClass CLASS::ms_oClass(#CLASS, TNULL, CLASS::CreateTObject, CLASS::CreateTObjectInPlace,  \
                            CLASS::InitialiseClass, CLASS::DeinitialiseClass, VERSION,         \
                            sizeof(CLASS), ALIGNMENT)

#endif
