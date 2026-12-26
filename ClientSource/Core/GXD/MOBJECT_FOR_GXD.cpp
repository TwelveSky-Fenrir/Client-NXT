#include "H01_Platform.h"
#include <Core/Memory.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }
// 
//int sub_6A4D60(int IsEnc1OrDec0, unsigned int* value, int value_length)
int MOBJECT_TEA1(int IsEnc1OrDec0, unsigned int* value, int value_length)
{
    int tea_round0; // eax
    unsigned int v5; // [esp+4h] [ebp-2Ch]
    unsigned int v6; // [esp+4h] [ebp-2Ch]
    unsigned int v7[4]; // [esp+8h] [ebp-28h]
    unsigned int i; // [esp+18h] [ebp-18h]
    unsigned int k; // [esp+1Ch] [ebp-14h]
    int tea_round; // [esp+20h] [ebp-10h]
    unsigned int delta; // [esp+24h] [ebp-Ch]
    unsigned int v12; // [esp+28h] [ebp-8h]
    int j; // [esp+2Ch] [ebp-4h]

    if (value_length <= 1)
        return 0;
    v7[0] = 0x173456A8;
    v7[1] = 0xB34A67FC;
    v7[2] = 0x3C67A642;
    v7[3] = 0x1E432526;
    k = 0;
    delta = 0x9E3779B9;
    tea_round = 6;
    if (IsEnc1OrDec0)
    {
        for (i = value[value_length - 1]; ; i = value[value_length - 1])
        {
            tea_round0 = tea_round--;
            if (tea_round0 <= 0)
                break;
            k += delta;
            v5 = (k >> 2) & 3;
            for (j = 0; j < value_length - 1; ++j)
            {
                v12 = value[j + 1];
                value[j] += ((i ^ v7[v5 ^ j & 3]) + (v12 ^ k)) ^ (((16 * i) ^ (v12 >> 3)) + ((4 * v12) ^ (i >> 5)));
                i = value[j];
            }
            v12 = *value;
            value[value_length - 1] += ((i ^ v7[v5 ^ j & 3]) + (v12 ^ k)) ^ (((16 * i) ^ (v12 >> 3)) + ((4 * v12) ^ (i >> 5)));
        }
    }
    else
    {
        v12 = *value;
        for (k = delta * tea_round; k; k -= delta)
        {
            v6 = (k >> 2) & 3;
            for (j = value_length - 1; j > 0; --j)
            {
                i = value[j - 1];
                value[j] -= ((i ^ v7[v6 ^ j & 3]) + (v12 ^ k)) ^ (((16 * i) ^ (v12 >> 3)) + ((4 * v12) ^ (i >> 5)));
                v12 = value[j];
            }
            i = value[value_length - 1];
            *value -= ((i ^ v7[v6 ^ j & 3]) + (v12 ^ k)) ^ (((16 * i) ^ (v12 >> 3)) + ((4 * v12) ^ (i >> 5)));
            v12 = *value;
        }
    }
    return 1;
}

MOBJECT_FOR_GXD::MOBJECT_FOR_GXD( void )
{
    Init();
}

MOBJECT_FOR_GXD::~MOBJECT_FOR_GXD( void )
{
    Free();
}

void MOBJECT_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mMesh = 0;
    mSize = 0;
}

void MOBJECT_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    if ( mMesh )
    {
        for ( int i = 0; i < mMeshNum; i++ )
        {
            mMesh[i].Free();
        }
        mem::release( &mMesh );
    }
    mem::release( &mSize );
}

