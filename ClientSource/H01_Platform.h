#pragma once

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
//#define DIRECTINPUT_VERSION 0x0800
//#define DIRECTSOUND_VERSION 0x0900


#ifndef _USREXE

#define _WINSOCKAPI_
#include <Windows.h>
#define DETOURS_INTERNAL
#include "Lib/Detours/detours.h"
#include "Lib/Detours/Patchs.h"
#define NDT(addr, func) DWORD dword_##addr = addr; LONG err_##addr = DetourAttach(&(LPVOID&)dword_##addr, &func); if(err_##addr) NormalMessageBox( "!Hook -> " #addr " : Code = %d", err_##addr );
#define SDT(addr, func) O##_##func = (T##_##func)addr; LONG err_##addr = DetourAttach(&(LPVOID&)O##_##func, &##func); if(err_##addr) NormalMessageBox( "!Hook -> " #addr " : Code = %d", err_##addr );
#define ODT(addr, cls, func) O##cls##_##func = (T##cls##_##func)addr; LONG err_##addr = DetourAttach(&(LPVOID&)O##cls##_##func, &cls##::##func); if(err_##addr) NormalMessageBox( "!Hook -> " #addr " : Code = %d", err_##addr );
#define CDT(addr, cls, func) O##cls##_##func = (T##cls##_##func)addr; LONG err_##addr = DetourAttach(&(LPVOID&)O##cls##_##func, &C##cls##::##func); if(err_##addr) NormalMessageBox( "!Hook -> " #addr " : Code = %d", err_##addr );

#else

#define NDT(addr, func)
#define SDT(addr, func)
#define ODT(addr, cls, func)
#define CDT(addr, cls, func)

#endif

#ifndef TS2_LIB







//#define PLATFORM_NAME "TwelveSky2Mix"
extern char* PLATFORM_NAME;

//#include <Windows.h>
//#include <time.h>
//#include <string.h>
//#include <Psapi.h>
//#include <Shlwapi.h>
//#include <WinInet.h>
//#include <iphlpapi.h>
//#include <TlHelp32.h>
//#include <wincrypt.h>
//#include <WinTrust.h>
//#include <mscat.h>
//#include <Softpub.h>
//#include <AccCtrl.h>
//#include <Aclapi.h>
//#include <memory>
//#include <algorithm>
//#include <string>
//#include <vector>
//#include <map>
//#include <d3d9.h>
//#include <d3dx9.h>
//#include <dinput.h>
//#include <dsound.h>
//
//#pragma comment(lib, "Shlwapi.lib")
//#pragma comment( lib, "Psapi.lib" )
//#pragma comment( lib, "ws2_32.lib" )
//#pragma comment( lib, "winmm.lib" )
//#pragma comment( lib, "imm32.lib" )


#pragma warning( disable : 4996 )
#pragma warning( disable : 4731 )

#define STDCALL __stdcall
#define THISCALL __thiscall
#define FASTCALL __fastcall


#include "Core/GXD/GXD.h"
#include "Core/TW2AddIn/GXDHeader.h"
#include "Core/Themida/ThemidaSDK.h"
#pragma comment(lib, "SecureEngineSDK32.lib")

#ifndef GXD_LIB

#undef _WINSOCKAPI_
#include <WinSock2.h>

#define STATIC_API	inline static
#include "Protocol/DEFINE.h"
#include "Protocol/STRUCT.h"



extern UINT auto_cpu_gpu;
extern UINT new_fps;
extern void DllExit();
extern int DllInit( HMODULE hModule );
extern BOOL IsLocalClient();
extern char* DatHelper(int tNummber);
extern char* ImgHelper(int tNumber1, int tNumber2 = 0);
extern void SetCustomFont();
extern void SetCustomLanguage();
extern void GetIP(char* tIP);
extern int GetLoginPort();
extern char hLanguage[100];

