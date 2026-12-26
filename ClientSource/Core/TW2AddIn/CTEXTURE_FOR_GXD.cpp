#include "H01_Platform.h"
#include <Core/Memory.h>
#include <Core/FileScope.h>
#include <Core/ZlibScope.h>

BEGIN_NS

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

int NSAPI TEXTURE_FOR_GXD::CheckTwoPowerNumber( int tNumber )
{
    int i;

    if (tNumber < 1)
        return 0;
    for (i = 1; ; i *= 2)
    {
        if (i == tNumber)
            return 1;
        if (i > tNumber)
            break;
    }
    return 0;
}

NSAPI TEXTURE_FOR_GXD::TEXTURE_FOR_GXD( void )
{
    Init();
}

NSAPI TEXTURE_FOR_GXD::~TEXTURE_FOR_GXD( void )
{
    Free();
}

void NSAPI TEXTURE_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mFileData = 0;
    mFileDataSize = 0;
    mProcessModeCase = -1;
    mAlphaModeCase = 0;
    mOrgAlphaModeCase = 0;
    mTexture = 0;
    ZeroMemory(&mTextureInfo, sizeof(mTextureInfo));
}

void NSAPI TEXTURE_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mProcessModeCase = -1;
    mAlphaModeCase = 0;
    mOrgAlphaModeCase = 0;
    mem::release( &mFileData );
    SAFE_RELEASE( mTexture );
}

//BOOL NSAPI TEXTURE_FOR_GXD::LoadFromTGA( char* tFileName, int tProcessModeCase, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
//{
//   CRET_ARG4( BOOL, TEXTURE_FOR_GXD, LoadFromTGA, 0x00417180, This, char*, tFileName, int, tProcessModeCase, BOOL, tCheckCreateTexture, BOOL, tCheckRemoveFileData );
//   return result;
//}
//
//BOOL NSAPI TEXTURE_FOR_GXD::LoadFromDDS( char* tFileName, int tProcessModeCase, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
//{
//   CRET_ARG4( BOOL, TEXTURE_FOR_GXD, LoadFromDDS, 0x004173A0, This, char*, tFileName, int, tProcessModeCase, BOOL, tCheckCreateTexture, BOOL, tCheckRemoveFileData );
//   return result;
//}

BOOL IsDXT( D3DFORMAT format )
{
    return format == D3DFMT_DXT1 || 
        //format == D3DFMT_DXT2 || 
        format == D3DFMT_DXT3 || format == D3DFMT_DXT5;
}

//#define TEST_TEXTURE
#ifdef TEST_TEXTURE
extern BOOL mtestUpgradeTexture;
#endif

BOOL TEXTURE_FOR_GXD::Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = FALSE;
    int offset = 0;

    if ( mCheckValidState )
        return FALSE;

    FileScope f(hFile);
    
    if ( !f.opened )
        return FALSE;

    if ( !f.Read( &mFileDataSize, 4 ) )
        return FALSE;
    if ( !mFileDataSize )
        return TRUE;

    ZlibScope z(&f);
    
    if ( !mem::alloc( &mFileData, mFileDataSize ) )
        GORET();
    mem::cpy(mFileData, z.mOriginal, mFileDataSize, &offset);
    mem::cpy(&mProcessModeCase, z.mOriginal, 4, &offset);
    mem::cpy(&mAlphaModeCase, z.mOriginal, 4, &offset);
    
    HRESULT hr = D3DXGetImageInfoFromFileInMemory(mFileData, mFileDataSize, &mTextureInfo);
    if (FAILED(hr))
        GORET();

    result = SUCCEEDED(
        D3DXCreateTextureFromFileInMemoryEx(
            mGXD->mGraphicDevice, 
            mFileData, 
            mFileDataSize, 
            mTextureInfo.Width, 
            mTextureInfo.Height, 
            mTextureInfo.MipLevels, 
            0, 
            mTextureInfo.Format, 
            D3DPOOL_MANAGED, 
            1, 
            1, 
            0, 
            0, 
            0, 
            &mTexture
        )
    );

RET:

    if (tCheckRemoveFileData)
        mem::release( &mFileData );

    if (!result)
        Free();

    mCheckValidState = result;

    return result;
}

BOOL TEXTURE_FOR_GXD::Load2( BYTE *tBuffer, int *tPos )
{
    BOOL result = FALSE;
    BYTE *tOriginal = NULL, *tCompress = NULL;
    DWORD tOriginalSize = 0;
    DWORD tCompressSize = 0;
    int offset = 0;

    if ( mCheckValidState )
        return FALSE;

    mem::cpy( &mFileDataSize, tBuffer, sizeof(mFileDataSize), &*tPos );
    if ( !mFileDataSize )
        return TRUE;

    mem::cpy( &tOriginalSize, tBuffer, sizeof(tOriginalSize), &*tPos );
    mem::cpy( &tCompressSize, tBuffer, sizeof(tCompressSize), &*tPos );

    if (!mem::alloc( &tOriginal, tOriginalSize) || !mem::alloc( &tCompress, tCompressSize ) )
        GORET();
    mem::cpy( tCompress, tBuffer, tCompressSize, &*tPos );

    if (!::mGXD->Decompress(tCompressSize, tCompress, tOriginalSize, tOriginal))
        GORET();

    if ( !mem::alloc( &mFileData, mFileDataSize ) )
        GORET();
    mem::cpy( mFileData, tOriginal, mFileDataSize, &offset );
    mem::cpy( &mProcessModeCase, tOriginal, 4, &offset );
    mem::cpy( &mAlphaModeCase, tOriginal, 4, &offset );
    
    #ifdef TEST_TEXTURE
    BOOL isut = FALSE;
    if (mtestUpgradeTexture)
    {
        isut = TRUE;
        mtestUpgradeTexture = FALSE;
        FileScope f2("G:\\Unreal\\TwelveSky2Unpack\\output2\\A001001020.SOBJECT.0.TexDiffuse.png");
        if (f2.opened)
        {
            mem::release(&mFileData);
            mFileDataSize = f2.fileSize;
            if (!mem::alloc(&mFileData, mFileDataSize))
                GORET();
            if (!f2.Read(mFileData, mFileDataSize))
                GORET();
            printf("using new diffuse\n");
        }
        else
        {
            printf("error diffuse\n");
        }
        f2.Close();
    }
    #endif

    HRESULT hr = D3DXGetImageInfoFromFileInMemory( mFileData, mFileDataSize, &mTextureInfo );
    if (FAILED(hr))
        GORET();

    UINT width = mTextureInfo.Width;
    UINT height = mTextureInfo.Height;
    D3DFORMAT format = mTextureInfo.Format;
    
    //printf("width: %d, height: %d \n", width, height );

    BOOL dxt = IsDXT(format);
    if (!dxt)
        GORET();

    hr = D3DXCreateTextureFromFileInMemoryEx(mGXD->mGraphicDevice, mFileData, mFileDataSize, width, height, 0, 0, format, D3DPOOL_MANAGED, 1, 1, 0, 0, 0, &mTexture);
    if (FAILED(hr))
        GORET();

    result = TRUE;

RET:
    mem::release(&tOriginal);
    mem::release(&tCompress);

    if (!result)
        Free();

    mem::release(&mFileData);

    mCheckValidState = result;

    return result;

}

END_NS