BOOL MOBJECT_FOR_GXD::CreateWithBlankMesh( int tMeshNum )
{
    #if 1
    return 1;
    #else
    BOOL result = FALSE;
    int i;

    if ( mCheckValidState )
        return 0;

    mMesh = mem::alloc<MESH_FOR_GXD*>( sizeof(MESH_FOR_GXD) * tMeshNum );
    if (!mMesh)
        GORET();
    for( i = 0; i < tMeshNum; i++ )
    {
        MESH_FOR_GXD::Init(&mMesh[i]);
    }
    for( i = 0; i < tMeshNum; i++ )
    {
        MESH_FOR_GXD::Init(&mMesh[i]);
    }
    mSize = mem::alloc<MESHSIZE_FOR_GXD*>( tMeshNum * sizeof(MESHSIZE_FOR_GXD) );
    if ( mSize )
        result = TRUE;

RET:
    if (!result)
    {
        MOBJECT_FOR_GXD::Free(This);
    }
    else
    {
        mMeshNum = tMeshNum;
        mCheckValidState = TRUE;
    }
    return result;
    #endif
}

//BOOL MOBJECT_FOR_GXD::Save( THISC char *tFileName )
//{
//    BOOL result = FALSE;
//    HANDLE hFile;
//    DWORD tWriteBytes;
//    int i;
//
//    if ( !mCheckValidState )
//        return 0;
//    hFile = CreateFileA( tFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
//    if ( hFile == INVALID_HANDLE_VALUE )
//        return 0;
//    if ( !WriteFile(hFile, &mMeshNum, 4u, &tWriteBytes, 0) || tWriteBytes != 4 )
//    {
//        RET:
//        if (!result)
//        {
//            CloseHandle(hFile);
//        }
//        else
//        {
//            result = CloseHandle(hFile);
//        }
//        return result;
//    }
//    if ( mMeshNum < 1 )
//        return CloseHandle(hFile);
//    for ( i = 0; i < mMeshNum; ++i )
//    {
//        if (!MESH_FOR_GXD::Save( &mMesh[i] ))
//            goto RET;
//    }
//
//    result = TRUE;
//    goto RET;
//}
//
//BOOL MOBJECT_FOR_GXD::Save2( THISC HANDLE hFile )
//{
//    DWORD tWriteBytes;
//    int i;
//
//    if ( !WriteFile(hFile, This, 4u, &tWriteBytes, 0) || tWriteBytes != 4 )
//        return 0;
//    if ( !mCheckValidState )
//        return 1;
//
//    if ( !WriteFile(hFile, &mMeshNum, 4u, &tWriteBytes, 0) || tWriteBytes != 4 )
//        return 0;
//
//    for ( i = 0; i < mMeshNum; ++i )
//    {
//        if (!MESH_FOR_GXD::Save( &mMesh[i] ))
//            return 0;
//    }
//
//    return 1;
//}

#define MOB_TEA1

//disable chinese text effect, draw dragon
MOBJECT_FOR_GXD* cl_eff_ignore_cn_text1 = NULL;
MOBJECT_FOR_GXD* cl_eff_ignore_cn_text2 = NULL;

#include <Core/FileScope.h>