extern LRESULT CALLBACK WinMainProcedure(HWND hWnd, UINT nMss, WPARAM wPrm, LPARAM lPrm);
extern BOOL ApplicationInit(HINSTANCE hThis, HWND hWnd);
extern void ApplicationFree();
extern void ApplicationMain();

struct APP
{
	float hPresentElapsedSeconds;
	HWND hMainWindow;
	float hPostSecondsForFrame;
	float hPostSecondsForMemory;
	#ifdef KR
	char mGameGuardMessage[1000];
	#endif
	HINSTANCE hMainInstance;
	#ifdef KR
	void* mValueForNPROTECT;
	#endif
	float hPostSecondsForLogic;
	#ifdef KR
	void* pNPGL;
	BOOL mCheckNPROTECT;
	#endif
	BOOL hActiveProgram;
	BOOL hAbortProgram;
	int hFrameStage;
	float hUpdateTimeNew;
};
extern APP* mApp;

#include "CInnerAuto.h"

#include "H02_GTransfer.h"
#include "H03_GData.h"
#include "H04_GInput.h"
#include "H05_GMain.h"
#include "H06_GPlay.h"



#include "GameData/GameData.h"
#include "GameConfig/GameConfig.h"
#include "GameSystem/GameSystem.h"


static char* aEmptyChar = "";
static char mMoveZoneString[MAX_MESSAGE_LENGTH];
static char mMoveZoneString2[MAX_MESSAGE_LENGTH];

extern CInnerAuto* mCInnerAuto;

extern FONTDATA* mFONTDATA;
extern POINTER* mPOINTER;
extern GAMENOTICE* mGAMENOTICE;
extern ZONENAME* mZONENAME;
extern MESSAGE* mMESSAGE;
extern FONTCOLOR* mFONTCOLOR;
extern GAMEOPTION* mGAMEOPTION;
extern ZONEMAININFO* mZONEMAININFO;
extern ZONENPCINFO* mZONENPCINFO;
extern ZONEMOVEINFO* mZONEMOVEINFO;

extern BOOL IsShowDamage();
extern void SetShowDamage(BOOL value);


#define NPCUI_INIT(idx) { \
    int i; \
    nWorkIdx = idx; \
    for ( i = 0; i < 100; i++ ) \
        bIsClick[i] = 0; \
    mINVENUI->Set(); \
}

#undef MessageBox
#define MessageBox( lpText ) MessageBoxA( NULL, lpText, PLATFORM_NAME, ( MB_OK | MB_SYSTEMMODAL ) )
inline static VOID CALLBACK MessageBoxCallBack(HWND, UINT, UINT_PTR, DWORD)
{
	DllExit();
}
#define MBCB( str ) SetTimer( NULL, 1, 5000, (TIMERPROC)MessageBoxCallBack ); MessageBox( str ); 
static int NormalMessageBox(const char* lpText, ...)
{
	char tBuffer[1000];
	va_list args;
	va_start(args, lpText);
	vsprintf(tBuffer, lpText, args);
	va_end(args);
	MessageBoxA(NULL, tBuffer, PLATFORM_NAME, MB_OK | MB_SYSTEMMODAL);
	return 0;
}

#endif




#define ELP_BEGIN()
#define ELP_END(...)



#else

#include <Windows.h>

//-------------------------------------------------------------------------------------------------
//_WIN32_WINDOWS
//-------------------------------------------------------------------------------------------------
#define _WIN32_WINDOWS												0x0500
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//WIN32_LEAN_AND_MEAN
//-------------------------------------------------------------------------------------------------
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//DIRECTINPUT_VERSION
//-------------------------------------------------------------------------------------------------
#define DIRECTINPUT_VERSION											0x0800
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
//DIRECTSOUND_VERSION
//-------------------------------------------------------------------------------------------------
#define DIRECTSOUND_VERSION											0x0900
//-------------------------------------------------------------------------------------------------

#endif