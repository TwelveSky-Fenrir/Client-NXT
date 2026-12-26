#include "H01_Platform.h"

#include "H099_LoaderThread.h"

class CCGSThread
{
public:
    CCGSThread()
    {
    }
    CCGSThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, CCGSThread, 0x0074D710, This);
#endif
    }
    capi void DCCGSThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, DCCGSThread, 0x0074D730, This);
#endif
    }
    capi void Proc(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, DCGSThread, 0x0074D740, This);
#endif
    }
    capi DWORD CCGSThread::Wait(GSThread* This, DWORD dwMilliseconds)
    {
        //CRET_ARG1(GSThread, Start, 0x0074D790, This, DWORD, dwMilliseconds);
        //return result;
        return WaitForSingleObject(This->mHandle, dwMilliseconds);
    }
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
#ifndef _USREXE
        CRET_ARG2(BYTE, GSThread, Start, 0x0074D7D0, This, bool, bIsStart, bool, bCreateNormal);
#else
        BYTE result = 1;
#endif
        return result;
    }
};



#define CREATE_GSTHREAD( cls, ptr ) \
void cls##__TerminateThread() \
{\
    cls##::TerminateThread( &ptr ); \
} \
BYTE cls##__Start( bool bIsStart, bool bCreateNormal ) \
{ \
    return cls##::Start( &ptr, bIsStart, bCreateNormal ); \
} \
DWORD cls##__Wait( DWORD dwMilliseconds ) \
{ \
    return CCGSThread::Wait( &ptr, dwMilliseconds ); \
} \
BOOL cls##__PushJob(void* data) \
{ \
    return cls##::PushJob( &ptr, data ); \
}


#ifdef USE_MY_GMOBJECT_LOADER
#define set_ptr set_mob
#define set_std std::set<GMOBJECT*>
GSThread cMobjectLoaderThread;
set_std set_mob;
#else
#define cMobjectLoaderThread mGDATA->mMobjectLoaderThread
#endif
class CMobjectLoaderThread
{
public:
    CMobjectLoaderThread(void)
    {
    }
    CMobjectLoaderThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, CMobjectLoaderThread, 0x004E2430, This);
#endif
    }
    capi GSThread* ECMobjectLoaderThread(GSThread* This, char a2)
    {
#ifndef USE_MY_GMOBJECT_LOADER

        CRET_ARG1(GSThread*, GSThread, ECMobjectLoaderThread, 0x004E24E0, This, char, a2);
        return result;

#else

        CMobjectLoaderThread::DCMobjectLoaderThread(This);
        if ((a2 & 1) != 0)
            operator delete(This);
        return This;

#endif
    }
    capi void GCMobjectLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GMOBJECT_LOADER

        CVOID_ARG0(GSThread, GCMobjectLoaderThread, 0x004E2510, This);

#else

        //sub_4E80F0(This);
        //operator delete(This->vftable);

#endif
    }
    capi void DCMobjectLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GMOBJECT_LOADER

        CVOID_ARG0(GSThread, DCMobjectLoaderThread, 0x004E2590, This);

#else

        //This->vftable = &CMobjectLoaderThreadVFTable;
        CMobjectLoaderThread::ExitThread(This);
        //sub_4E80F0(This->sset);
        //operator delete(*This->sset);
        //sub_4E80F0(&This->gThread.vftable);
        //operator delete(This->gThread.vftable);
        //CGSThread::DCGSThread(This);

#endif
    }

    //CGSThread
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
#ifndef USE_MY_GMOBJECT_LOADER

        return CCGSThread::Start(This, bIsStart, bCreateNormal);

#else

#ifdef USE_GMOBJECT_THREAD
        ZeroMemory(This, sizeof(*This));
        This->bIsStart = bIsStart;
        if (CMobjectLoaderThread::InitThread(This) == 1)
        {
            This->mHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)CMobjectLoaderThread::Run, This, CGS_TH_CREATE, &This->mID);
            if (This->mHandle != INVALID_HANDLE_VALUE)
                return 1;
        }
        CMobjectLoaderThread::ExitThread(This);
        if (This->bIsStart)
            CMobjectLoaderThread::ECMobjectLoaderThread(This, 1);

#endif
        return 0;

