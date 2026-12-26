#pragma once

//#define USE_WORLD_LOADER
//#define USE_WORLD_LOADER_V2

#ifdef USE_WORLD_LOADER
extern BOOL mWorldLoader_bUseLoaderThread;
extern BOOL mWorldLoader_bLoadWG;
extern BOOL mWorldLoader_bLoadWO;
extern BOOL mWorldLoader_bLoadWP;


#ifndef GXD_LIB
class WorldLoader
{
public:
    BOOL bUseLoaderThread;
    BOOL bLoadWG;
    BOOL bLoadWO;
    BOOL bLoadWP;

    WorldLoader();

    static DWORD Start();
    static DWORD Start2();
    static void Create();
    static DWORD LoadWGThread(void* This);
    static DWORD LoadWOThread(void* This);
    static DWORD LoadWPThread(void* This);
    static DWORD LoadWM1Thread(void* This);
    static DWORD LoadWM2Thread(void* This);
    static DWORD LoadWM3Thread(void* This);
    static DWORD LoadBMGThread(void* This);
    static void WG(GWORLD* This, char* tFileName);
    static void WO(GWORLD* This, char* tFileName);
    static void WP(GWORLD* This, char* tFileName);
    static void WM1(GWORLD* This, char* tFileName);
    static void WM2(GWORLD* This, char* tFileName);
    static void WM3(GWORLD* This, char* tFileName);
    static void BMG(GWORLD* This, char* tFileName);
    static void Save();
};

extern WorldLoader mWorldLoader;
#endif

#endif