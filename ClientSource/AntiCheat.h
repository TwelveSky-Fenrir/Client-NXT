#pragma once

#define CHEAT( func ) \
if ( func() ) \
{ \
	cheat_name = &std::string(#func)[14]; \
    LeaveCriticalSection( &mLock );\
	break; \
}

#include <tlhelp32.h>
#include <tchar.h>
#include <wincrypt.h>

static int cheatTick = 0;
static BOOL isCheatBox = FALSE;
static std::string cheat_name = "";
DWORD CheatThreadProc(LPVOID)
{
	//MessageBoxA( 0, std::string( "Detected :: " ).append( cheat_name ).c_str(), "Anti Cheat", (MB_OK | MB_ICONERROR));
	while ( cheatTick < 5 )
	{
		mApp->hActiveProgram = FALSE;
		cheatTick++;
		Sleep(1000);
	}
	DllExit();
	return 0;
}
inline static VOID CALLBACK CheatCallBack(HWND, UINT, UINT_PTR, DWORD)
{
	while ( cheatTick < 5 )
	{
		mApp->hActiveProgram = FALSE;
		cheatTick++;
		Sleep(1000);
	}
	DllExit();
}

static DWORD WINAPI AntiCheatThread( void* arg );
static BOOL mAntiChectRunning;
static BOOL mCosmos = FALSE;
static HWND cMainHWND = 0;

class CAntiCheat
{
public:

	inline static BOOL Init()
	{
		HANDLE h = CreateThread( NULL, 0, (LPTHREAD_START_ROUTINE)AntiCheatThread, NULL, CREATE_ALWAYS, NULL );
		mAntiChectRunning = h != INVALID_HANDLE_VALUE;
		return mAntiChectRunning;
	}

	inline static BOOL IsSpeedHack()
	{
		//if ( GetModuleHandleA( "speedhack-i386.dll" ) || GetModuleHandleA( "speedhack-x86_64.dll" ) )
		//{
		//	return TRUE;
		//}

		BYTE* gGetTickCount = (BYTE*)(DWORD*)&GetTickCount;
		BYTE* gGetTickCount64 = (BYTE*)(DWORD*)&GetTickCount64;
		//BYTE* gFindWindowA = (BYTE*)(DWORD*)&FindWindowA;
		//BYTE* gFindWindowExA = (BYTE*)(DWORD*)&FindWindowExA;
		//BYTE* gGetWindowTextA = (BYTE*)(DWORD*)&GetWindowTextA;

		//win10 gGetTickCount[0] = 0x51, gGetTickCount[1] = 0xFF
		//win10 gGetTickCount64[0] = 0x8B, gGetTickCount[1] = 0xFF
		// 
		//win8.1 gGetTickCount[0] = 0x51, gGetTickCount[1] = 0xFF
		//win8.1 gGetTickCount64[0] = 0xFF, gGetTickCount[1] = 0x25

		//wine gGetTickCount[0] = 0x8B, gGetTickCount[1] = 0xFF
		//wine gGetTickCount64[0] = 0x8B, gGetTickCount[1] = 0xFF

		if (gGetTickCount[0] != 0x8B && gGetTickCount[1] != 0xFF) {
			//win7
			if (gGetTickCount[0] != 0x51)
			{
				if (gGetTickCount[0] != 0xEB && gGetTickCount[1] != 0x05) {

					return TRUE;
				}
			}
		}
		if (gGetTickCount64[0] != 0x8B && gGetTickCount64[0] != 0xFF) {
			if (gGetTickCount64[0] != 0xEB && gGetTickCount64[1] != 0x05) {
				return TRUE;
			}
		}

		return FALSE;
	}
		
	static BOOL CALLBACK myWNDENUMPROC(HWND hwCurHwnd, LPARAM lpMylp)
	{
		DWORD dwCurPid = 0;
		char lpWndText[2048];
		char lpWndClass[2048];

		::GetWindowText(hwCurHwnd, lpWndText, sizeof(lpWndText));
		::GetClassName(hwCurHwnd, lpWndClass, sizeof(lpWndClass));

		STR_ENCRYPT_START
		const char cls[20] = "HwndWrapper";
		const char wnd[20] = "Cosmos";
		STR_ENCRYPT_END

		GetWindowThreadProcessId(hwCurHwnd, &dwCurPid);

		if ( strstr(lpWndClass, cls) && strstr(lpWndText, wnd) )
		{
			//printf("pid:%d\n", dwCurPid);
			//printf("text:%s\n", lpWndText);
			//printf("cls:%s\n", lpWndClass);
			mCosmos = TRUE;
			return FALSE;
		}

		return TRUE;
	}

	inline static BOOL IsCosmos()
	{
		EnumWindows(myWNDENUMPROC, NULL);
		return mCosmos;
	}

	inline static BOOL IsCheatEngine()
	{
		STR_ENCRYPT_START
		HWND hWnd = FindWindowA( "Window", NULL );
		STR_ENCRYPT_END
		if ( hWnd != NULL )
		{
			//DWORD lpdwProcessId;
			//char text[1024];
			//GetWindowTextA( hWnd, text, 1024 );
			//GetWindowThreadProcessId( hWnd, &lpdwProcessId );
			STR_ENCRYPT_START
			hWnd = FindWindowExA( hWnd, NULL, "Window", NULL );
			STR_ENCRYPT_END
			if ( hWnd != NULL )
			{
				return TRUE;
			}
		}
		return FALSE;
	}

	inline static BOOL IsProcessHacker()
	{
		STR_ENCRYPT_START
		HWND hWnd = FindWindowA( "ProcessHacker", NULL );
		STR_ENCRYPT_END
		if ( hWnd != NULL )
		{
			return TRUE;
		}
		return FALSE;
	}

	inline static BOOL GetFileHash(const char* filePath, BYTE* hash, DWORD hashSize)
	{
		BOOL result = FALSE;
		HANDLE hFile =
			CreateFileA(filePath, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
		if (hFile != INVALID_HANDLE_VALUE)
		{
			HCRYPTPROV hProv = 0;
			HCRYPTHASH hHash = 0;
			BYTE buffer[4096];
			DWORD bytesRead;

			if (CryptAcquireContext(&hProv, NULL, NULL, PROV_RSA_AES, CRYPT_VERIFYCONTEXT)
				&& CryptCreateHash(hProv, CALG_SHA_256, 0, 0, &hHash))
			{
				while (ReadFile(hFile, buffer, sizeof(buffer), &bytesRead, NULL) && bytesRead != 0)
				{
					CryptHashData(hHash, buffer, bytesRead, 0);
				}

				if (CryptGetHashParam(hHash, HP_HASHVAL, hash, &hashSize, 0))
				{
					result = TRUE;
				}

				CryptDestroyHash(hHash);
			}

			CryptReleaseContext(hProv, 0);
			CloseHandle(hFile);
		}
		return result;
	}
	//ปรับจอ
	//inline static BOOL Multi()
	//{
	//	const char* processName = "TwelveSky2.exe";
	//	BYTE currentHash[32] = { 0 };
	//	char currentFilePath[MAX_PATH];

	//	GetModuleFileNameA(NULL, currentFilePath, MAX_PATH);

	//	if (!GetFileHash(currentFilePath, currentHash, sizeof(currentHash)))
	//	{
	//		return FALSE;
	//	}
	//    int processCount = 0;
	//    const int maxAllowedProcesses = 2;
	//	HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	//	if (hSnapshot == INVALID_HANDLE_VALUE)
	//		return FALSE;

	//	DWORD currentPID = GetCurrentProcessId();
	//	PROCESSENTRY32 pe;
	//	pe.dwSize = sizeof(PROCESSENTRY32);

	//	if (Process32First(hSnapshot, &pe))
	//	{
	//		do
	//		{
	//			if (_stricmp(pe.szExeFile, processName) == 0 && pe.th32ProcessID != currentPID)
	//			{
	//				HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pe.th32ProcessID);
	//				if (hProcess)
	//				{
	//					char processFilePath[MAX_PATH];
	//					if (GetModuleFileNameExA(hProcess, NULL, processFilePath, MAX_PATH))
	//					{
	//						BYTE otherHash[32] = { 0 };
	//						if (GetFileHash(processFilePath, otherHash, sizeof(otherHash)))
	//						{
	//							if (memcmp(currentHash, otherHash, sizeof(currentHash)) == 0)
	//							{
	//								if (processCount >= maxAllowedProcesses)
	//								{
	//									HANDLE hProcessToTerminate = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
	//									if (hProcessToTerminate)
	//									{
	//										TerminateProcess(hProcessToTerminate, 1);
	//										CloseHandle(hProcessToTerminate);
	//									}
	//									CloseHandle(hProcess);
	//									CloseHandle(hSnapshot);
	//									return TRUE;
	//								}
	//							}
	//						}
	//					}
	//					CloseHandle(hProcess);
	//				}
	//			}
	//		} while (Process32Next(hSnapshot, &pe));
	//	}
	//}

	//Multiclient nullimite
	inline static BOOL Multi()
	{

		const char* processName = "TwelveSky2.exe";
		BYTE currentHash[32] = { 0 };
		char currentFilePath[MAX_PATH];

		GetModuleFileNameA(NULL, currentFilePath, MAX_PATH);

		if (!GetFileHash(currentFilePath, currentHash, sizeof(currentHash)))
		{
			return FALSE;
		}

		HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
		if (hSnapshot == INVALID_HANDLE_VALUE)
			return FALSE;

		DWORD currentPID = GetCurrentProcessId();
		PROCESSENTRY32 pe;
		pe.dwSize = sizeof(PROCESSENTRY32);

		int processCount = 0;
		const int maxAllowedProcesses = 2;//ปรับจอ

		if (Process32First(hSnapshot, &pe))
		{
			do
			{
				if (_stricmp(pe.szExeFile, processName) == 0 && pe.th32ProcessID != currentPID)
				{
					processCount++;

					HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pe.th32ProcessID);
					if (hProcess)
					{
						char processFilePath[MAX_PATH];
						if (GetModuleFileNameExA(hProcess, NULL, processFilePath, MAX_PATH))
						{
							BYTE otherHash[32] = { 0 };
							if (GetFileHash(processFilePath, otherHash, sizeof(otherHash)))
							{
								if (memcmp(currentHash, otherHash, sizeof(currentHash)) == 0)
								{
									if (processCount >= maxAllowedProcesses)
									{
										HANDLE hProcessToTerminate = OpenProcess(PROCESS_TERMINATE, FALSE, pe.th32ProcessID);
										if (hProcessToTerminate)
										{
											TerminateProcess(hProcessToTerminate, 1);
											CloseHandle(hProcessToTerminate);
										}
									}
								}
							}
						}
						CloseHandle(hProcess);
					}
				}
			} while (Process32Next(hSnapshot, &pe));
		}

		CloseHandle(hSnapshot);
		return (processCount >= maxAllowedProcesses);
	}

	inline static BOOL IsSqualr()
	{
		STR_ENCRYPT_START
		HWND hWnd = FindWindowA( "Squalr", NULL );
		STR_ENCRYPT_END
		if ( hWnd != NULL )
		{
			return TRUE;
		}
		return FALSE;
	}

	inline static BOOL IsArtMoney()
	{
		STR_ENCRYPT_START
		HWND hWnd = FindWindowA( "TForm1", NULL );
		STR_ENCRYPT_END
		if ( hWnd != NULL )
		{
			char text[1024];
			GetWindowTextA( hWnd, text, 1024 );
			STR_ENCRYPT_START
			hWnd = FindWindowExA( hWnd, NULL, "TPanel", NULL );
			STR_ENCRYPT_END
			if ( hWnd != NULL )
			{
				if ( strstr( text, "Art" ) )
				{
					return TRUE;
				}
			}
		}
		return FALSE;
	}

	inline static BOOL IsTSearch()
	{
		STR_ENCRYPT_START
		HWND hWnd = FindWindowA("TSearch", NULL );
		STR_ENCRYPT_END
		if ( hWnd != NULL )
		{
			return TRUE;
		}
		return FALSE;
	}

	inline static BOOL IsProcExplore()
	{
		STR_ENCRYPT_START
		HWND hWnd = FindWindowA("PROCEXPLORER", NULL );
		STR_ENCRYPT_END
		if ( hWnd != NULL )
		{
			return TRUE;
		}
		return FALSE;
	}

	inline static BOOL IsCheating()
	{
		if ( IsCheatEngine() )
		{
			STR_ENCRYPT_START
			MessageBox( "Detected :: Cheat Engine" );
			STR_ENCRYPT_END
			return TRUE;
		}
		if ( IsProcessHacker() )
		{
			STR_ENCRYPT_START
			MessageBox( "Detected :: Process Hacker" );
			STR_ENCRYPT_END
			return TRUE;
		}
		return FALSE;
	}
};

typedef DWORD(WINAPI* PFZWQUERYINFORMATIONPROCESS) (
	HANDLE		ProcessHandle,
	DWORD		ProcessInformationClass,	// Origianl : _PROCESS_INFORMATION_CLASS
	PVOID		ProcessInformation,
	ULONG		ProcessInformationLength,
	PULONG		ReturnLength
	);

BOOL anti_debug01()
{
	BOOL result = FALSE;
	DWORD fRet;
	DWORD ProcessDebugFlags;

	PFZWQUERYINFORMATIONPROCESS pfZwQueryInformationProcess;
	STR_ENCRYPT_START
	HMODULE h_ntdll = GetModuleHandle("ntdll.dll");
	pfZwQueryInformationProcess = (PFZWQUERYINFORMATIONPROCESS)GetProcAddress(h_ntdll, "ZwQueryInformationProcess");
	STR_ENCRYPT_END
	fRet = pfZwQueryInformationProcess(GetCurrentProcess(), 0x1f, &ProcessDebugFlags, 4, 0);	// 0x1f : ProcessDebugFlags
	if (!ProcessDebugFlags) result = TRUE;	// 3��° ���� ���� �� Ȯ��
	return result;
}

BOOL anti_debug02()
{
	BOOL result;
	CheckRemoteDebuggerPresent(GetCurrentProcess(), &result);
	return result;
}

#include "KAntiCheat.h"
#pragma comment(lib, "Psapi.lib")
DWORD WINAPI AntiCheatThread( void* arg )
{
	HMODULE h;
	FARPROC f;
		
	//h = LoadLibraryA( "AntiCheat.dll" );
	//if ( !h )
	//{
	//	MessageBox( "Can not find AntiCheat.dll" );
	//	goto END;
	//}
	//f = GetProcAddress( h, "InitializeSpeedhack" );
	//if ( !f )
	//{
	//	MessageBox( "Can not InitializeAntiSpeedhack" );
	//	goto END;
	//}
	
	CRITICAL_SECTION mLock;
	InitializeCriticalSection( &mLock );

	while ( mAntiChectRunning )
	{
		EnterCriticalSection( &mLock );
		KAntiCheat::GetInstance()->Run();
		//if (anti_debug02)
		//{
		//	exit(0);
		//}
//#ifndef DEV_SERVER
		STR_ENCRYPT_START
		CHEAT(CAntiCheat::IsSpeedHack);
		CHEAT(CAntiCheat::IsCheatEngine);
		CHEAT(CAntiCheat::IsProcExplore);
		CHEAT(CAntiCheat::IsProcessHacker);
		CHEAT(CAntiCheat::IsSqualr);
		CHEAT(CAntiCheat::IsArtMoney);
		CHEAT(CAntiCheat::IsTSearch);
		CHEAT(CAntiCheat::IsCosmos);
		STR_ENCRYPT_END
//#endif // !DEV_SERVER
		CHEAT(CAntiCheat::Multi);
		LeaveCriticalSection( &mLock );

		Sleep( 500 );
	}
	if ( cheat_name.length() > 0 )
	{
		//SetTimer( 0, 1, 1, (TIMERPROC)CheatCallBack );
		CreateThread( 0, 0, (LPTHREAD_START_ROUTINE)CheatThreadProc, 0, 0, 0 );
		STR_ENCRYPT_START
		MessageBoxA( 0, std::string("Detected :: ").append(cheat_name).c_str(), "Anti Cheat", (MB_OK | MB_ICONERROR) );
		STR_ENCRYPT_END
	}

	END:
	DeleteCriticalSection( &mLock );
	ExitProcess( 0 );
	return 1;
}