BOOL MOBJECT_FOR_GXD::Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    #if 0

    CRET_ARG3(BOOL, MOBJECT_FOR_GXD, Load, 0x00687740, This, char *, tFileName, BOOL, tCheckCreateTexture, BOOL, tCheckRemoveFileData);
    return result;

    #else

    int i;
    HANDLE hFile;
    BOOL result = FALSE;
    DWORD tReadBytes;
    BOOL tIsXTEA1 = FALSE;
    BOOL tXTEA1mCheckValidState = FALSE;

    if ( mCheckValidState )
        return FALSE;

    FileScope f(tFileName);

    if (!f.opened)
        return FALSE;

    //hFile = CreateFileA( tFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL );
    hFile = f.hfile;
    if ( hFile == INVALID_HANDLE_VALUE )
        return FALSE;

    #ifdef MOB_TEA1
    char tBuffer[4];
    //if ( !ReadFile( hFile, tBuffer, 4, &tReadBytes, 0) || tReadBytes != 4 )
    if ( !f.Read(tBuffer, 4))
        GORET();
    if ( tBuffer[0] == 'T' && tBuffer[1] == 'E' && tBuffer[2] == 'A' && tBuffer[3] == '1' )
    {
        unsigned int tea1Key[2];
        //if ( !ReadFile( hFile, tea1Key, 8, &tReadBytes, 0) || tReadBytes != 8 )
        if ( !f.Read(tea1Key, 8))
            GORET();
        if (!MOBJECT_TEA1(0, tea1Key, 2))
            GORET();

        tIsXTEA1 = TRUE;
        mMeshNum = tea1Key[0];
        //printf("%s = XTEA1 : MeshNum = %d\n", tFileName, mMeshNum);
    }
    else
    {
        CopyMemory( &mMeshNum, tBuffer, 4 );
        //printf("%s = Default : MeshNum = %d\n", tFileName, mMeshNum);
    }

    if ( !cl_eff_ignore_cn_text1 && strstr(tFileName, "E254001") )
    {
        cl_eff_ignore_cn_text1 = this;
        //mMeshNum = 3; //index 2 == chinese text effect
    }
    if ( !cl_eff_ignore_cn_text2 && strstr(tFileName, "E255001") )
    {
        cl_eff_ignore_cn_text2 = this;
        //mMeshNum = 3; //index 2 == chinese text effect
    }

    #else
    if ( !ReadFile(hFile, &mMeshNum, 4u, &tReadBytes, 0) || tReadBytes != 4 )
        GORET();
    #endif

    mMesh = mem::alloc<MESH_FOR_GXD*>( sizeof(MESH_FOR_GXD) * mMeshNum );
    if ( !mMesh )
        GORET();
    for ( i = 0; i < mMeshNum; i++ )
    {
        mMesh[i].Init();
    }
    for ( i = 0; i < mMeshNum; i++ )
    {
        if ( !mMesh[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData ) )
            GORET();
    }
    mSize = mem::alloc<MESHSIZE_FOR_GXD*>( mMeshNum * sizeof(MESHSIZE_FOR_GXD) );
    if ( mSize )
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
    //printf(">> load result = %d\n", result);

    return result;

    #endif
}

BOOL MOBJECT_FOR_GXD::Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    #if 0

    CRET_ARG2(BOOL, MOBJECT_FOR_GXD, Load2, 0x006878A0, This, BOOL, tCheckCreateTexture, BOOL, tCheckRemoveFileData);
    return result;

    #else
    int i;
    BOOL result = FALSE;
    DWORD tReadBytes;

    FileScope f(hFile);

    if ( mCheckValidState )
        return FALSE;

    //if ( !ReadFile(hFile, &mCheckValidState, 4, &tReadBytes, 0) || tReadBytes != 4 )
    if (!f.Read(&mCheckValidState, 4))
        return FALSE;

    if ( !mCheckValidState )
        return TRUE;

    mCheckValidState = FALSE;
    //if (!ReadFile(hFile, &mMeshNum, 4, &tReadBytes, 0) || tReadBytes != 4)
    if (!f.Read(&mMeshNum, 4))
        GORET();

    mMesh = mem::alloc<MESH_FOR_GXD*>( sizeof(MESH_FOR_GXD) * mMeshNum );
    if ( !mMesh )
        GORET();

    for ( i = 0; i < mMeshNum; i++ )
    {
        mMesh[i].Init();
    }
    for ( i = 0; i < mMeshNum; i++ )
    {
        if ( !mMesh[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData ) )
            GORET();
    }
    mSize = mem::alloc<MESHSIZE_FOR_GXD*>( mMeshNum * sizeof(MESHSIZE_FOR_GXD) );
    if ( mSize )
        result = TRUE;

RET:

    if (!result)
        Free();
    mCheckValidState = result;

    return result;
    #endif
}

