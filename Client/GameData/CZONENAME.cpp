#include "H01_Platform.h"

#pragma region ZONENAME

BOOL ZONENAME::Init( void )
{
    BOOL result;
    DWORD nReadBytes;
    HANDLE hFile;
    DWORD index01;
    BYTE *tOriginal;
    DWORD index02;
    DWORD index03;
    DWORD tOriginalSize;

    hFile = CreateFileA( DatHelper(3), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile == INVALID_HANDLE_VALUE )
        return 0;
    tOriginalSize = GetFileSize(hFile, 0);
    if ( tOriginalSize == -1 || (tOriginal = (BYTE*)GlobalAlloc(0, tOriginalSize)) == 0 )
    {
        CloseHandle(hFile);
        result = 0;
    }
    else if ( ReadFile(hFile, tOriginal, tOriginalSize, &nReadBytes, 0) && nReadBytes == tOriginalSize )
    {
        if ( CloseHandle(hFile) )
        {
            mDataNum = 0;
            index02 = 0;
            for ( index01 = 0; index01 < tOriginalSize; ++index01 )
            {
                if ( tOriginal[index01] == '"' )
                {
                    if ( index02 )
                    {
                        index02 = 0;
                        if ( mDataNum == MAX_ZONE_NUMBER_NUM )
                            return 0;
                        mData[mDataNum++][index03] = 0;
                    }
                    else
                    {
                        index02 = 1;
                        index03 = 0;
                    }
                }
                else if ( index02 )
                {
                    if ( index03 == MAX_ZONE_NAME_LENGTH )
                        return 0;
                    mData[mDataNum][index03++] = tOriginal[index01];
                }
            }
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
        CloseHandle(hFile);
        result = 0;
    }
    return result;
}

void ZONENAME::Free()
{
}

char* ZONENAME::Return( int tDataIndex )
{
    if ( tDataIndex >= 1 && tDataIndex <= mDataNum )
        return mData[tDataIndex - 1];
    return aEmptyChar;
}

#pragma endregion ZONENAME

