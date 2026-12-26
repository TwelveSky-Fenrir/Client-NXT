#include "H01_Platform.h"
#include <Core/Memory.h>
#include <Core/FileScope.h>
#include <Core/ZlibScope.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

typedef struct {
    D3DXQUATERNION quan;
    D3DXVECTOR3 pos;
} MOTION_MATRIX;

MOTION_FOR_GXD::MOTION_FOR_GXD( void )
{
    Init();
}

MOTION_FOR_GXD::~MOTION_FOR_GXD( void )
{
    Free();
}

void MOTION_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mKeyMatrix = 0;
}

void MOTION_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mem::release( &mKeyMatrix );
}

BOOL MOTION_FOR_GXD::Load( char *tFileName )
{
    BOOL result = FALSE;
    MemoryScope tFileData;
    DWORD tFileSize;
    MOTION_MATRIX mx;
    int mxSize = sizeof(mx);
    int offset = 0;
    int fbSize;

    if ( mCheckValidState )
        return FALSE;

    FileScope f(tFileName);

    if (!f.opened)
        return FALSE;

    tFileSize = f.fileSize;
    if( tFileSize == INVALID_FILE_SIZE )
        return FALSE;
    
    if ( !f.Read( &mFrameNum, 4 ) || mFrameNum < 1 )
        GORET();

    if ( !f.Read( &mBoneNum, 4 ) || mBoneNum < 1 )
        GORET();

    fbSize = mFrameNum * mBoneNum;
    if ( !tFileData.alloc( fbSize * sizeof(D3DXMATRIX) ) )
        GORET();
    if ( !f.Read( tFileData, tFileSize ) )
        GORET();

    mKeyMatrix = mem::alloc<D3DXMATRIX*>( fbSize * sizeof(D3DXMATRIX) );
    if ( !mKeyMatrix )
        GORET();

    for ( int i = 0; i < fbSize; i++ )
    {
        mem::cpy( &mx, tFileData, mxSize, &offset );
        D3DXMatrixRotationQuaternion( &mKeyMatrix[i], &mx.quan );
        mKeyMatrix[i]._41 = mx.pos.x;
        mKeyMatrix[i]._42 = mx.pos.y;
        mKeyMatrix[i]._43 = mx.pos.z;
    }
    result = TRUE;

RET:

    if ( result )
        result = f.Close();

    if ( !result )
        Free();

    mCheckValidState = result;

    return result;
}

BOOL MOTION_FOR_GXD::Load( HANDLE hFile )
{
    BOOL result = FALSE;
    int fbSize;
    MOTION_MATRIX mx;
    int mxSize = sizeof(mx);
    int offset = 0;

    if ( mCheckValidState )
        return 0;
    
    FileScope f(hFile);

    if ( !f.opened )
        return 0;

    if ( !f.Read(&mCheckValidState, 4 ) )
        return 0;
    if ( !mCheckValidState )
        return 1;

    ZlibScope z;

    if ( !z.UnpackMotion( &f, &mFrameNum, &mBoneNum, &offset ) )
        goto RET;

    fbSize = mFrameNum * mBoneNum;
    mKeyMatrix = mem::alloc<D3DXMATRIX*>( fbSize * sizeof(D3DXMATRIX) );
    if ( !mKeyMatrix )
        GORET();

    for ( int i = 0; i < fbSize; i++ )
    {
        mem::cpy( &mx, z.mOriginal, mxSize, &offset );
        D3DXMatrixRotationQuaternion( &mKeyMatrix[i], &mx.quan );
        mKeyMatrix[i]._41 = mx.pos.x;
        mKeyMatrix[i]._42 = mx.pos.y;
        mKeyMatrix[i]._43 = mx.pos.z;
    }
    result = TRUE;

RET:

    if ( !result )
        Free();

    mCheckValidState = result;

    return result;
}
