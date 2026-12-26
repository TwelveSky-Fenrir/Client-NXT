#include "H01_Platform.h"

#pragma region BADWORD
BOOL BADWORD::Init( void )
{
#if defined(_USRDLL) || defined(_USREXE)
    return TRUE;
#else
    BOOL result;
    DWORD tBytesRead;
    HANDLE hFile;
    DWORD tCompressSize;
    DWORD tOriginalSize;
    DWORD index01;
    DWORD index02;
    BYTE *tOriginal;
    BYTE *tCompress;

    hFile = CreateFileA( "G01_GFONT\\001.DAT", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile == INVALID_HANDLE_VALUE )
        return 0;
    if ( ReadFile(hFile, &tOriginalSize, 4u, &tBytesRead, 0) && tBytesRead == 4 && 
        (tOriginal = (BYTE*)GlobalAlloc(0, tOriginalSize)) != 0 && 
        ReadFile(hFile, &tCompressSize, 4u, &tBytesRead, 0) && tBytesRead == 4 && 
        (tCompress = (BYTE*)GlobalAlloc(0, tCompressSize)) != 0 && 
        ReadFile(hFile, tCompress, tCompressSize, &tBytesRead, 0) && tBytesRead == tCompressSize )
    {
        if ( CloseHandle(hFile) )
        {
            if ( mUTIL->Decompress(tCompressSize, tCompress, tOriginalSize, tOriginal) )
            {
                if ( tOriginalSize == 1456 )
                {
                    mIndex = 0;
                    index02 = 0;
                    for ( index01 = 0; index01 < tOriginalSize; ++index01 )
                    {
                        if ( tOriginal[index01] == '\r' )
                        {
                            if ( !index02 )
                                return 0;
                            if ( mIndex == MAX_BAD_WORD_NUM )
                                return 0;
                            mString[mIndex++][index02] = 0;
                            index02 = 0;
                            ++index01;
                        }
                        else
                        {
                            if ( index02 == MAX_BAD_WORD_LENGTH )
                                return 0;
                            mString[mIndex][index02++] = tOriginal[index01];
                        }
                    }
                    if ( mIndex == 291 )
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

void BADWORD::Free( void )
{
}

BOOL BADWORD::Compare( char *a2 )
{
#if defined(_USRDLL) || defined(_USREXE)
    return FALSE;
#else
    int v2;
    size_t v3;
    size_t v4;
    size_t v6;
    char tString[1000];
    int i;
    int v10;

    v10 = 0;
    i = 0;
    while ( 1 )
    {
        v2 = strlen(a2);
        if ( i >= v2 )
            break;
        if ( a2[i] >= 0x80u )
        {
            tString[v10++] = a2[i];
            tString[v10++] = a2[++i];
            ++i;
        }
        else
        {
            if ( a2[i] != ' ' )
                tString[v10++] = a2[i];
            ++i;
        }
    }
    tString[v10] = 0;
    for ( i = 0; ; ++i )
    {
        if ( i >= mIndex )
            return 0;
        v3 = strlen(tString);
        if ( v3 >= strlen(mString[i]) )
            break;
LABEL_17:
        ;
    }
    v10 = 0;
    while ( 1 )
    {
        v4 = strlen(mString[i]);
        if ( !_strnicmp(&tString[v10], mString[i], v4) )
            return 1;
        if ( tString[v10] >= 0x80u )
            ++v10;
        v6 = strlen(&tString[++v10]);
        if ( v6 < strlen(mString[i]) )
            goto LABEL_17;
    }
#endif
}

#pragma endregion BADWORD
