#include "H01_Platform.h"

#include "WorldLoader.h"

#ifdef USE_WORLD_LOADER
#ifdef GXD_LIB
BOOL mWorldLoader_bUseLoaderThread = FALSE;
BOOL mWorldLoader_bLoadWG = FALSE;
BOOL mWorldLoader_bLoadWO = FALSE;
BOOL mWorldLoader_bLoadWP = FALSE;
#endif

#ifndef GXD_LIB
char wgFileName[MAX_PATH];
char woFileName[MAX_PATH];
char wpFileName[MAX_PATH];
char wm1FileName[MAX_PATH];
char wm2FileName[MAX_PATH];
char wm3FileName[MAX_PATH];
char bmgFileName[MAX_PATH];

#endif


extern void MainPlaySound(BOOL fromThread);
WorldLoader mWorldLoader;
WorldLoader::WorldLoader()
{
    bUseLoaderThread = FALSE;
    bLoadWG=FALSE;
    bLoadWO=FALSE;
    bLoadWP=FALSE;
}

DWORD WorldLoader::Start()
{
    #ifndef USE_WORLD_LOADER_V2
    for (int i = 1; i < 13; i++)
    #else
    for (int i = 1; i < 8; i++)
    #endif
        mGDATA->mZONE.Load(mMYINFO->mNextZoneNumber, i);
    return 0;
}

DWORD WorldLoader::Start2()
{
    char tFileName[1000];
    int tZoneNumber = mMYINFO->mNextZoneNumber;
    int v9 = mGDATA->mZONE.GetRealDataNumberForWORLD(tZoneNumber);
    if (v9 != -1)
    {
        sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d_MINIMAP01.IMG", v9);
        mGDATA->mZONE.mMINIMAP[0].Load(tFileName);
    }
    int v10 = mGDATA->mZONE.GetRealDataNumberForWORLD(tZoneNumber);
    if (v10 != -1)
    {
        sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d_MINIMAP02.IMG", v10);
        mGDATA->mZONE.mMINIMAP[1].Load(tFileName);
    }
    int v11 = mGDATA->mZONE.GetRealDataNumberForWORLD(tZoneNumber);
    if (v11 != -1)
    {
        sprintf(tFileName, "G03_GDATA\\D07_GWORLD\\Z%03d_MINIMAP03.IMG", v11);
        mGDATA->mZONE.mMINIMAP[2].Load(tFileName);
    }
    int v12 = mGDATA->mZONE.GetRealDataNumberForWORLD(tZoneNumber);
    if (v12 != -1)
    {
        sprintf(tFileName, "G03_GDATA\\D09_WSOUND\\Z%03d\\Z%03d.WSOUND", v12, v12);
        mGDATA->mZONE.mWSOUND.Load(tFileName);
    }
    int v13 = mGDATA->mZONE.GetRealDataNumberForWORLD(tZoneNumber);
    if (v13 != -1)
    {
        sprintf(tFileName, "G03_GDATA\\D10_WORLDBGM\\Z%03d.BGM", v13);
        SOUNDDATA_FOR_GXD* s = (SOUNDDATA_FOR_GXD*)&mGDATA->mZONE.mBGM;
        s->LoadFromOGG(tFileName, 1, 1, 1);
    }
    return 0;
}

void WorldLoader::Create()
{
    mWorldLoader_bUseLoaderThread = mWorldLoader.bUseLoaderThread;
    mWorldLoader_bLoadWG = mWorldLoader.bLoadWG = FALSE;
    mWorldLoader_bLoadWO = mWorldLoader.bLoadWO = FALSE;
    mWorldLoader_bLoadWP = mWorldLoader.bLoadWP = FALSE;
    CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)WorldLoader::Start, NULL, CREATE_ALWAYS, NULL);
}

DWORD WorldLoader::LoadWGThread(void* This)
{
    WORLD_FOR_GXD* w = (WORLD_FOR_GXD*)This;
    w->LoadWG(wgFileName, 1, 1);
    #ifdef USE_WORLD_LOADER_V2
    mWorldLoader.bLoadWG = TRUE;
    #else
    mWorldLoader.bLoadWG = mWorldLoader_bLoadWG;
    #endif
    return 0;
}

DWORD WorldLoader::LoadWOThread(void* This)
{
    WORLD_FOR_GXD* w = (WORLD_FOR_GXD*)This;
    w->LoadWO(woFileName, 1, 1);
    #ifdef USE_WORLD_LOADER_V2
    mWorldLoader.bLoadWO = TRUE;
    #else
    mWorldLoader.bLoadWO = mWorldLoader_bLoadWO;
    #endif
    return 0;
}

