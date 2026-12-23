// AJob, a job of an AJobQueue.
#include <new>
#include "game/AJob.h"
#include "toshi/TMemory.h"

AJob::AJob() : m_uiFlags(0) {}

AJob::~AJob() {}

void AJob::SetReady() { m_uiFlags |= FLAG_Ready; }

void AJob::SetDone() { m_uiFlags |= FLAG_Done; }
