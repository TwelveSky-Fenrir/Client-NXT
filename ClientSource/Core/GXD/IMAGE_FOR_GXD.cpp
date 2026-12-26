#include "H01_Platform.h"

#include <Core/Memory.h>

#define GORET() { goto RET; }
IMAGE_FOR_GXD::IMAGE_FOR_GXD(void)
{
    Init();
}

IMAGE_FOR_GXD::~IMAGE_FOR_GXD()
{
    Free();
}

void IMAGE_FOR_GXD::Init()
{
    mCheckValidState = FALSE;
    mTexture = NULL;
}

void IMAGE_FOR_GXD::Free()
{
    mCheckValidState = FALSE;
    SAFE_RELEASE(mTexture);
}

int IMAGE_FOR_GXD::GetTwoPowerNumber(int tNumber)
{
    int result;

    if (tNumber < 1)
        return 0;
    for (result = 1; result < tNumber; result *= 2)
        ;
    return result;
}

BOOL IMAGE_FOR_GXD::Load(char* tFileName)
{
    BOOL result = FALSE;
    MemoryScope tOriginal, tCompress;
    DWORD tOriginalSize, tCompressSize;
    DWORD tReadBytes;
    DWORD size;
    int textureSize;
    int width;
    int height;

    HANDLE hFile = CreateFileA( tFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    if (hFile == INVALID_HANDLE_VALUE)
        return FALSE;

    size = GetFileSize(hFile, 0);
    if (size == INVALID_FILE_SIZE)
        GORET();

    if (!tCompress.alloc(size))
        GORET();

    if (!ReadFile(hFile, tCompress, size, &tReadBytes, 0) || tReadBytes != size)
        GORET();

    //typedef struct
    //{
    //    DWORD tOriginalSize;
    //    DWORD tCompressSize;
    //    BYTE* tCompress;
    //} IMAGE_FOR_COMPRESS;

    tOriginalSize = *(DWORD*)&tCompress[0];
    tCompressSize = *(DWORD*)&tCompress[4];

    if (!tOriginal.alloc(tOriginalSize))
        GORET();

    if(!mGXD)
        GORET();

    if (!mGXD->Decompress(tCompressSize, &tCompress[8], tOriginalSize, tOriginal))
        GORET();

    //typedef struct
    //{
    //    D3DXIMAGE_INFO mTextureInfo; //offset 0, size = 28
    //    D3DFORMAT mLoadFormat; //offset 28, size = 4
    //    int mTextureSize; //offset 32, size = 4
    //    IDirect3DTexture9 *mTexture; //offset 36, size = mTextureSize
    //} IMAGE_FOR_UNCOMPRESS;

    memcpy(&mTextureInfo, &tOriginal[0], sizeof(mTextureInfo));

    mLoadFormat = *(D3DFORMAT*)&tOriginal[28];
    textureSize = *(int*)&tOriginal[32];
    width = GetTwoPowerNumber(mTextureInfo.Width);
    height = GetTwoPowerNumber(mTextureInfo.Height);

    if (FAILED(D3DXCreateTextureFromFileInMemoryEx(
        mGXD->mGraphicDevice,
        &tOriginal[36],
        textureSize,
        width,
        height,
        1,
        0,
        mLoadFormat,
        D3DPOOL_MANAGED,
        1,
        1,
        0,
        0,
        0,
        &mTexture))
        )
        GORET();

    result = TRUE;

RET:

    if (!result)
    {
        CloseHandle(hFile);
    }
    else
    {
        result = CloseHandle(hFile);
    }
    if (!result)
        Free();

    mCheckValidState = result;

    return result;
}

void IMAGE_FOR_GXD::Draw(int tX, int tY, BOOL tCheckExistPartInfo, int iX, int iY, int lX, int lY)
{
    D3DXVECTOR3 pos;
    RECT r;

    if (!mCheckValidState)
        return;
    if (tCheckExistPartInfo)
    {
        r.left = iX;
        r.top = iY;
        r.right = lX + iX;
        r.bottom = lY + iY;
    }
    else
    {
        r.left = 0;
        r.top = 0;
        r.right = mTextureInfo.Width;
        r.bottom = mTextureInfo.Height;
    }
    pos = D3DXVECTOR3((FLOAT)tX, (FLOAT)tY, 0.0f);
    mGXD->mGraphicSprite->Draw(mTexture, &r, 0, &pos, -1);
}

void IMAGE_FOR_GXD::Draw2(int tX, int tY, float tScaleX, float tScaleY)
{
    D3DXVECTOR3 pos;
    RECT r;
    D3DXMATRIX oldTransform;
    D3DXMATRIX pOut;

    if (!mCheckValidState)
        return;

    r.left = 0;
    r.top = 0;
    r.right = mTextureInfo.Width;
    r.bottom = mTextureInfo.Height;
    mGXD->mGraphicSprite->GetTransform(&oldTransform);
    D3DXMatrixScaling(&pOut, tScaleX, tScaleY, 1.0f);
    mGXD->mGraphicSprite->SetTransform(&pOut);
    pos = D3DXVECTOR3((FLOAT)tX, (FLOAT)tY, 0.0f);
    mGXD->mGraphicSprite->Draw(mTexture, &r, 0, &pos, -1);
    mGXD->mGraphicSprite->SetTransform(&oldTransform);
}