#endif
}
    //

    capi BOOL InitThread(GSThread* This)
    {
#ifndef USE_MY_GMOBJECT_LOADER

        CRET_ARG0(BOOL, GSThread, InitThread, 0x004E2690, This);

#else

        BOOL result = TRUE;

#ifdef USE_GMOBJECT_THREAD
        InitializeCriticalSection(&This->mLock);
#endif

#endif

        printf("CMobjectLoaderThread::InitThread.\n");
        return result;

    }
    capi DWORD Run(GSThread* This)
    {
#ifndef USE_MY_GMOBJECT_LOADER

        CRET_ARG0(DWORD, GSThread, Run, 0x004E26C0, This);

#else

        printf("CMobjectLoaderThread::Run.\n");

        int wnum = 0;
        This->mRunning = 1;

#ifdef USE_GMOBJECT_THREAD
        while (This->mRunning)
        {
            EnterCriticalSection(&This->mLock);
            wnum = set_ptr.size();
            LeaveCriticalSection(&This->mLock);
            if (wnum > 0)
            {
                EnterCriticalSection(&This->mLock);
                //sub_4E5A20(&thiS->gThread, &v10);
                set_std::iterator it = set_ptr.begin();
                GMOBJECT* That = (*it);
                LeaveCriticalSection(&This->mLock);
                if (That->Load(1))
                {
                    //printf("CMobjectLoaderThread::Load(%s,1)\n", That->mFileName );
                    That->SetUsedTime(mApp->hPostSecondsForLogic);
                }
                else
                {
                }
                EnterCriticalSection(&This->mLock);
                set_ptr.erase(it);
                LeaveCriticalSection(&This->mLock);
            }
            Sleep(1);
        }
#endif
        printf("CMobjectLoaderThread::Run finished.\n");
#endif

        return 1;
    }
    capi char ExitThread(GSThread* This)
    {
        printf("CMobjectLoaderThread::ExitThread.\n");

#ifndef USE_MY_GMOBJECT_LOADER

        CRET_ARG0(char, GSThread, ExitThread, 0x004E28B0, This);

#else

#ifdef USE_GMOBJECT_THREAD
        EnterCriticalSection(&This->mLock);
        //sub_4E4ED0(&this->gThread.vftable);
        set_ptr.clear();
        LeaveCriticalSection(&This->mLock);
        DeleteCriticalSection(&This->mLock);
#endif

#endif

        return 1;
    }
    capi BOOL PushJob(GSThread* This, void* data)
    {
        GMOBJECT* That = (GMOBJECT*)data;
#ifndef USE_MY_GMOBJECT_LOADER

        CRET_ARG1(BOOL, GSThread, PushJob, 0x004E2910, This, GMOBJECT*, That);
        return result;

#else

#ifdef USE_GMOBJECT_THREAD
        EnterCriticalSection(&This->mLock);
        if (That->mCheckValidState)
        {
            LeaveCriticalSection(&This->mLock);
            return 1;
        }
        set_std::iterator it = set_ptr.find(That);
        if (it == set_ptr.end()) {
            set_ptr.insert(That);
        }
        LeaveCriticalSection(&This->mLock);
#endif
        return 0;

#endif
    }
    capi void TerminateThread(GSThread* This)
    {
        //CVOID_ARG0( GSThread, TerminateThread, 0x004E2AE0, This );
        This->mRunning = 0;
        printf("CMobjectLoaderThread::TerminateThread.\n");
    }
};
CREATE_GSTHREAD(CMobjectLoaderThread, cMobjectLoaderThread)
#undef set_ptr
#undef set_std


#ifdef USE_MY_GSOUND_LOADER
#define set_ptr set_sou
#define set_std std::set<GSOUND*>
GSThread cSoundLoaderThread;
set_std set_sou;
#else
#define cSoundLoaderThread mGDATA->mSoundLoaderThread
#endif
class CSoundLoaderThread
{
public:
    CSoundLoaderThread(void)
    {
    }
    CSoundLoaderThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, CSoundLoaderThread, 0x004E2B00, This);
#endif
    }
    capi GSThread* ECSoundLoaderThread(GSThread* This, char a2)
    {
#ifndef USE_MY_GSOUND_LOADER

        CRET_ARG1(GSThread*, GSThread, ECSoundLoaderThread, 0x004E2BB0, This, char, a2);
        return result;

#else

        CSoundLoaderThread::DCSoundLoaderThread(This);
        if ((a2 & 1) != 0)
            operator delete(This);
        return This;

#endif
    }
    capi void GCSoundLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GSOUND_LOADER

        CVOID_ARG0(GSThread, GCSoundLoaderThread, 0x004E2BE0, This);

#else

        //sub_4E9680(This);
        //operator delete(This->vftable);

#endif
    }
    capi void DCSoundLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GSOUND_LOADER

        CVOID_ARG0(GSThread, DCSoundLoaderThread, 0x004E2C60, This);

