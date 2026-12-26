#include "H01_Platform.h"

#pragma region BADCHAT

BOOL BADCHAT::Init( void )
{
#if defined(_USRDLL) || defined(_USREXE)
    return TRUE;
#else
    BOOL result;
    DWORD nReadBytes;
    HANDLE hFile;
    DWORD tCompressSize;
    DWORD tOriginalSize;
    DWORD index01;
    DWORD index02;
    BYTE *tOriginal;
    BYTE *tCompress;

    hFile = CreateFileA( "G01_GFONT\\011.DAT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile == INVALID_HANDLE_VALUE )
        return 0;
    if ( ReadFile(hFile, &tOriginalSize, 4u, &nReadBytes, 0) && nReadBytes == 4 && 
        (tOriginal = (BYTE*)GlobalAlloc(0, tOriginalSize)) != 0 && 
        ReadFile(hFile, &tCompressSize, 4u, &nReadBytes, 0) && nReadBytes == 4 && 
        (tCompress = (BYTE*)GlobalAlloc(0, tCompressSize)) != 0 &&
        ReadFile(hFile, tCompress, tCompressSize, &nReadBytes, 0) && nReadBytes == tCompressSize )
    {
        if ( CloseHandle(hFile) )
        {
            if ( mUTIL->Decompress(tCompressSize, tCompress, tOriginalSize, tOriginal) )
            {
                if ( tOriginalSize == 140 )
                {
                    mIndex = 0;
                    index02 = 0;
                    for ( index01 = 0; index01 < tOriginalSize; ++index01 )
                    {
                        if ( tOriginal[index01] == '\r' )
                        {
                            if ( !index02 )
                                return 0;
                            if ( mIndex == MAX_BAD_CHAT_NUM )
                                return 0;
                            mString[mIndex++][index02] = 0;
                            index02 = 0;
                            ++index01;
                        }
                        else
                        {
                            if ( index02 == MAX_BAD_CHAT_LENGTH )
                                return 0;
                            mString[mIndex][index02++] = tOriginal[index01];
                        }
                    }
                    if ( mIndex == 18 )
                    {
                        GlobalFree(tCompress);
                        GlobalFree(tOriginal);
                        result = 1;
                    }
                    else
                    {
                        result = 0;
                    }
                }
                else
                {
                    result = 0;
                }
            }
            else
            {
                result = 0;
            }
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        CloseHandle(hFile);
        result = 0;
    }
    return result;
#endif
}

void BADCHAT::Free()
{
}

BOOL BADCHAT::Compare( char *a2 )
{
#if defined(_USRDLL) || defined(_USREXE)
    return FALSE;
#else
    int v2;
    size_t v3;
    size_t v4;
    size_t v6;
    char tString[1000];
    int index01;
    int index02;

    index02 = 0;
    index01 = 0;
    while ( 1 )
    {
        v2 = strlen(a2);
        if ( index01 >= v2 )
            break;
        if ( a2[index01] >= 128u )
        {
            tString[index02++] = a2[index01];
            tString[index02++] = a2[++index01];
            ++index01;
        }
        else
        {
            if ( a2[index01] != 32 )
                tString[index02++] = a2[index01];
            ++index01;
        }
    }
    tString[index02] = 0;
    for ( index01 = 0; ; ++index01 )
    {
        if ( index01 >= mIndex )
            return 0;
        v3 = strlen(tString);
        if ( v3 >= strlen(mString[index01]) )
            break;
LABEL_17:
        ;
    }
    index02 = 0;
    while ( 1 )
    {
        v4 = strlen(mString[index01]);
        if ( !_strnicmp(&tString[index02], mString[index01], v4) )
            return 1;
        if ( tString[index02] >= 128u )
            ++index02;
        v6 = strlen(&tString[++index02]);
        if ( v6 < strlen(mString[index01]) )
            goto LABEL_17;
    }
#endif
}

#pragma endregion BADCHAT