DWORD WorldLoader::LoadWPThread(void* This)
{
    WORLD_FOR_GXD* w = (WORLD_FOR_GXD*)This;
    w->LoadWP(wpFileName, 1, 1);
    #ifdef USE_WORLD_LOADER_V2
    mWorldLoader.bLoadWP = TRUE;
    #else
    mWorldLoader.bLoadWP = mWorldLoader_bLoadWP;
    #endif
    return 0;
}

DWORD WorldLoader::LoadWM1Thread(void* This)
{
    WORLD_FOR_GXD* w = (WORLD_FOR_GXD*)This;
    w->LoadWM(wm1FileName);
    return 0;
}

DWORD WorldLoader::LoadWM2Thread(void* This)
{
    WORLD_FOR_GXD* w = (WORLD_FOR_GXD*)This;
    w->LoadWM(wm2FileName);
    return 0;
}

DWORD WorldLoader::LoadWM3Thread(void* This)
{
    WORLD_FOR_GXD* w = (WORLD_FOR_GXD*)This;
    w->LoadWM(wm3FileName);
    return 0;
}

DWORD WorldLoader::LoadBMGThread(void* This)
{
    SOUNDDATA_FOR_GXD* s = (SOUNDDATA_FOR_GXD*)This;
    if (s->LoadFromOGG(bmgFileName, 1, 1, 1))
    {
        #ifdef USE_WORLD_LOADER
        if (mWorldLoader.bUseLoaderThread)
        {
            MainPlaySound(true);
        }
        #endif
    }
    return 0;
}

void WorldLoader::WG(GWORLD* This, char* tFileName)
{
    ZeroMemory(wgFileName, MAX_PATH);
    strcpy(wgFileName, tFileName);
    #ifdef USE_WORLD_LOADER
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadWGThread, &This->mWORLD, CREATE_ALWAYS, NULL);
    else
    #endif
        LoadWGThread(&This->mWORLD);
}
void WorldLoader::WO(GWORLD* This, char* tFileName)
{
    ZeroMemory(woFileName, MAX_PATH);
    strcpy(woFileName, tFileName);
    #ifdef USE_WORLD_LOADER
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadWOThread, &This->mWORLD, CREATE_ALWAYS, NULL);
    else
    #endif
        LoadWOThread(&This->mWORLD);
}
void WorldLoader::WP(GWORLD* This, char* tFileName)
{
    ZeroMemory(wpFileName, MAX_PATH);
    strcpy(wpFileName, tFileName);
    #ifdef USE_WORLD_LOADER
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadWPThread, &This->mWORLD, CREATE_ALWAYS, NULL);
    else
    #endif
        LoadWPThread(&This->mWORLD);
}
void WorldLoader::WM1(GWORLD* This, char* tFileName)
{
    ZeroMemory(wm1FileName, MAX_PATH);
    strcpy(wm1FileName, tFileName);
    #ifdef USE_WORLD_LOADER
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadWM1Thread, &This->mRANGE1, CREATE_ALWAYS, NULL);
    else
    #endif
        LoadWM1Thread(&This->mRANGE1);
}
void WorldLoader::WM2(GWORLD* This, char* tFileName)
{
    ZeroMemory(wm2FileName, MAX_PATH);
    strcpy(wm2FileName, tFileName);
    #ifdef USE_WORLD_LOADER
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadWM2Thread, &This->mRANGE2, CREATE_ALWAYS, NULL);
    else
    #endif
        LoadWM2Thread(&This->mRANGE2);
}
void WorldLoader::WM3(GWORLD* This, char* tFileName)
{
    ZeroMemory(wm3FileName, MAX_PATH);
    strcpy(wm3FileName, tFileName);
    #ifdef USE_WORLD_LOADER
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadWM3Thread, &This->mRANGE3, CREATE_ALWAYS, NULL);
    else
    #endif
        LoadWM3Thread(&This->mRANGE3);
}
void WorldLoader::BMG(GWORLD* This, char* tFileName)
{
    ZeroMemory(bmgFileName, MAX_PATH);
    strcpy(bmgFileName, tFileName);
    if (mWorldLoader.bUseLoaderThread)
        CreateThread(NULL, NULL, (LPTHREAD_START_ROUTINE)LoadBMGThread, &This->mBGM, CREATE_ALWAYS, NULL);
    else
        LoadBMGThread(&This->mBGM);
}

void WorldLoader::Save()
{
    //WritePrivateProfileStringA("SETTING", "FastLoad", mWorldLoader.bUseLoaderThread == 0 ? "0" : "1", "./Language.INI");
}

#endif