#else

        //This->vftable = &CSoundLoaderThreadVFTable;
        CSoundLoaderThread::ExitThread(This);
        //sub_4E8820(This->sset);
        //operator delete(*This->sset);
        //sub_4E8820(&This->gThread.vftable);
        //operator delete(This->gThread.vftable);
        //CGSThread::DCGSThread(This);

#endif
    }

    //CGSThread
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
#ifndef USE_MY_GSOUND_LOADER

        CCGSThread::Start(This, bIsStart, bCreateNormal);

#else

#ifdef USE_GSOUND_THREAD
        //ZeroMemory(This, sizeof(*This));
        This->bIsStart = bIsStart;
        if (CSoundLoaderThread::InitThread(This) == 1)
        {
            This->mHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)CSoundLoaderThread::Run, This, CGS_TH_CREATE, &This->mID);
            if (This->mHandle != INVALID_HANDLE_VALUE)
                return 1;
        }
        CSoundLoaderThread::ExitThread(This);
        if (This->bIsStart)
            CSoundLoaderThread::ECSoundLoaderThread(This, 1);

#endif

#endif
        return 0;
    }
    //

    capi BOOL InitThread(GSThread* This)
    {
#ifndef USE_MY_GSOUND_LOADER

        CRET_ARG0(BOOL, GSThread, InitThread, 0x004E2D60, This);

#else

        BOOL result = TRUE;
#ifdef USE_GSOUND_THREAD
        InitializeCriticalSection(&This->mLock);
#endif

#endif

        printf("CSoundLoaderThread::InitThread.\n");
        return result;
    }
    capi DWORD Run(GSThread* This)
    {
#ifndef USE_MY_GSOUND_LOADER

        CRET_ARG0(DWORD, GSThread, Run, 0x004E2D90, This);

#else

        printf("CSoundLoaderThread::Run.\n");
        int wnum = 0;
        This->mRunning = 1;

#ifdef USE_GSOUND_THREAD
        while (This->mRunning)
        {
            EnterCriticalSection(&This->mLock);
            wnum = set_ptr.size();
            LeaveCriticalSection(&This->mLock);
            if (wnum > 0)
            {
                EnterCriticalSection(&This->mLock);
                //sub_4E5A20(&thiS->gThread, &v10);
                set_std::iterator it = set_ptr.begin();
                GSOUND* That = (*it);
                LeaveCriticalSection(&This->mLock);
                if (That->Load(1))
                {
                    //printf("CSoundLoaderThread::Load(%s,1)\n", That->mFileName );
                    That->SetUsedTime(mApp->hPostSecondsForLogic);
                }
                else
                {
                }
                EnterCriticalSection(&This->mLock);
                set_ptr.erase(it);
                LeaveCriticalSection(&This->mLock);
            }
            Sleep(1);
        }
#endif
        printf("CSoundLoaderThread::Run finished.\n");
#endif

        return 1;
    }
    capi char ExitThread(GSThread* This)
    {
        printf("CSoundLoaderThread::ExitThread.\n");

#ifndef USE_MY_GSOUND_LOADER

        CRET_ARG0(char, GSThread, ExitThread, 0x004E2F80, This);

#else

#ifdef USE_GSOUND_THREAD
        EnterCriticalSection(&This->mLock);
        //sub_4E58C0(&thiS->gThread.vftable);
        set_ptr.clear();
        LeaveCriticalSection(&This->mLock);
        DeleteCriticalSection(&This->mLock);
#endif

#endif

        return 1;
    }
    capi BOOL PushJob(GSThread* This, void* data)
    {
        GSOUND* That = (GSOUND*)data;
#ifndef USE_MY_GSOUND_LOADER

        CRET_ARG1(BOOL, GSThread, PushJob, 0x004E2FE0, This, GSOUND*, That);

#else

#ifdef USE_GSOUND_THREAD
        EnterCriticalSection(&This->mLock);
        if (That->mCheckValidState)
        {
            LeaveCriticalSection(&This->mLock);
            return 1;
        }
        set_std::iterator it = set_ptr.find(That);
        if (it == set_ptr.end()) {
            set_ptr.insert(That);
        }
        LeaveCriticalSection(&This->mLock);
#endif

        BOOL result = 0;
#endif
        return result;
    }
    capi void TerminateThread(GSThread* This)
    {
        //CVOID_ARG0( GSThread, TerminateThread, 0x004E31B0, This );
        This->mRunning = 0;
        printf("CSoundLoaderThread::TerminateThread.\n");
    }
    };