BOOL MOBJECT_FOR_GXD::GetMeshSize( float tFrame, float tCoord[3], float tAngle[3], float tScale[3] )
{
    #if 0
    CRET_ARG3(BOOL, MOBJECT_FOR_GXD, GetMeshSize, 0x00687E10, This, float, tFrame, float[3], tCoord, float[3], tAngle );
    return result;
    #else
    int i;
    int iFrame = (int)tFrame;

    if ( !mCheckValidState )
        return 0;

    if ( iFrame < 0 || iFrame >= mMesh->mFrameNum )
        return 0;

    TRS();

    for (i = 0; i < mMeshNum; i++)
    {
        if (!mMesh[i].mCheckValidState)
            continue;
        //if ( MOBJECT_FOR_GXD::GetMeshSizeBeforeScale(This, i, v14, &v13) )
        {
            D3DXVec3TransformNormal( (D3DXVECTOR3*)mSize[i].mAxis[0], (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mAxis[0], &xTRSMatrix );
            D3DXVec3TransformNormal( (D3DXVECTOR3*)mSize[i].mAxis[1], (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mAxis[1], &xTRSMatrix );
            D3DXVec3TransformNormal( (D3DXVECTOR3*)mSize[i].mAxis[2], (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mAxis[2], &xTRSMatrix );
            mSize[i].mExtent[0] = mMesh[i].mSize[iFrame].mExtent[0];
            mSize[i].mExtent[1] = mMesh[i].mSize[iFrame].mExtent[1];
            mSize[i].mExtent[2] = mMesh[i].mSize[iFrame].mExtent[2];
            mSize[i].mRadius = mMesh[i].mSize[iFrame].mRadius;
            D3DXVec3TransformCoord( (D3DXVECTOR3*)mSize[i].mCenter, (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mCenter, &xTRSMatrix );
        }
    }
    return 1;
    #endif
}

void MOBJECT_FOR_GXD::Draw( int tDrawSort, float tFrame, float tCoord[3], float tAngle[3], float tPostTimeForEffect, TEXTURE_FOR_GXD *tTexture, BOOL tCheckDrawCameraSpecularEffect, BYTE tBlendValue, float tScale[3] )
{
    int i;
    float tCenter[3];
    BOOL pDraw;
    TEXTURE_FOR_GXD* pTexture;
    int iFrame = (int)tFrame;

    if ( !mCheckValidState )
        return;

    if (tDrawSort < 1 || tDrawSort > 2)
        return;


    if ( iFrame < 0 || iFrame >= mMesh->mFrameNum )
        return;

    mGXD->mGraphicDevice->SetFVF(274);
    TRS();
    mGXD->mWorldMatrix = xTRSMatrix;
    mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &xTRSMatrix);


    if (tDrawSort == 2)
    {
        if (tTexture && tTexture->mTexture)
        {
            if (tTexture->mAlphaModeCase == 2)
            {
                for (i = 0; i < mMeshNum; i++)
                {
                    if (!mMesh[i].mCheckValidState)
                        continue;

                    if ((this == cl_eff_ignore_cn_text1 || this == cl_eff_ignore_cn_text2) && i == 2) continue;

                    D3DXVec3TransformCoord((D3DXVECTOR3*)tCenter, (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mCenter, &mGXD->mWorldMatrix);
                    if (mGXD->CheckSphereInFrustum(tCenter, mMesh[i].mSize[iFrame].mRadius))
                        mMesh[i].Draw( iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, 0);
                }
            }
            return;
        }
        for (i = 0; i < mMeshNum; i++)
        {
            if (!mMesh[i].mCheckValidState)
                continue;

            if ((this == cl_eff_ignore_cn_text1 || this == cl_eff_ignore_cn_text2) && i == 2) continue;

            D3DXVec3TransformCoord((D3DXVECTOR3*)tCenter, (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mCenter, &mGXD->mWorldMatrix);
            if (!mGXD->CheckSphereInFrustum(tCenter, mMesh[i].mSize[iFrame].mRadius))
                continue;

            pDraw = 0;
            pTexture = 0;

            if (mMesh[i].mEffect.mCheckTextureAnimation && mMesh[i].mTextureAnimation->mTexture)
                pDraw = TRUE;

            if (!pDraw)
            {
                if (mMesh[i].mTexture[0].mTexture)
                {
                    if (mMesh[i].mTexture[0].mAlphaModeCase == 2)
                        pDraw = TRUE;
                }
                else if (mMesh[0].mTexture[0].mAlphaModeCase == 2)
                {
                    pDraw = TRUE;
                    pTexture = mMesh[0].mTexture;
                }
            }

            if(pDraw)
                mMesh[i].Draw( iFrame, tPostTimeForEffect, pTexture, tCheckDrawCameraSpecularEffect, 0);
        }
        return;
    }
    if (!tTexture || !tTexture->mTexture)
    {
        for (i = 0; i < mMeshNum; i++)
        {
            if (!mMesh[i].mCheckValidState)
                continue;

            if ((this == cl_eff_ignore_cn_text1 || this == cl_eff_ignore_cn_text2) && i == 2) continue;

            D3DXVec3TransformCoord((D3DXVECTOR3*)tCenter, (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mCenter, &mGXD->mWorldMatrix);
            if (!mGXD->CheckSphereInFrustum(tCenter, mMesh[i].mSize[iFrame].mRadius))
                continue;

            pDraw = 0;
            pTexture = 0;

            if (mMesh[i].mEffect.mCheckTextureAnimation)
            {
                if (mMesh[i].mTextureAnimation->mTexture)
                    continue;
            }
            if (mMesh[i].mTexture[0].mTexture)
            {
                if (mMesh[i].mTexture[0].mAlphaModeCase != 2)
                    pDraw = TRUE;
            }
            else if (mMesh[0].mTexture[0].mAlphaModeCase != 2)
            {
                pDraw = TRUE;
                pTexture = mMesh[0].mTexture;
            }

            if(pDraw)
                mMesh[i].Draw( iFrame, tPostTimeForEffect, pTexture, tCheckDrawCameraSpecularEffect, tBlendValue);
        }
        return;
    }
    if (tTexture->mAlphaModeCase != 2)
    {
        for (i = 0; i < mMeshNum; i++)
        {
            if (!mMesh[i].mCheckValidState)
                continue;

            if ((this == cl_eff_ignore_cn_text1 || this == cl_eff_ignore_cn_text2) && i == 2) continue;

            D3DXVec3TransformCoord((D3DXVECTOR3*)tCenter, (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mCenter, &mGXD->mWorldMatrix);
            if (mGXD->CheckSphereInFrustum(tCenter, mMesh[i].mSize[iFrame].mRadius))
                mMesh[i].Draw( iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, tBlendValue);
        }
    }
}


BOOL MOBJECT_FOR_GXD::TestCameraInMObject( float tFrame, float tCoord[3], float tAngle[3], float tCameraLook[3], float tCameraEye[3] )
{
    if (!mCheckValidState)
        return 0;
    
    int iFrame = (int)tFrame;
    if (iFrame < 0 || iFrame >= mMesh->mFrameNum)
        return 0;

    float tScale[3] = {1,1,1};
    TRS();

    float tV[3];

    tV[0] = tCameraEye[0] - tCameraLook[0];
    tV[1] = tCameraEye[1] - tCameraLook[1];
    tV[2] = tCameraEye[2] - tCameraLook[2];

    for (int i = 0; i < mMeshNum; i++)
    {
        if (!mMesh[i].mCheckValidState) continue;

        D3DXVec3TransformNormal( (D3DXVECTOR3*)mSize[i].mAxis[0], (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mAxis[0], &xTRSMatrix);
        D3DXVec3TransformNormal( (D3DXVECTOR3*)mSize[i].mAxis[1], (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mAxis[1], &xTRSMatrix );
        D3DXVec3TransformNormal( (D3DXVECTOR3*)mSize[i].mAxis[2], (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mAxis[2], &xTRSMatrix );

        mSize[i].mExtent[0] = mMesh[i].mSize[iFrame].mExtent[0];
        mSize[i].mExtent[1] = mMesh[i].mSize[iFrame].mExtent[1];
        mSize[i].mExtent[2] = mMesh[i].mSize[iFrame].mExtent[2];
        mSize[i].mRadius = mMesh[i].mSize[iFrame].mRadius;

        D3DXVec3TransformCoord( (D3DXVECTOR3*)mSize[i].mCenter, (D3DXVECTOR3*)mMesh[i].mSize[iFrame].mCenter, &xTRSMatrix );
        if (mGXD->CheckCollisionForSegmentMS( tCameraLook, tV, &mSize[i]) )
            return 1;

    }
    return 0;
}
