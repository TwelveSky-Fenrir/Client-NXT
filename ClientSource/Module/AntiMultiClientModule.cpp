#include "TwelveSky2Module.h"

#include <Windows.h>
#include <stdio.h>

class MyShm
{
private:
	HANDLE mSharedMemMap;
	BYTE* mSharedPostMem;
	DWORD mSharedMemSize;
public:
	BOOL mCheckFirstCreate;
	BOOL Init( int tDataSize, LPCSTR tSharedMemName );
	BYTE* Get();
	void Free();
	BOOL CreateGuard();
	BOOL UnHookModule();
};

BYTE* MyShm::Get()
{
	return mSharedPostMem;
}

#define TS2DGuard "TS2DGuard"

BOOL MyShm::Init( int tDataSize, LPCSTR tSharedMemName )
{
	if ( mSharedMemMap && mSharedPostMem )
		return TRUE;
	char shareName[100];
	sprintf(shareName , "Global\\%s", tSharedMemName);
	mSharedMemSize = tDataSize;
	mSharedMemMap = CreateFileMappingA( INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, mSharedMemSize, shareName);
	if ( mSharedMemMap == NULL )
	{
		printf("!CreateFileMapping(%s) --> Code(%d)\n\n", tSharedMemName, GetLastError());
		return FALSE;
	}
	mCheckFirstCreate = GetLastError() != ERROR_ALREADY_EXISTS;
	mSharedPostMem = (BYTE*)MapViewOfFile( mSharedMemMap, FILE_MAP_ALL_ACCESS, 0, 0, mSharedMemSize );
	if ( mSharedPostMem == NULL )
	{
		printf("!MapViewOfFile(%s) --> Code(%d)\n\n", tSharedMemName, GetLastError());
		return FALSE;
	}
	return TRUE;
}
void MyShm::Free()
{
	if (mSharedPostMem != NULL)
	{
		UnmapViewOfFile(mSharedPostMem);
		mSharedPostMem = NULL;
	}
	if (mSharedMemMap != NULL)
	{
		CloseHandle(mSharedMemMap);
		mSharedMemMap = NULL;
	}
}

BOOL MyShm::CreateGuard()
{
	/*HWND hWnd = FindWindowByPrefix();
	if (hWnd != NULL) 
	{
		return TRUE;
	}*/

	HANDLE m_hFile;
	m_hFile = CreateFile("G02_GINFO\\006.BIN", GENERIC_READ, 0, NULL, OPEN_EXISTING, 0, NULL);
	DWORD dwLastError = GetLastError();
	if (m_hFile == NULL || m_hFile == INVALID_HANDLE_VALUE)
	{
		if (dwLastError == ERROR_FILE_NOT_FOUND)
		{
			m_hFile = CreateFile("G02_GINFO\\006.BIN", GENERIC_READ,
				0, NULL, CREATE_NEW, 0, NULL);
			dwLastError = GetLastError();
			if (m_hFile == NULL && m_hFile == INVALID_HANDLE_VALUE)
			{
				return TRUE;
			}
			else if (dwLastError == ERROR_SHARING_VIOLATION)
			{
				return TRUE;
			}
			else
			{
				return TRUE;
			}
		}

		return TRUE;
	}

	return FALSE;
}

