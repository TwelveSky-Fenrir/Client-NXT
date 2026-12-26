#include "H01_Platform.h"
#include <Core/ZlibScope.h>

#define GORET() { goto RET; }

TEXTURE_FOR_GXD::TEXTURE_FOR_GXD( void )
{
    Init();
}

TEXTURE_FOR_GXD::~TEXTURE_FOR_GXD( void )
{
    Free();
}

void TEXTURE_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mFileData = 0;
    mProcessModeCase = -1;
    mAlphaModeCase = 0;
    mTexture = 0;
}

void TEXTURE_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mProcessModeCase = -1;
    mAlphaModeCase = 0;
    mem::release( &mFileData );
    SAFE_RELEASE( mTexture );
}

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

BOOL isDXT(D3DXIMAGE_INFO t)
{
    return t.Format == D3DFMT_DXT1 || 
        //t.Format == D3DFMT_DXT2 || 
        t.Format == D3DFMT_DXT3 || t.Format == D3DFMT_DXT5;
}

BOOL TEXTURE_FOR_GXD::Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = FALSE;
    HRESULT hr = S_FALSE;
    FileScope f(hFile);

    int pos = 0;

    if ( mCheckValidState )
        return FALSE;

    if ( !f.Read(&mFileDataSize, 4) )
        return FALSE;
    if ( !mFileDataSize )
        return TRUE;

    ZlibScope z(&f);

    if(z.error)
        GORET();

    if ( !mem::alloc( &mFileData, mFileDataSize ) )
        GORET();

    mem::cpy( mFileData, z.mOriginal, mFileDataSize, &pos );
    mem::cpy( &mProcessModeCase, z.mOriginal, 4, &pos );
    mem::cpy( &mAlphaModeCase, z.mOriginal, 4, &pos );

    hr = D3DXGetImageInfoFromFileInMemory(mFileData, mFileDataSize, &mTextureInfo);
    if (FAILED(hr))
        GORET();

    hr = D3DXCreateTextureFromFileInMemoryEx(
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
        );
    result = SUCCEEDED(hr);

RET:

    if ( tCheckRemoveFileData )
        mem::release( &mFileData );

    if ( !result )
        Free();

    mCheckValidState = result;

    return result;
}

BOOL IsDXT(D3DFORMAT format)
{
    return format == D3DFMT_DXT1 ||
        format == D3DFMT_DXT2 || 
        format == D3DFMT_DXT3 || format == D3DFMT_DXT5;
}

BOOL TEXTURE_FOR_GXD::LoadGXCW(BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData, BYTE* tBuffer, int* newPos)
{
    BYTE* tOriginal = NULL;
    BYTE* tCompress = NULL;
    DWORD tOriginalSize = 0;
    DWORD tCompressSize = 0;
    BOOL result = FALSE;
    int fPos;

    if (!tBuffer)
    {
        return FALSE;
    }
    if (mCheckValidState)
    {
        return FALSE;
    }

    mem::cpy(&mFileDataSize, tBuffer, sizeof(mFileDataSize), &*newPos);
    if (!mFileDataSize)
        return TRUE;
    mem::cpy(&tOriginalSize, tBuffer, sizeof(tOriginalSize), &*newPos);
    mem::cpy(&tCompressSize, tBuffer, sizeof(tCompressSize), &*newPos);

    if (!mem::alloc(&tOriginal, tOriginalSize) || !mem::alloc(&tCompress, tCompressSize))
        GORET();

    mem::cpy(tCompress, tBuffer, tCompressSize, &*newPos);

    if (!::mGXD->Decompress(tCompressSize, tCompress, tOriginalSize, tOriginal))
        GORET();
    if (!mem::alloc(&mFileData, mFileDataSize))
        GORET();

    fPos = 0;
    mem::cpy(mFileData, tOriginal, mFileDataSize, &fPos);
    mem::cpy(&mProcessModeCase, tOriginal, 4, &fPos);
    mem::cpy(&mAlphaModeCase, tOriginal, 4, &fPos);

    HRESULT hr = D3DXGetImageInfoFromFileInMemory(mFileData, mFileDataSize, &mTextureInfo);
    if (FAILED(hr))
        GORET();
    UINT width = mTextureInfo.Width;
    UINT height = mTextureInfo.Height;
    D3DFORMAT format = mTextureInfo.Format;

    //printf("width: %d, height: %d \n", width, height );

    BOOL dxt = IsDXT(format);
    if (!dxt)
        GORET();

    if (tCheckCreateTexture)
    {
        hr = D3DXCreateTextureFromFileInMemoryEx(mGXD->mGraphicDevice, mFileData, mFileDataSize, width, height, 0, 0, format, D3DPOOL_MANAGED, 1, 1, 0, 0, 0, &mTexture);
        if (FAILED(hr))
            GORET();
    }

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

BOOL TEXTURE_FOR_GXD::LoadFromDDS( char *tFileName, int tProcessModeCase, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = FALSE;
    HRESULT hr = S_FALSE;
    if (mCheckValidState)
        return FALSE;

    FileScope f(tFileName);
    if (!f.opened)
        return FALSE;

    mFileDataSize = f.fileSize;
    if (mFileDataSize == INVALID_FILE_SIZE)
        return FALSE;

    if ( !mem::alloc<BYTE*>( &mFileData, mFileDataSize ) )
        GORET();
    if ( !f.Read( mFileData, mFileDataSize ) )
        GORET();

    hr = D3DXGetImageInfoFromFileInMemory( mFileData, mFileDataSize, &mTextureInfo );
    if ( FAILED(hr) )
        GORET();

    if ( !isDXT(mTextureInfo) )
        GORET();

    mProcessModeCase = tProcessModeCase;
    mAlphaModeCase = mTextureInfo.Format == D3DFMT_DXT1 ? *(mFileData + 65) >= *(mFileData + 64) : 2;
    if (tCheckCreateTexture)
    {
        hr = D3DXCreateTextureFromFileInMemoryEx(
            mGXD->mGraphicDevice,
            mFileData,
            mFileDataSize,
            mTextureInfo.Width,
            mTextureInfo.Height,
            mTextureInfo.MipLevels, 0, mTextureInfo.Format, D3DPOOL_MANAGED, 1u, 1u, 0, 0, 0, &mTexture)
            ;
        if (FAILED(hr))
            GORET();
    }
    result = TRUE;

RET:

    if (tCheckRemoveFileData)
        mem::release(&mFileData);

    if (result)
        result = f.Close();

    if (!result)
        Free();

    mCheckValidState = result;

    return result;
}