CREATE_GSTHREAD(CSoundLoaderThread, cSoundLoaderThread)
#undef set_ptr
#undef set_std

#ifdef USE_MY_GMOTION_LOADER
#define set_ptr set_mot
#define set_std std::set<GMOTION*>
GSThread cMotionLoaderThread;
set_std set_mot;
#else
#define cMotionLoaderThread mGDATA->mMotionLoaderThread
#endif
class CMotionLoaderThread
{
public:
    CMotionLoaderThread(void)
    {
    }
    CMotionLoaderThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, CMotionLoaderThread, 0x004E31D0, This);
#endif
    }
    capi GSThread* ECMotionLoaderThread(GSThread* This, char a2)
    {
#ifndef USE_MY_GMOTION_LOADER

        CRET_ARG1(GSThread*, GSThread, CMotionLoaderThread, 0x004E3280, This, char, a2);
        return result;

#else

        CMotionLoaderThread::DCMotionLoaderThread(This);
        if ((a2 & 1) != 0)
            operator delete(This);
        return This;

#endif
    }
    capi void GCMotionLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GMOTION_LOADER

        CVOID_ARG0(GSThread, GCMotionLoaderThread, 0x004E32B0, This);

#else

        //sub_4E80F0(This);
        //operator delete(This->vftable);

#endif

    }
    capi void DCMotionLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GMOTION_LOADER

        CVOID_ARG0(GSThread, DCMotionLoaderThread, 0x004E3330, This);

#else

        //This->vftable = &CMotionLoaderThreadVFTable;
        CMotionLoaderThread::ExitThread(This);
        //sub_4E8F50(This->sset);
        //operator delete(*This->sset);
        //sub_4E8F50(&This->gThread.vftable);
        //operator delete(This->gThread.vftable);
        //CGSThread::DCGSThread(This);

#endif
    }

    //CGSThread
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
#ifndef USE_MY_GMOTION_LOADER

        return CCGSThread::Start(This, bIsStart, bCreateNormal);

#else

#ifdef USE_GMOTION_THREAD
        ZeroMemory(This, sizeof(*This));
        This->bIsStart = bIsStart;
        if (CMotionLoaderThread::InitThread(This) == 1)
        {
            This->mHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)CMotionLoaderThread::Run, This, CGS_TH_CREATE, &This->mID);
            if (This->mHandle != INVALID_HANDLE_VALUE)
                return 1;
        }
        CMotionLoaderThread::ExitThread(This);
        if (This->bIsStart)
            CMotionLoaderThread::ECMotionLoaderThread(This, 1);

#endif
        return 0;

#endif
    }
    //

    capi BOOL InitThread(GSThread* This)
    {
#ifndef USE_MY_GMOTION_LOADER

        CRET_ARG0(BOOL, GSThread, InitThread, 0x004E3430, This);

#else

        BOOL result = TRUE;
#ifdef USE_GMOTION_THREAD
        InitializeCriticalSection(&This->mLock);
#endif

#endif

        printf("CMotionLoaderThread::InitThread.\n");
        return result;
    }
    capi DWORD Run(GSThread* This)
    {
#ifndef USE_MY_GMOTION_LOADER

        CRET_ARG0(DWORD, GSThread, Run, 0x004E3460, This);

#else

        printf("CMotionLoaderThread::Run.\n");

        int wnum = 0;
        This->mRunning = 1;

#ifdef USE_GMOTION_THREAD
        while (This->mRunning)
        {
            EnterCriticalSection(&This->mLock);
            wnum = set_ptr.size();
            LeaveCriticalSection(&This->mLock);
            if (wnum > 0)
            {
                EnterCriticalSection(&This->mLock);
                //sub_4E5A20(&thiS->gThread, &v10);
                set_std::iterator it = set_ptr.begin();
                GMOTION* That = (*it);
                LeaveCriticalSection(&This->mLock);
                if (That->Load(1))
                {
                    //printf("CMotionLoaderThread::Load(%s,1)\n", That->mFileName );
                    That->SetUsedTime(mApp->hPostSecondsForLogic);
                }
                else
                {
                }
                EnterCriticalSection(&This->mLock);
                set_ptr.erase(it);
                LeaveCriticalSection(&This->mLock);
            }
            Sleep(1);
        }
#endif
        printf("CMotionLoaderThread::Run finished.\n");
#endif

        return 1;

    }
    capi char ExitThread(GSThread* This)
    {
        printf("CMotionLoaderThread::ExitThread.\n");

#ifndef USE_MY_GMOTION_LOADER

        CRET_ARG0(char, GSThread, ExitThread, 0x004E3650, This);

#else

#ifdef USE_GMOTION_THREAD
        EnterCriticalSection(&This->mLock);
        //sub_4E62B0(&This->gThread.vftable);
        set_ptr.clear();
        LeaveCriticalSection(&This->mLock);
        DeleteCriticalSection(&This->mLock);
#endif

#endif

        return 1;
    }
    capi BOOL PushJob(GSThread* This, void* data)
    {
        GMOTION* That = (GMOTION*)data;
#ifndef USE_MY_GMOTION_LOADER

        CRET_ARG1(BOOL, GSThread, PushJob, 0x004E36B0, This, GMOTION*, That);
        return result;

#else

#ifdef USE_GMOTION_THREAD
        EnterCriticalSection(&This->mLock);
        if (That->mCheckValidState)
        {
            LeaveCriticalSection(&This->mLock);
            return 1;
        }
        set_std::iterator it = set_ptr.find(That);
        if (it == set_ptr.end()) {
            set_ptr.insert(That);
        }
        LeaveCriticalSection(&This->mLock);
#endif
        return 0;

#endif
    }
    capi void TerminateThread(GSThread* This)
    {
        //CVOID_ARG0( GSThread, TerminateThread, 0x004E3880, This );
        This->mRunning = 0;
        printf("CMotionLoaderThread::TerminateThread.\n");
    }
    };
