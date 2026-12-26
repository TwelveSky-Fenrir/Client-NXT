#pragma once

class FileScope
{
public:
    HANDLE hfile;
    BOOL opened;
    BOOL owner;
    DWORD fileSize;
    FileScope(char* tFileName)
    {
        hfile = CreateFileA(tFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
        opened = hfile != INVALID_HANDLE_VALUE;
        owner = TRUE;
        fileSize = GetFileSize(hfile, 0);

        bEncrypted = FALSE;
        byKeyIdx = -1;
        pbySecondKey = NULL;
        dwSecondKeySize = -1;

        if (opened)
            checkFile();
    }
    FileScope(HANDLE hHandle) {
        hfile = hHandle;
        opened = hfile != INVALID_HANDLE_VALUE;
        owner = FALSE;
        fileSize = INVALID_FILE_SIZE;

        bEncrypted = FALSE;
        byKeyIdx = -1;
        pbySecondKey = NULL;
        dwSecondKeySize = -1;

        if (opened)
            checkFile();
    }
    ~FileScope()
    {
        if (owner && opened)
            CloseHandle(hfile);

        if (pbySecondKey != NULL)
            delete []pbySecondKey;
    }
    BOOL Read(void* ptr, int size)
    {
        if (!opened || !ptr || !size) return 0;

        DWORD dwReadBytes;

        if (ReadFile(hfile, ptr, size, &dwReadBytes, 0) && dwReadBytes == size) 
        {
            if (bEncrypted) 
            {
                enum { MAX_KEY = 30, MAX_ARRAY = 4, };
                static BYTE byMainKey[MAX_ARRAY][MAX_KEY] = { 1,56,211,49,67,190,123,231,34,6,8,9,56,23,90,8,124,126,137,59,34,23,90,200,201,202,39,98,96,21,
                                     3,56,211,79,67,191,123,232,34,6,1,9,56,23,91,18,129,126,137,200,34,23,90,202,201,202,39,99,96,22,
                                     99,36,111,179,167,91,113,132,39,16,11,19,156,123,191,218,29,26,37,201,32,13,91,222,101,201,139,199,6,21,
                                     100,36,11,19,16,9,113,132,39,16,111,19,156,123,191,218,29,26,137,201,32,13,91,222,101,21,13,19,61,21, };

                DWORD dwPos = SetFilePointer(hfile, 0, NULL, FILE_CURRENT) - 4 - 1 - 4 - dwSecondKeySize - dwReadBytes;
                BYTE* pbyResult = (BYTE*)ptr;
                for (int i = 0; i < dwReadBytes; i++) {
                    pbyResult[i] = pbyResult[i] ^ byMainKey[byKeyIdx][(dwPos + i) % MAX_KEY];
                    pbyResult[i] = pbyResult[i] ^ pbySecondKey[(dwPos + i) % dwSecondKeySize];
                    pbyResult[i] = pbyResult[i] ^ byMainKey[byKeyIdx][((MAX_KEY - 1) - ((dwPos + i) % MAX_KEY))];
                    pbyResult[i] = pbyResult[i] ^ pbySecondKey[((dwSecondKeySize - 1) - ((dwPos + i) % dwSecondKeySize))];
                }
            }
            return 1;
        }


        return 0;
    }
    BOOL Close()
    {
        if (!opened || !owner) return 0;

        opened = FALSE;

        return CloseHandle(hfile);
    }
private:
    BOOL bEncrypted;
    BYTE byKeyIdx;
    BYTE* pbySecondKey;
    DWORD dwSecondKeySize;
    DWORD dwPos;
private:
    void checkFile() 
    {
        DWORD dwCur = SetFilePointer(hfile, 0, NULL, FILE_CURRENT);
        SetFilePointer(hfile, 0, NULL, FILE_BEGIN);

        DWORD dwHeader;
        DWORD dwBytesRead;

        if (ReadFile(hfile, (LPVOID)&dwHeader, 4, &dwBytesRead, 0))
        {
            if (dwHeader == 0x13371337) {
                if (ReadFile(hfile, (LPVOID)&byKeyIdx, 1, &dwBytesRead, 0)) {
                    byKeyIdx ^= 0xA0;
                    if (byKeyIdx >= 0 && byKeyIdx <= 3) {
                        if (ReadFile(hfile, (LPVOID)&dwSecondKeySize, 4, &dwBytesRead, 0))
                        {
                            pbySecondKey = new BYTE[dwSecondKeySize];
                            if (ReadFile(hfile, pbySecondKey, dwSecondKeySize, &dwBytesRead, 0)) {
                                bEncrypted = TRUE;
                            }
                        }
                    }
                }
            }
        }

        if (dwCur != 0 || !bEncrypted) {
            SetFilePointer(hfile, dwCur, NULL, FILE_BEGIN);
        }
    }
};