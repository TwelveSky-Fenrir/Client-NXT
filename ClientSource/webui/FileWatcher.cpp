
#include "FileWatcher.h"

#include <stdio.h>

//Method to start watching a directory. Call it on a separate thread so it wont block the main thread.  
DWORD WatchDirectoryThread( void* arg )
{
    WATCHER_PARAM_INFO* prm = (WATCHER_PARAM_INFO*)arg;

    BOOL modified_file = FALSE;
    BOOL result = TRUE;
    FILE_NOTIFY_INFORMATION* pNotify;
    int offset;
    char buf[2048];
    DWORD nRet;
    char filename[MAX_PATH];
    prm->PollingOverlap.OffsetHigh = 0;
    prm->PollingOverlap.hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
    while ( result )
    {
        result = ReadDirectoryChangesW(
            prm->DirInfo[0].hDir,// handle to the directory to be watched
            &buf,// pointer to the buffer to receive the read results
            sizeof(buf),// length of lpBuffer
            TRUE,// flag for monitoring directory or directory tree
            FILE_NOTIFY_CHANGE_FILE_NAME |
            FILE_NOTIFY_CHANGE_DIR_NAME |
            FILE_NOTIFY_CHANGE_SIZE,
            //FILE_NOTIFY_CHANGE_LAST_WRITE |
            //FILE_NOTIFY_CHANGE_LAST_ACCESS |
            //FILE_NOTIFY_CHANGE_CREATION,
            &nRet,// number of bytes returned
            &prm->PollingOverlap,// pointer to structure needed for overlapped I/O
            NULL);

        WaitForSingleObject( prm->PollingOverlap.hEvent, INFINITE );
        offset = 0;
        //int rename = 0;
        //char oldName[260];
        //char newName[260];
        modified_file = 0;
        do
        {
            pNotify = (FILE_NOTIFY_INFORMATION*)((char*)buf + offset);
            strcpy(filename, "");
            int filenamelen = WideCharToMultiByte(CP_ACP, 0, pNotify->FileName, pNotify->FileNameLength / 2, filename, sizeof(filename), NULL, NULL);
            filename[filenamelen] = '\0';

            if (filenamelen >= 4 && strncmp(".git", filename, 4) == 0)
            {
                continue;
            }
            switch (pNotify->Action)
            {
            case FILE_ACTION_ADDED:
                printf( "The file is added to the directory: %s", filename );
                break;
            case FILE_ACTION_REMOVED:
                printf( "The file is removed from the directory: %s", filename );
                break;
            case FILE_ACTION_MODIFIED:
                printf( "The file is modified. This can be a change in the time stamp or attributes: %s", filename );
                modified_file = TRUE;
                break;
            case FILE_ACTION_RENAMED_OLD_NAME:
                printf( "The file was renamed and this is the old name: %s", filename );
                break;
            case FILE_ACTION_RENAMED_NEW_NAME:
                printf( "The file was renamed and this is the new name: %s", filename );
                break;
            default:
                printf( "FileWatcher :: Default error" );
                break;
            }
            printf( "\n" );

            offset += pNotify->NextEntryOffset;

            if( modified_file )
                goto stop_th;
        } while (pNotify->NextEntryOffset); //(offset != 0);

        if ( modified_file )
            break;
        Sleep( 200 );
        if (modified_file)
        {
            //Awesomium::webui::reload();
            //SendMessageA(0, WM_USER + 99999, 0, 0);
            //PostMessageA(0, WM_USER + 5, 0, 0);
        }
    }

    stop_th:
    CloseHandle( prm->DirInfo[0].hDir );
    printf( "FileWatcher :: stoped thread...\n" );

    if (modified_file)
    {
        //Awesomium::webui::reload();
        //SendMessageA(0, WM_USER + 99999, 0, 0);
        //PostMessageA(0, WM_USER + 5, 0, 0);
        extern BOOL creload;
        creload = TRUE;
    }

    return 0;
}

    void FileWatcher::WatchDirectory(const wchar_t* path)
    {
        prm.DirInfo[0].hDir = CreateFileW(path, GENERIC_READ | FILE_LIST_DIRECTORY,
            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
            NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED,
            NULL);

        if (prm.DirInfo[0].hDir == INVALID_HANDLE_VALUE)
        {
            printf("FileWatcher :: cannot open folder\n");
            return;
        }

        lstrcpyW(prm.DirInfo[0].lpszDirName, path);

        printf("FileWatcher :: creating thread...\n");
        prm.thHandle = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)WatchDirectoryThread, &prm, 0, &prm.thID);
        if (!prm.thHandle)
        {
            printf("FileWatcher :: create thread error...\n");
        }
    }

    void FileWatcher::UnWatchDirectory()
    {
        if (prm.thHandle)
        {
            CloseHandle(prm.thHandle);
        }
    }
