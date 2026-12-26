#pragma once

#include <Windows.h>

#define MAX_FW_DIRS 25
#define MAX_FW_FILES 255
#define MAX_FW_BUFFER 4096

// all purpose structure to contain directory information and provide
// the input buffer that is filled with file change data
typedef struct _DIRECTORY_INFO {
	HANDLE hDir;
	WCHAR lpszDirName[MAX_PATH];
	CHAR lpBuffer[MAX_FW_BUFFER];
	DWORD dwBufLength;
	OVERLAPPED Overlapped;
} DIRECTORY_INFO, * PDIRECTORY_INFO, * LPDIRECTORY_INFO;
typedef struct _WATCHER_PARAM_INFO {
	OVERLAPPED PollingOverlap;
	DIRECTORY_INFO DirInfo[MAX_FW_DIRS];   // Buffer for all of the directories
	WCHAR FileList[MAX_FW_FILES * MAX_PATH]; // Buffer for all of the files
	DWORD numDirs;
	HANDLE thHandle;
	DWORD thID;
} WATCHER_PARAM_INFO;


class FileWatcher
{
public:
	_WATCHER_PARAM_INFO prm;

	void WatchDirectory(const wchar_t* path);
	void UnWatchDirectory();
};