CREATE_GSTHREAD(CMotionLoaderThread, cMotionLoaderThread)
#undef set_ptr
#undef set_std


#ifdef USE_MY_GSOBJECT_LOADER
#define set_ptr set_sob
#define set_std std::set<GSOBJECT*>
GSThread cSobjectLoaderThread;
set_std set_sob;
#else
#define cSobjectLoaderThread mGDATA->mSobjectLoaderThread
#endif
class CSobjectLoaderThread
{
public:
    CSobjectLoaderThread(void)
    {
    }
    CSobjectLoaderThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, CSobjectLoaderThread, 0x004E38A0, This);
#endif
}
    capi GSThread* ECSobjectLoaderThread(GSThread* This, char a2)
    {
#ifndef USE_MY_GSOBJECT_LOADER

        CRET_ARG1(GSThread*, GSThread, ECSobjectLoaderThread, 0x004E3950, This, char, a2);
        return result;

#else

        CSobjectLoaderThread::DCSobjectLoaderThread(This);
        if ((a2 & 1) != 0)
            operator delete(This);
        return This;

#endif
    }
    capi void GCSobjectLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_LOADER

        CVOID_ARG0(GSThread, GCSobjectLoaderThread, 0x004E3980, This);

#else

        //sub_4E9680(This);
        //operator delete(This->vftable);

#endif
    }
    capi void DCSobjectLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_LOADER

        CVOID_ARG0(GSThread, DCSobjectLoaderThread, 0x004E3A00, This);

#else

        //This->vftable = &CSobjectLoaderThreadVFTable;
        CSobjectLoaderThread::ExitThread(This);
        //sub_4E9680(This->sset);
        //operator delete(*This->sset);
        //sub_4E9680(&This->gThread.vftable);
        //operator delete(This->gThread.vftable);
        //CGSThread::DCGSThread(This);

#endif
    }

    //CGSThread
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
#ifndef USE_MY_GSOBJECT_LOADER

        return CCGSThread::Start(This, bIsStart, bCreateNormal);

#else

#ifdef USE_GSOBJECT_THREAD
        //ZeroMemory(This, sizeof(*This));
        This->bIsStart = bIsStart;
        if (CSobjectLoaderThread::InitThread(This) == 1)
        {
            This->mHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)CSobjectLoaderThread::Run, This, CGS_TH_CREATE, &This->mID);
            if (This->mHandle != INVALID_HANDLE_VALUE)
                return 1;
        }
        CSobjectLoaderThread::ExitThread(This);
        if (This->bIsStart)
            CSobjectLoaderThread::ECSobjectLoaderThread(This, 1);
#endif

        return 0;