#include <psapi.h>
BOOL MyShm::UnHookModule()
{
	HANDLE process = GetCurrentProcess();
	MODULEINFO mi = {};
	HMODULE ntdllModule = GetModuleHandleA("ntdll.dll");
	if (!ntdllModule) {
		//MessageBox(NULL, "Failed to get handle to ntdll.dll", "Error", MB_ICONERROR);
		return FALSE;
	}

	if (!GetModuleInformation(process, ntdllModule, &mi, sizeof(mi))) {
		//MessageBox(NULL, "Failed to get module information for ntdll.dll", "Error", MB_ICONERROR);
		return FALSE;
	}
	LPVOID ntdllBase = mi.lpBaseOfDll;
	HANDLE ntdllFile = CreateFileA("c:\\windows\\system32\\ntdll.dll", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
	if (ntdllFile == INVALID_HANDLE_VALUE) {
		//MessageBox(NULL, "Failed to open ntdll.dll file", "Error", MB_ICONERROR);
		return FALSE;
	}

	//HANDLE ntdllMapping = CreateFileMapping(ntdllFile, NULL, PAGE_READONLY | SEC_IMAGE, 0, 0, NULL);
	//if (!ntdllMapping) {
	//	//MessageBox(NULL, "Failed to create file mapping for ntdll.dll", "Error", MB_ICONERROR);
	//	CloseHandle(ntdllFile);
	//	return;
	//}

	//LPVOID ntdllMappingAddress = MapViewOfFile(ntdllMapping, FILE_MAP_READ, 0, 0, 0);
	//if (!ntdllMappingAddress) {
	//	//MessageBox(NULL, "Failed to map view of ntdll.dll", "Error", MB_ICONERROR);
	//	CloseHandle(ntdllMapping);
	//	CloseHandle(ntdllFile);
	//	return;
	//}

	//PIMAGE_DOS_HEADER hookedDosHeader = (PIMAGE_DOS_HEADER)ntdllBase;
	//PIMAGE_NT_HEADERS hookedNtHeader = (PIMAGE_NT_HEADERS)((DWORD_PTR)ntdllBase + hookedDosHeader->e_lfanew);

	//for (WORD i = 0; i < hookedNtHeader->FileHeader.NumberOfSections; i++) {
	//	PIMAGE_SECTION_HEADER hookedSectionHeader = (PIMAGE_SECTION_HEADER)((DWORD_PTR)IMAGE_FIRST_SECTION(hookedNtHeader) + (DWORD_PTR)(IMAGE_SIZEOF_SECTION_HEADER * i));

	//	if (!strcmp((char*)hookedSectionHeader->Name, ".text")) {
	//		DWORD oldProtection = 0;
	//		if (!VirtualProtect((LPVOID)((DWORD_PTR)ntdllBase + hookedSectionHeader->VirtualAddress), hookedSectionHeader->Misc.VirtualSize, PAGE_EXECUTE_READWRITE, &oldProtection)) {
	//			//MessageBox(NULL, "Failed to change memory protection", "Error", MB_ICONERROR);
	//			continue;
	//		}

	//		memcpy((LPVOID)((DWORD_PTR)ntdllBase + hookedSectionHeader->VirtualAddress), (LPVOID)((DWORD_PTR)ntdllMappingAddress + hookedSectionHeader->VirtualAddress), hookedSectionHeader->Misc.VirtualSize);

	//		if (!VirtualProtect((LPVOID)((DWORD_PTR)ntdllBase + hookedSectionHeader->VirtualAddress), hookedSectionHeader->Misc.VirtualSize, oldProtection, &oldProtection)) {
	//			//MessageBox(NULL, "Failed to restore memory protection", "Error", MB_ICONERROR);
	//		}
	//	}
	//}

	//UnmapViewOfFile(ntdllMappingAddress);
	//CloseHandle(ntdllMapping);
	CloseHandle(ntdllFile);
	FreeLibrary(ntdllModule);

	return TRUE;
}

#include <tlhelp32.h>
#include <tchar.h>
#include <set>
std::set<DWORD> mRunningProcess;
void printError(const TCHAR* msg)
{
	DWORD eNum;
	TCHAR sysMsg[256];
	TCHAR* p;

	eNum = GetLastError();
	FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
		NULL, eNum,
		MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), // Default language
		sysMsg, 256, NULL);

	// Trim the end of the line and terminate it with a null
	p = sysMsg;
	while ((*p > 31) || (*p == 9))
		++p;
	do { *p-- = 0; } while ((p >= sysMsg) &&
		((*p == '.') || (*p < 33)));

	// Display the message
	//_tprintf(TEXT("\n  WARNING: %s failed with error %d (%s)"), msg, eNum, sysMsg);
}
BOOL GetProcessList()
{
	HANDLE hProcessSnap;
	HANDLE hProcess;
	PROCESSENTRY32 pe32;
	DWORD dwPriorityClass;

	// Take a snapshot of all processes in the system.
	hProcessSnap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
	if (hProcessSnap == INVALID_HANDLE_VALUE)
	{
		printError(TEXT("CreateToolhelp32Snapshot (of processes)"));
		return(FALSE);
	}

	// Set the size of the structure before using it.
	pe32.dwSize = sizeof(PROCESSENTRY32);

	// Retrieve information about the first process,
	// and exit if unsuccessful
	if (!Process32First(hProcessSnap, &pe32))
	{
		printError(TEXT("Process32First")); // show cause of failure
		CloseHandle(hProcessSnap);          // clean the snapshot object
		return(FALSE);
	}

	// Now walk the snapshot of processes, and
	// display information about each process in turn
	do
	{
		//_tprintf(TEXT("\n\n====================================================="));
		//_tprintf(TEXT("\nPROCESS NAME:  %s"), pe32.szExeFile);
		//_tprintf(TEXT("\n-------------------------------------------------------"));

		// Retrieve the priority class.
		dwPriorityClass = 0;
		hProcess = OpenProcess(PROCESS_ALL_ACCESS, FALSE, pe32.th32ProcessID);
		if (hProcess == NULL)
			printError(TEXT("OpenProcess"));
		else
		{
			dwPriorityClass = GetPriorityClass(hProcess);
			if (!dwPriorityClass)
				printError(TEXT("GetPriorityClass"));
		}

		//_tprintf(TEXT("\n  Process ID        = 0x%08X"), pe32.th32ProcessID);
		//_tprintf(TEXT("\n  Thread count      = %d"), pe32.cntThreads);
		//_tprintf(TEXT("\n  Parent process ID = 0x%08X"), pe32.th32ParentProcessID);
		//_tprintf(TEXT("\n  Priority base     = %d"), pe32.pcPriClassBase);
		//if (dwPriorityClass)
		//	_tprintf(TEXT("\n  Priority class    = %d"), dwPriorityClass);

		// List the modules and threads associated with this process
		//ListProcessModules(pe32.th32ProcessID);
		//ListProcessThreads(pe32.th32ProcessID);

		if (hProcess) {

			mRunningProcess.insert(pe32.th32ProcessID);
			CloseHandle(hProcess);
		}

	} while (Process32Next(hProcessSnap, &pe32));

	CloseHandle(hProcessSnap);
	return(TRUE);
}

