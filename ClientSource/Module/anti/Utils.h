#pragma once

#include <string>
#include <vector>

#include <Windows.h>
#include <winternl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <IPTypes.h>
#include <Iphlpapi.h>
#include <icmpapi.h>
#include <Psapi.h>
#include <Shlwapi.h>
#include <ShlObj.h>
#include <stdarg.h>
#include <tchar.h>
#include <strsafe.h>
#include <time.h>
#include <TlHelp32.h>
#include <Wbemidl.h>
#include <devguid.h>    // Device guids
#include <winioctl.h>	// IOCTL
#include <intrin.h>		// cpuid()
#include <locale.h>		// 64-bit wchar atoi
#include <powrprof.h>	// check_power_modes()
#include <SetupAPI.h>
#include <algorithm>
#include <cctype>
#include <slpublic.h> // SLIsGenuineLocal

#pragma comment(lib, "wbemuuid.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "Mpr.lib")
#pragma comment(lib, "Iphlpapi.lib")
#pragma comment(lib, "Shlwapi.lib")
#pragma comment(lib, "Psapi.lib")
#pragma comment(lib, "wbemuuid.lib")
#pragma comment(lib, "Winmm.lib")
#pragma comment(lib, "setupapi.lib")
#pragma comment(lib, "powrprof.lib")
#pragma comment(lib, "Slwga.lib")


extern BOOL IsWoW64();
extern PVOID64 GetPeb64();
extern BOOL Is_RegKeyValueExists(HKEY hKey, const TCHAR* lpSubKey, const TCHAR* lpValueName, const TCHAR* search_str);
extern BOOL Is_RegKeyExists(HKEY hKey, const TCHAR* lpSubKey);
extern BOOL is_FileExists(TCHAR* szPath);
extern BOOL is_DirectoryExists(TCHAR* szPath);
extern BOOL check_mac_addr(const TCHAR* szMac);
extern BOOL check_adapter_name(const TCHAR* szName);
extern BOOL GetOSDisplayString(LPTSTR pszOS);
extern BOOL IsWindowsVista();
extern BOOL IsWindows7();
extern BOOL IsWindows8or8PointOne();
extern DWORD GetProccessIDByName(TCHAR* szProcessNameTarget);
extern DWORD GetProcessIdFromName(LPCTSTR ProcessName);
extern BOOL SetPrivilege(HANDLE, LPCTSTR, BOOL);
extern BOOL SetDebugPrivileges(VOID);
extern DWORD GetMainThreadId(DWORD pid);
extern BOOL InitWMI(IWbemServices** pSvc, IWbemLocator** pLoc, const TCHAR* szNetworkResource);
extern BOOL ExecWMIQuery(IWbemServices** pSvc, IWbemLocator** pLoc, IEnumWbemClassObject** pEnumerator, const TCHAR* szQuery);
extern ULONG get_idt_base();
extern ULONG get_ldt_base();
extern ULONG get_gdt_base();
extern BOOL IsElevated();
extern BOOL find_str_in_data(PBYTE needle, size_t needleLen, PBYTE haystack, size_t haystackLen);
extern UINT enum_system_firmware_tables(_In_ DWORD FirmwareTableProviderSignature, _Out_ PVOID pFirmwareTableBuffer, _In_ DWORD BufferSize);
extern PBYTE get_system_firmware(_In_ DWORD signature, _In_ DWORD table, _Out_ PDWORD pBufferSize);
extern bool attempt_to_read_memory(void* addr, void* buf, int size);
extern bool attempt_to_read_memory_wow64(PVOID buffer, DWORD size, PVOID64 address);
extern bool attempt_to_read_memory_wow64(PVOID buffer, DWORD size, ULONGLONG address);
extern std::vector<PMEMORY_BASIC_INFORMATION>* enumerate_memory();
extern std::vector<PMEMORY_BASIC_INFORMATION64>* enumerate_memory_wow64();
extern std::vector<wchar_t*>* enumerate_object_directory(const wchar_t* path);
extern VOID print_detected();
extern VOID print_not_detected();
extern VOID print_category(const TCHAR* text);
extern VOID print_last_error(LPCTSTR lpszFunction);
extern VOID print_os();
extern WCHAR* ascii_to_wide_str(CHAR* lpMultiByteStr);
extern CHAR* wide_str_to_multibyte(TCHAR* lpWideStr);
extern BOOL IsHexString(WCHAR* szStr);
extern VOID resize_console_window();
extern VOID print_results(int result, TCHAR* szMsg);
extern VOID _print_check_text(const TCHAR* szMsg);
extern VOID _print_check_result(int result, const TCHAR* szMsg);
extern VOID exec_check(int(*callback)(), const TCHAR* szMsg);

// this must be defined in this header file
// see: https://stackoverflow.com/questions/495021/why-can-templates-only-be-implemented-in-the-header-file
template <typename T>
extern VOID exec_check(int(*callback)(T param), T param, const TCHAR* szMsg)
{
	/* Print the text to screen so we can see what's currently running */
	_print_check_text(szMsg);

	/* Call our check */
	int result = callback(param);

	/* Print / Log the result */
	if (szMsg)
		_print_check_result(result, szMsg);
}







#define	MALLOC(x)	HeapAlloc(GetProcessHeap(), 0, x)
#define FREE(x)		HeapFree(GetProcessHeap(), 0, x)


#if _WIN32 || _WIN64
#if _WIN64
#define ENV64BIT
#else
#define ENV32BIT
#endif
#endif