#endif
    }
    //

    capi BOOL InitThread(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_LOADER

        CRET_ARG0(BOOL, GSThread, InitThread, 0x004E3B00, This);

#else

        BOOL result = TRUE;
#ifdef USE_GSOBJECT_THREAD
        InitializeCriticalSection(&This->mLock);
#endif

#endif

        printf("CSobjectLoaderThread::InitThread.\n");
        return result;
    }
    capi DWORD Run(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_LOADER

        CRET_ARG0(DWORD, GSThread, Run, 0x004E3B30, This);

#else

        printf("CSobjectLoaderThread::Run.\n");
        int wnum = 0;
        This->mRunning = 1;

#ifdef USE_GSOBJECT_THREAD
        while (This->mRunning)
        {
            EnterCriticalSection(&This->mLock);
            wnum = set_ptr.size();
            LeaveCriticalSection(&This->mLock);
            if (wnum > 0)
            {
                EnterCriticalSection(&This->mLock);
                //sub_4E5A20(&thiS->gThread, &v10);
                set_std::iterator it = set_ptr.begin();
                GSOBJECT* That = (*it);
                LeaveCriticalSection(&This->mLock);
                if (That->Load(1))
                {
                    //printf("CSobjectLoaderThread::Load(%s,1)\n", That->mFileName );
                    That->SetUsedTime(mApp->hPostSecondsForLogic);
                }
                else
                {
                }
                EnterCriticalSection(&This->mLock);
                set_ptr.erase(it);
                LeaveCriticalSection(&This->mLock);
            }
            Sleep(1);
        }
#endif
        printf("CSobjectLoaderThread::Run finished.\n");
#endif

        return 1;
        }
    capi char ExitThread(GSThread* This)
    {
        printf("CSobjectLoaderThread::ExitThread.\n");

#ifndef USE_MY_GSOBJECT_LOADER

        CRET_ARG0(char, GSThread, ExitThread, 0x004E3D20, This);

#else

#ifdef USE_GSOBJECT_THREAD
        EnterCriticalSection(&This->mLock);
        //sub_4E62B0(&thiS->gThread.vftable);
        set_ptr.clear();
        LeaveCriticalSection(&This->mLock);
        DeleteCriticalSection(&This->mLock);
#endif

#endif

        return 1;
    }
    capi BOOL PushJob(GSThread* This, void* data)
    {
        GSOBJECT* That = (GSOBJECT*)data;
#ifndef USE_MY_GSOBJECT_LOADER

        CRET_ARG1(BOOL, GSThread, PushJob, 0x004E3D80, This, GSOBJECT*, That);
        return result;

#else

#ifdef USE_GSOBJECT_THREAD
        EnterCriticalSection(&This->mLock);
        if (That->mCheckValidState)
        {
            LeaveCriticalSection(&This->mLock);
            return 1;
        }
        set_std::iterator it = set_ptr.find(That);
        if (it == set_ptr.end()) {
            set_ptr.insert(That);
        }
        LeaveCriticalSection(&This->mLock);
#endif

        return 0;

#endif

    }
    capi void TerminateThread(GSThread* This)
    {
        //CVOID_ARG0( GSThread, TerminateThread, 0x004E3F50, This );
        This->mRunning = 0;
        printf("CSobjectLoaderThread::TerminateThread.\n");
    }
};
CREATE_GSTHREAD(CSobjectLoaderThread, cSobjectLoaderThread)
#undef set_ptr
#undef set_std


#ifdef USE_MY_GSOBJECT_OLD_LOADER
#define set_ptr set_sob_old
#define set_std std::set<GSOBJECT_OLD*>
GSThread cSobjectOldLoaderThread;
set_std set_sob_old;
#else
#define cSobjectOldLoaderThread mGDATA->mSobjectOldLoaderThread
#endif
class CSobjectOldLoaderThread
{
public:
    CSobjectOldLoaderThread(void)
    {
    }
    CSobjectOldLoaderThread(GSThread* This)
    {
#ifndef _USREXE
        CVOID_ARG0(GSThread, CSobjectOldLoaderThread, 0x004E3F70, This);
#endif
    }
    capi GSThread* ECSobjectOldLoaderThread(GSThread* This, char a2)
    {
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CRET_ARG1(GSThread*, GSThread, ECSobjectOldLoaderThread, 0x004E4020, This, char, a2);

#else

        CSobjectOldLoaderThread::DCSobjectOldLoaderThread(This);
        if ((a2 & 1) != 0)
            operator delete(This);
        return This;

#endif
    }
    capi void GCSobjectOldLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CVOID_ARG0(GSThread, GCSobjectOldLoaderThread, 0x004E4050, This);

#else

        //sub_4E9DB0(This);
        //operator delete(This->vftable);

#endif
    }
    capi void DCSobjectOldLoaderThread(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CVOID_ARG0(GSThread, DCSobjectOldLoaderThread, 0x004E40D0, This);

#else

        //This->vftable = &CSobjectOldLoaderThreadVFTable;
        CSobjectOldLoaderThread::ExitThread(This);
        //sub_4E9DB0(This->sset);
        //operator delete(*This->sset);
        //sub_4E9DB0(&This->gThread.vftable);
        //operator delete(This->gThread.vftable);
        //CGSThread::DCGSThread(This);

#endif
    }

    //CGSThread
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
        BYTE result = 0;
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        result = CCGSThread::Start(This, bIsStart, bCreateNormal);