extern "C" {
	static int max_client = 2;
	static MyShm mShareMem;
	void md_close_client()
	{
		//if (!mShareMem.Init(sizeof(DWORD) * max_client, TS2DGuard))
		//	return;
		//DWORD* cc = (DWORD*)mShareMem.Get();
		//if( cc )
		//{
		//	DWORD pid = GetCurrentProcessId();
		//	for ( int i = 0; i < max_client; i++ )
		//	{
		//		if( cc[i] == pid )
		//		{
		//			cc[i] = 0;
		//			break;
		//		}
		//	}
		//	mShareMem.Free();
		//}
	}
	char* md_anti_multiclient(int num, int *empty)
	{
		static char res_mc[128] = {0};

		max_client = num;
		*empty = 5555;

        int i = 0;
//#define SEA_SERVER
#ifndef SEA_SERVER
		if (!mShareMem.Init(sizeof(DWORD) * max_client, "00lnw00000"))
		{
			sprintf(res_mc, "Could not create a client.");
		}
#else
		if (!mShareMem.Init(sizeof(DWORD) * max_client, "55lnw00000"))
		{
			sprintf(res_mc, "Could not create a client.");
		}
#endif // !SEA_SERVER
		else
		{
			DWORD* cc = (DWORD*)mShareMem.Get();
			printf("mCheckFirstCreate = %d\n", mShareMem.mCheckFirstCreate);
			if ( mShareMem.mCheckFirstCreate )
			{
				memset(cc, 0, 4 * num);
			}

			GetProcessList();
			for (i = 0; i < num; i++)
			{
				if( cc[i] == 0 ) continue;

				std::set<DWORD>::iterator it = mRunningProcess.find( cc[i] );
				if( it == mRunningProcess.end() ) {
					cc[i] = 0;
				}
			}

			for (i = 0; i < num; i++)
			{
				if ( cc[i] == 0 )
				{
					cc[i] = GetCurrentProcessId();
					break;
				}
			}
		}
		if( i == num )
		{
		    sprintf( res_mc, "The client limit has been exceeded." );
		}

		if (mShareMem.CreateGuard())
		{
			sprintf(res_mc, "Could not create a client.");
		}
		if (!mShareMem.UnHookModule())
		{
			sprintf(res_mc, "Could not create a client.");
		}

        return res_mc;
	}
}
