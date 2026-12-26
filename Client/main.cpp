#include "H01_Platform.h"

#pragma comment(lib, "d3d9.lib")
#pragma comment(lib, "d3dx9.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "dsound.lib")
#pragma comment(lib, "dinput8.lib")
#pragma comment(lib, "imm32.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "liblz4.lib")
#pragma comment(lib, "iphlpapi.lib")

#ifdef _USREXE

#define USE_JSON
#ifdef USE_JSON
#pragma comment(lib, "TwelveSky2CJSON-MT.lib")
#endif

//#pragma comment(lib, "TwelveSky2Detour-MT.lib")
#pragma comment(lib, "TwelveSky2IMGUI-MT.lib")
#else

#pragma comment(lib, "TwelveSky2Detour-MD.lib")
#pragma comment(lib, "TwelveSky2IMGUI-MD.lib")

#ifdef USE_JSON
#pragma comment(lib, "TwelveSky2CJSON-MD.lib")
#endif

#endif

#ifdef LNW33
#pragma comment(lib, "awesomium.lib")
#endif

//#pragma comment(lib, "TwelveSky2PostProcessing.lib")

BOOL __main__( HMODULE hModule = NULL, DWORD ul_reason_for_call = DLL_PROCESS_ATTACH, LPVOID lpReserved = NULL )
{
	switch ( ul_reason_for_call )
	{
	case DLL_PROCESS_ATTACH:
		DllInit( hModule );
		break;
	case DLL_PROCESS_DETACH:
		DllExit();
		break;
	}
	return TRUE;
}

extern "C" BOOL WINAPI DllMain( HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved )
{
	return __main__( hModule, ul_reason_for_call, lpReserved );
}