#else

#ifdef USE_GSOBJECT_OLD_THREAD
        ZeroMemory(This, sizeof(*This));
        This->bIsStart = bIsStart;
        if (CSobjectOldLoaderThread::InitThread(This) == 1)
        {
            This->mHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)CSobjectOldLoaderThread::Run, This, CGS_TH_CREATE, &This->mID);
            if (This->mHandle != INVALID_HANDLE_VALUE)
                return 1;
        }
        CSobjectOldLoaderThread::ExitThread(This);
        if (This->bIsStart)
            CSobjectOldLoaderThread::ECSobjectOldLoaderThread(This, 1);

#endif

#endif
        return 0;
        }
    //

    capi BOOL InitThread(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CRET_ARG0(BOOL, GSThread, InitThread, 0x004E41D0, This);

#else

        BOOL result = TRUE;
#ifdef USE_GSOBJECT_OLD_THREAD
        InitializeCriticalSection(&This->mLock);
#endif

#endif

        printf("CSobjectOldLoaderThread::InitThread.\n");
        return result;
    }
    capi DWORD Run(GSThread* This)
    {
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CRET_ARG0(DWORD, GSThread, Run, 0x004E4200, This);

#else

        printf("CSobjectOldLoaderThread::Run.\n");
        int wnum = 0;
        This->mRunning = 1;

#ifdef USE_GSOBJECT_OLD_THREAD
        while (This->mRunning)
        {
            EnterCriticalSection(&This->mLock);
            wnum = set_ptr.size();
            LeaveCriticalSection(&This->mLock);
            if (wnum > 0)
            {
                EnterCriticalSection(&This->mLock);
                //sub_4E5A20(&thiS->gThread, &v10);
                set_std::iterator it = set_ptr.begin();
                GSOBJECT_OLD* That = (*it);
                LeaveCriticalSection(&This->mLock);
                if (That->Load(1))
                {
                    //printf("CSobjectOldLoaderThread::Load(%s,1)\n", That->mFileName );
                    That->SetUsedTime(mApp->hPostSecondsForLogic);
                }
                else
                {
                }
                EnterCriticalSection(&This->mLock);
                set_ptr.erase(it);
                LeaveCriticalSection(&This->mLock);
            }
            Sleep(1);
        }
#endif
        printf("CSobjectOldLoaderThread::Run finished.\n");
#endif

        return 1;
            }
    capi char ExitThread(GSThread* This)
    {
        printf("CSobjectOldLoaderThread::ExitThread.\n");

#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CRET_ARG0(char, GSThread, ExitThread, 0x004E43F0, This);

#else

#ifdef USE_GSOBJECT_OLD_THREAD
        EnterCriticalSection(&This->mLock);
        //sub_4E62B0(&thiS->gThread.vftable);
        set_ptr.clear();
        LeaveCriticalSection(&This->mLock);
        DeleteCriticalSection(&This->mLock);
#endif

#endif

        return 1;
    }
    capi BOOL PushJob(GSThread* This, void* data)
    {
        GSOBJECT_OLD* That = (GSOBJECT_OLD*)data;
#ifndef USE_MY_GSOBJECT_OLD_LOADER

        CRET_ARG1(BOOL, GSThread, PushJob, 0x004E4450, This, GSOBJECT_OLD*, That);
        return result;

#else

#ifdef USE_GSOBJECT_OLD_THREAD
        EnterCriticalSection(&This->mLock);
        if (That->mCheckValidState)
        {
            LeaveCriticalSection(&This->mLock);
            return 1;
        }
        set_std::iterator it = set_ptr.find(That);
        if (it == set_ptr.end()) {
            set_ptr.insert(That);
        }
        LeaveCriticalSection(&This->mLock);
#endif
        return 0;

#endif

    }
    capi void TerminateThread(GSThread* This)
    {
        //CVOID_ARG0( GSThread, TerminateThread, 0x004E4620, This );
        This->mRunning = 0;
        printf("CSobjectOldLoaderThread::TerminateThread.\n");
    }
        };
CREATE_GSTHREAD(CSobjectOldLoaderThread, cSobjectOldLoaderThread)
#undef set_ptr
#undef set_std

