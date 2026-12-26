#include <Windows.h>
#include <stdio.h>

BOOL __main__(HMODULE hModule = NULL, DWORD ul_reason_for_call = DLL_PROCESS_ATTACH, LPVOID lpReserved = NULL)
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		break;
	case DLL_PROCESS_DETACH:
		break;
	}
	return TRUE;
}

extern "C" BOOL WINAPI DllMain(HMODULE hModule, DWORD  ul_reason_for_call, LPVOID lpReserved)
{
	return __main__(hModule, ul_reason_for_call, lpReserved);
}
