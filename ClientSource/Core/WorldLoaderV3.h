#pragma once

//#define USE_WORLD_LOADER_V3

#ifdef USE_WORLD_LOADER_V3

class GWORLD;
class WorldLoader
{
public:
    BOOL bUseLoaderThread;
    BOOL bLoadWG;
    BOOL bLoadWO;
    BOOL bLoadWP;
    BOOL isCreated;

    WorldLoader();

    static DWORD Start();
    static DWORD Start2();
    static DWORD Start3();

    static void Create();
    static void Create3();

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