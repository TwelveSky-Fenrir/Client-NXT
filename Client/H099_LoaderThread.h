#pragma once

#include <set>

struct GSThread;

#define CGS_TH_CREATE (!bCreateNormal ? OPEN_ALWAYS : NULL)

#define USE_MY_GMOBJECT_LOADER
#define USE_GMOBJECT_THREAD

#define USE_MY_GSOUND_LOADER
#define USE_GSOUND_THREAD

#define USE_MY_GMOTION_LOADER
#define USE_GMOTION_THREAD
#define USE_MY_GSOBJECT_LOADER
#define USE_GSOBJECT_THREAD
#define USE_MY_GSOBJECT_OLD_LOADER
#define USE_GSOBJECT_OLD_THREAD
#define USE_MY_GSOBJECT3_LOADER
#define USE_GSOBJECT3_THREAD

#define CREATE_GS_EXTERN(cls) \
extern void cls##__TerminateThread(); \
extern BYTE cls##__Start(bool bIsStart, bool bCreateNormal); \
extern DWORD cls##__Wait(DWORD dwMilliseconds); \
extern BOOL cls##__PushJob(void*);

CREATE_GS_EXTERN(CMobjectLoaderThread)
CREATE_GS_EXTERN(CSoundLoaderThread)
CREATE_GS_EXTERN(CMotionLoaderThread)
CREATE_GS_EXTERN(CSobjectLoaderThread)
CREATE_GS_EXTERN(CSobjectOldLoaderThread)
CREATE_GS_EXTERN(CSobject3LoaderThread)