#ifdef USE_MY_GSOBJECT3_LOADER
#define set_ptr set_sob3
#define set_std std::set<GSOBJECT3*>
GSThread cSobject3LoaderThread;
set_std set_sob3;
#else
#define cSobjectOldLoaderThread mGDATA->mSobjectOldLoaderThread
#endif
class CSobject3LoaderThread
{
public:
    CSobject3LoaderThread(void)
    {
    }
    CSobject3LoaderThread(GSThread* This)
    {
    }
    capi GSThread* ECSobject3LoaderThread(GSThread* This, char a2)
    {
        CSobject3LoaderThread::DCSobject3LoaderThread(This);
        if ((a2 & 1) != 0)
            operator delete(This);
        return This;
    }
    capi void GCSobject3LoaderThread(GSThread* This)
    {
    }
    capi void DCSobject3LoaderThread(GSThread* This)
    {
        CSobject3LoaderThread::ExitThread(This);
    }

    //CGSThread
    capi BYTE Start(GSThread* This, bool bIsStart, bool bCreateNormal)
    {
        BYTE result = 0;

#ifdef USE_GSOBJECT3_THREAD
        ZeroMemory(This, sizeof(*This));
        This->bIsStart = bIsStart;
        if (CSobject3LoaderThread::InitThread(This) == 1)
        {
            This->mHandle = CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)CSobject3LoaderThread::Run, This, CGS_TH_CREATE, &This->mID);
            if (This->mHandle != INVALID_HANDLE_VALUE)
                return 1;
        }
        CSobject3LoaderThread::ExitThread(This);
        if (This->bIsStart)
            CSobject3LoaderThread::ECSobject3LoaderThread(This, 1);

#endif
        return 0;
    }
    //

    capi BOOL InitThread(GSThread* This)
    {
        BOOL result = TRUE;
#ifdef USE_GSOBJECT3_THREAD
        InitializeCriticalSection(&This->mLock);
#endif

        printf("CSobject3LoaderThread::InitThread.\n");
        return result;
    }
    capi DWORD Run(GSThread* This)
    {
        printf("CSobject3LoaderThread::Run.\n");
        int wnum = 0;
        This->mRunning = 1;

#ifdef USE_GSOBJECT3_THREAD
        while (This->mRunning)
        {
            EnterCriticalSection(&This->mLock);
            wnum = set_ptr.size();
            LeaveCriticalSection(&This->mLock);
            if (wnum > 0)
            {
                EnterCriticalSection(&This->mLock);
                //sub_4E5A20(&thiS->gThread, &v10);
                set_std::iterator it = set_ptr.begin();
                GSOBJECT3* That = (*it);
                LeaveCriticalSection(&This->mLock);
                if (That->Load(1))
                {
                    //printf("CSobject3LoaderThread::Load(%s,1)\n", That->mFileName );
                    That->SetUsedTime(mApp->hPostSecondsForLogic);
                }
                else
                {
                }
                EnterCriticalSection(&This->mLock);
                set_ptr.erase(it);
                LeaveCriticalSection(&This->mLock);
            }
            Sleep(1);
        }
#endif
        printf("CSobject3LoaderThread::Run finished.\n");
        return 1;
    }
    capi char ExitThread(GSThread* This)
    {
        printf("CSobject3LoaderThread::ExitThread.\n");

#ifdef USE_GSOBJECT3_THREAD
        EnterCriticalSection(&This->mLock);
        //sub_4E62B0(&thiS->gThread.vftable);
        set_ptr.clear();
        LeaveCriticalSection(&This->mLock);
        DeleteCriticalSection(&This->mLock);
#endif

        return 1;
    }
    capi BOOL PushJob(GSThread* This, void* data)
    {
        GSOBJECT3* That = (GSOBJECT3*)data;
#ifdef USE_GSOBJECT3_THREAD
        EnterCriticalSection(&This->mLock);
        if (That->mCheckValidState)
        {
            LeaveCriticalSection(&This->mLock);
            return 1;
        }
        set_std::iterator it = set_ptr.find(That);
        if (it == set_ptr.end()) {
            set_ptr.insert(That);
        }
        LeaveCriticalSection(&This->mLock);
#endif
        return 0;
    }
    capi void TerminateThread(GSThread* This)
    {
        //CVOID_ARG0( GSThread, TerminateThread, 0x004E4620, This );
        This->mRunning = 0;
        printf("CSobject3LoaderThread::TerminateThread.\n");
    }
};
CREATE_GSTHREAD(CSobject3LoaderThread, cSobject3LoaderThread)
#undef set_ptr
#undef set_std