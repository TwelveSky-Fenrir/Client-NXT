#include "H01_Platform.h"
#include <Core/ZlibScope.h>


BEGIN_NS

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

MOTION2_FOR_GXD::MOTION2_FOR_GXD( void )
{
    Init();
}

MOTION2_FOR_GXD::~MOTION2_FOR_GXD( void )
{
    Free();
}

void NSAPI MOTION2_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mKeyMatrix = 0;
}

void NSAPI MOTION2_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mem::release( &mKeyMatrix );
}

BOOL TW2AddIn::MOTION2_FOR_GXD::Load( char *tFileName, BOOL tLoadSort )
{
    BOOL result = FALSE;
    int tVersion = 0;
    int tIsCompress = 0;
    int tIsVisible = 0;

    if ( mCheckValidState )
        return 0;

    FileScope f(tFileName);

    if (!f.opened)
        return FALSE;

    if (!LoadHeader(f.hfile, &tVersion))
        GORET();

    if (tVersion == 3)
    {
        if (LoadExtraHeader(f.hfile, &tIsVisible, &tIsCompress))
        {
            if (tIsCompress == 1)
            {
                result = LoadCompressedChunk(f.hfile);
                GORET();
            }

            DWORD tOriginalSize, tCompressSize, tReadByte;
            //if (!ReadFile(f.hfile, &tOriginalSize, 4, &tReadByte, 0) || tReadByte != 4)
            if (!f.Read(&tOriginalSize, 4))
                GORET();
            //if (!ReadFile(f.hfile, &tCompressSize, 4, &tReadByte, 0) || tReadByte != 4)
            if (!f.Read(&tCompressSize, 4))
                GORET();
        }
    }
    else if (!tLoadSort)
        GORET();

    result = LoadUncompressedChunk(f.hfile);

RET:
    if (result)
        result = f.Close();

    if (!result)
        Free();

    mCheckValidState = result;

    return result;
}

BOOL MOTION2_FOR_GXD::LoadHeader( HANDLE hFile, int *tVersion )
{
    BOOL result = 0;
    DWORD tReadBytes;
    char tBuffer[8];

    ZeroMemory(tBuffer, sizeof(tBuffer));

    FileScope f(hFile);

    //Ex
    //00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F
    //4D 4F 54 49 4F 4E 33 01 01 00 00 88 4C 01 00 3B   MOTION3☺☺...L☺.;
    //offset: 00-06
    //length: 7
    //if (ReadFile(hFile, tBuffer, 7, &tReadBytes, 0) && tReadBytes == 7)
    if (f.Read(tBuffer, 7))
    {
        if (strncmp("MOTION", tBuffer, 6) == 0)
        {
            *tVersion = tBuffer[6] - '0';
            if ( *tVersion == 2 || *tVersion == 3 )
                result = 1;
        }
    }
    return result;
}

BOOL MOTION2_FOR_GXD::LoadExtraHeader( HANDLE hFile, int *tIsValid, int *tIsCompress )
{
    BOOL result = 0;
    DWORD tReadBytes;
    char tBuffer[4];

    FileScope f(hFile);

    //Ex
    //00 01 02 03 04 05 06 07 08 09 0A 0B 0C 0D 0E 0F
    //4D 4F 54 49 4F 4E 33 01 01 00 00 88 4C 01 00 3B   MOTION3☺☺...L☺.;
    //offset: 07-0A
    //length: 4
    //if (ReadFile(hFile, tBuffer, 4, &tReadBytes, 0) && tReadBytes == 4)
    if (f.Read(tBuffer, 4))
    {
        *tIsValid = tBuffer[0];
        *tIsCompress = tBuffer[1];
        if ( *tIsValid == 1 )
        {
            if( (*tIsCompress == 0 || *tIsCompress == 1) )
                result = 1;
        }
    }
    return result;
}

typedef struct
{
    D3DXQUATERNION quan;
    D3DXVECTOR3 pos;
} MOTION2_MATRIX;

BOOL MOTION2_FOR_GXD::LoadCompressedChunk( HANDLE hFile )
{
    BOOL result = 0;
    //DWORD tReadBytes;
    //DWORD tOriginalSize, tCompressSize;
    MemoryScope tOriginal, tCompress;
    MOTION2_MATRIX mx;
    int offset = 0;
    int fbSize;
    FileScope f(hFile);

    if ( !f.Read( &tOriginal.mSize, 4 ) )
        return FALSE;
    if ( !f.Read( &tCompress.mSize, 4 ) )
        return FALSE;

    if ( !tOriginal.alloc() || !tCompress.alloc() )
        GORET();
    if ( !f.Read( tCompress, tCompress.mSize ) )
        GORET();
    if ( !::mGXD->Decompress( tCompress.mSize, tCompress, tOriginal.mSize, tOriginal ) )
        GORET();
    
    mem::cpy( &mFrameNum, tOriginal, 4, &offset );
    mem::cpy( &mBoneNum, tOriginal, 4, &offset );

    fbSize = (mFrameNum * mBoneNum);

    if ( !mem::alloc( &mKeyMatrix, fbSize * sizeof(D3DXMATRIX) ) )
        GORET();

    for ( int i = 0; i < fbSize; i++ )
    {
        mem::cpy( &mx, tOriginal, sizeof(mx), &offset);

        D3DXMatrixRotationQuaternion( &mKeyMatrix[i], &mx.quan );
        mKeyMatrix[i]._41 = mx.pos.x;
        mKeyMatrix[i]._42 = mx.pos.y;
        mKeyMatrix[i]._43 = mx.pos.z;
    }
    result = TRUE;

RET:

    //mem::release( &tOriginal );
    //mem::release( &tCompress );

    return result;
}

BOOL MOTION2_FOR_GXD::LoadUncompressedChunk( HANDLE hFile )
{
    BOOL result = FALSE;
    MOTION2_MATRIX mx;
    FileScope f(hFile);

    if ( !f.Read( &mFrameNum, 4 ) )
        return FALSE;
    if ( !f.Read( &mBoneNum, 4 ) )
        return FALSE;
    
    int fbSize = (mFrameNum * mBoneNum);

    if ( !mem::alloc( &mKeyMatrix, fbSize * sizeof(D3DXMATRIX) ) )
        return FALSE;

    for ( int i = 0; i < fbSize; i++ )
    {
        if ( !f.Read( &mx, sizeof(mx) ) )
            return FALSE;

        D3DXMatrixRotationQuaternion( &mKeyMatrix[i], &mx.quan );
        mKeyMatrix[i]._41 = mx.pos.x;
        mKeyMatrix[i]._42 = mx.pos.y;
        mKeyMatrix[i]._43 = mx.pos.z;
    }
    return TRUE;
}


void NSAPI MOTION2_FOR_GXD::GetMotion1VoidPtr( MOTION_FOR_GXD * pReturn )
{
    if( pReturn )
    {
        *pReturn = *(MOTION_FOR_GXD*)this;
    }
}

END_NS