#include "H01_Platform.h"
#include <Core/Memory.h>
#include <Core/FileScope.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

SOBJECT_FOR_GXD::SOBJECT_FOR_GXD( void )
{
    Init();
}

SOBJECT_FOR_GXD::~SOBJECT_FOR_GXD( void )
{
    Free();
}

void SOBJECT_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mSkin = 0;
}
void SOBJECT_FOR_GXD::Free( void )
{
    mCheckValidState = FALSE;
    if (mSkin)
    {
        for (int i = 0; i < mSkinNum; i++)
        {
            mSkin[i].Free();
        }
        mem::release(&mSkin);
    }
}

BOOL SOBJECT_FOR_GXD::CreateWithBlankSkin( int tSkinNum )
{
    int i;

    if ( mCheckValidState )
        return 0;
    if ( tSkinNum < 1 )
        return 0;

    mSkin = mem::alloc<SKIN_FOR_GXD*>( sizeof(SKIN_FOR_GXD) * tSkinNum );
    if (!mSkin)
        return 0;

    for( i = 0; i < tSkinNum; i++ )
    {
        mSkin[i].Free();
    }
    mSkinNum = tSkinNum;
    mCheckValidState = TRUE;

    return 1;
}

//BOOL SOBJECT_FOR_GXD::Save( THISC char *tFileName )
//{
//    HANDLE hFile;
//    DWORD tWriteBytes;
//    int i;
//
//    if ( !mCheckValidState )
//        return 0;
//
//    hFile = CreateFileA( tFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
//    if ( hFile == INVALID_HANDLE_VALUE )
//        return 0;
//
//    if ( !WriteFile(hFile, &mSkinNum, 4, &tWriteBytes, 0) || tWriteBytes != 4 )
//    {
//        CloseHandle(hFile);
//        return 0;
//    }
//
//    if ( mSkinNum <= 0 )
//        return CloseHandle(hFile);
//
//    for ( i = 0; i < mSkinNum; i++ )
//    {
//        if (!SKIN_FOR_GXD::Save(&mSkin[i], hFile))
//        {
//            CloseHandle(hFile);
//            return 0;
//        }
//    }
//    CloseHandle(hFile);
//    return 1;
//}


//BOOL __thiscall SOBJECT_FOR_GXD::SaveForLOD(SOBJECT_FOR_GXD *v1, char *tFileName, int tTrisNum)

//int sub_4D5F40(int a2, unsigned int* a3, int a4)
typedef unsigned int uint32_t;

void tea1_encrypt(uint32_t* v, int len, const uint32_t* k, const uint32_t delta)
{
    int n = 6, j, cc;
    uint32_t sum = 0;
    uint32_t cur;

    while (n-- > 0)
    {
        cur = v[len - 1];
        sum -= delta;
        cc = (sum >> 2) & 3;
        for (j = 0; j < len - 1; ++j)
        {
            v[j] += ((cur ^ k[cc ^ j & 3]) + (v[j + 1] ^ sum)) ^ (((16 * cur) ^ (v[j + 1] >> 3)) + ((4 * v[j + 1]) ^ (cur >> 5)));
            cur = v[j];
        }
        v[len - 1] += ((cur ^ k[cc ^ j & 3]) + (*v ^ sum)) ^ (((16 * cur) ^ (*v >> 3)) + ((4 * *v) ^ (cur >> 5)));
    }
}

void tea1_decrypt(uint32_t* v, int len, const uint32_t* k, const uint32_t delta)
{
    int j, cc;
    uint32_t sum;
    uint32_t cur;

    for (sum = 0xB54CDA56; sum; sum += delta)
    {
        cur = v[0];
        cc = (sum >> 2) & 3;
        for (j = len - 1; j > 0; --j)
        {
            v[j] -= ((v[j - 1] ^ k[cc ^ j & 3]) + (cur ^ sum)) ^ (((16 * v[j - 1]) ^ (cur >> 3)) + ((4 * cur) ^ (v[j - 1] >> 5)));
            cur = v[j];
        }
        v[0] -= ((v[len - 1] ^ k[cc ^ j & 3]) + (cur ^ sum)) ^ (((16 * v[len - 1]) ^ (cur >> 3)) + ((4 * cur) ^ (v[len - 1] >> 5)));
    }
}

int SOBJECT_TEA1(int isEncrypt, unsigned int* v, int len)
{
    //keys
    unsigned int k[4] = {
        0x173456A8,
        0xB34A67FC,
        0x3C67A642,
        0x1E432526
    };
    unsigned int delta = 0x61C88647;

    if (len <= 1)
        return 0;
    if (isEncrypt)
    {
        tea1_encrypt(v, len, k, delta);
    }
    else
    {
        tea1_decrypt(v, len, k, delta);
    }
    return 1;
}

BOOL SOBJECT_FOR_GXD::Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = 0;
    HANDLE hFile;
    DWORD tReadBytes;
    int i;
    BOOL isXTea = FALSE, is1Valid = FALSE;
    char tBuffer[4];

    if ( mCheckValidState )
        return 0;

    FileScope f( tFileName );
    hFile = f.hfile;
    if ( !f.opened )
        return FALSE;

    //if ( !ReadFile(hFile, tBuffer, 4, &tReadBytes, 0) || tReadBytes != 4 )
    if (!f.Read(tBuffer, 4))
        GORET();
    if ( tBuffer[0] == 'T' && tBuffer[1] == 'E' && tBuffer[2] == 'A' && tBuffer[3] == '1' )
    {
        unsigned int value[2];
        //if ( !ReadFile(hFile, value, 8, &tReadBytes, 0) || tReadBytes != 8)
        if (!f.Read(value, 8))
            GORET();
        if ( !SOBJECT_TEA1(0, value, 2) )
            GORET();
        isXTea = TRUE;
        mSkinNum = value[0];
        is1Valid = value[1];
        //printf("xtea:: %d >> %s\n", mSkinNum, tFileName);
    }
    else
    {
        CopyMemory( &mSkinNum, tBuffer, 4 );
        //printf("normal:: %d >> %s\n", mSkinNum, tFileName);
    }

    if (mSkinNum < 1)
        GORET();

    mSkin = mem::alloc<SKIN_FOR_GXD*>(sizeof(SKIN_FOR_GXD) * mSkinNum);
    if (!mSkin)
        GORET();

    for (i = 0; i < mSkinNum; i++)
    {
        mSkin[i].Init();
    }

    for (i = 0; i < mSkinNum; i++)
    {
        result = mSkin[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData, isXTea, is1Valid );
        isXTea = FALSE;
        if (!result)
            GORET();
    }

    result = TRUE;

RET:
    if (result)
    {
        result = CloseHandle(hFile);
    }

    if ( !result )
        Free();
    mCheckValidState = result;

    return result;
}

//BOOL __thiscall SOBJECT_FOR_GXD::LoadOnlyPolygon(SOBJECT_FOR_GXD *This, char *tFileName)

//int __thiscall SOBJECT_FOR_GXD::LoadOnlyTexture(SOBJECT_FOR_GXD *this, char *tFileName)

//void __thiscall SOBJECT_FOR_GXD::CreateTexture(SOBJECT_FOR_GXD *this, int tCheckRemoveFileData)

//void __thiscall SOBJECT_FOR_GXD::DeleteTexture(SOBJECT_FOR_GXD *This)

#define SOBJECT_GXCW_RENDER
void SOBJECT_FOR_GXD::Draw( int tDrawSort, float tFrame, float* tCoord, float* tAngle, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, float tRangeForCulling, BOOL tCheckShadow, void* tWorld, BOOL tCheckCalculateNormal, float tScale[3], int tEffectSort )
{
    int i;
    int iFrame = (int)tFrame;
    TEXTURE_FOR_GXD* pTexture;
    BOOL pDraw;

    if (!mCheckValidState)
        return;

    if (!tMotion || !tMotion->mCheckValidState || iFrame < 0 || iFrame >= tMotion->mFrameNum)
        return;

    float tCenter[3];
    float tRadius = tRangeForCulling * 0.5f;
    tCenter[0] = tCoord[0];
    tCenter[1] = tRadius + tCoord[1];
    tCenter[2] = tCoord[2];

    #ifndef _USRUNITY
    if ( !mGXD->CheckSphereInFrustum( tCenter, tRadius ) )
        return;
    #endif
    
    #ifdef SOBJECT_GXCW_RENDER
    if (tEffectSort == 2)
    {
        int v56;
        mGXD->mGraphicDevice->SetFVF(274);
        TRS();
        mGXD->mWorldMatrix = xTRSMatrix;
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &xTRSMatrix);

        for (i = 0; i < mSkinNum; i++)
            mSkin[i].ReadyForDraw( iFrame, tMotion, tCheckCalculateNormal, tScale );
        if (tDrawSort == 1)
        {
            if (tTexture && tTexture->mTexture)
            {
                if (tTexture->mAlphaModeCase != 2)
                {
                    for (i = 0; i < mSkinNum; i++)
                    {
                        if (mSkin[i].mCheckValidState)
                        {
                            mSkin[i].Draw2( iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0 );
                        }
                    }
                }
            }
            else
            {
                for (i = 0; i < mSkinNum; i++)
                {
                    if (mSkin[i].mCheckValidState)
                    {
                        v56 = 0;
                        pTexture = 0;
                        if (mSkin[i].mEffect.mCheckTextureAnimation && mSkin[i].mAnimationMap->mTexture)
                        {
                            if (mSkin[i].mAnimationMap->mAlphaModeCase == 2 || mSkin[i].mAnimationMap->mAlphaModeCase == 3)
                                continue;
                            v56 = 1;
                        }
                        if (!v56 && mSkin[i].mTexture[0].mTexture)
                        {
                            if (mSkin[i].mTexture[0].mAlphaModeCase == 2 || mSkin[i].mTexture[0].mAlphaModeCase == 3)
                                continue;
                            v56 = 1;
                        }
                        if (v56)
                            goto LABEL_44;
                        if (mSkin->mTexture[0].mAlphaModeCase != 2 && mSkin->mTexture[0].mAlphaModeCase != 3)
                        {
                            pTexture = mSkin->mTexture;
                        LABEL_44:
                            mSkin[i].Draw2( iFrame, tPostTimeForEffect, pTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0 );
                            continue;
                        }
                    }
                }
            }
        }
        if (tDrawSort == 2)
        {
            if (tTexture && tTexture->mTexture)
            {
                if (tTexture->mAlphaModeCase == 2)
                {
                    for (i = 0; i < mSkinNum; i++)
                    {
                        if (mSkin[i].mCheckValidState)
                        {
                            mSkin[i].Draw2( iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0 );
                        }
                    }
                }
            }
            else
            {
                for (i = 0; i < mSkinNum; i++)
                {
                    if (mSkin[i].mCheckValidState)
                    {
                        v56 = 0;
                        pTexture = 0;
                        if (mSkin[i].mEffect.mCheckTextureAnimation && mSkin[i].mAnimationMap->mTexture)
                        {
                            if (mSkin[i].mAnimationMap->mAlphaModeCase != 2 && mSkin[i].mAnimationMap->mAlphaModeCase != 3)
                                continue;
                            v56 = 1;
                        }
                        if (!v56 && mSkin[i].mTexture[0].mTexture)
                        {
                            if (mSkin[i].mTexture[0].mAlphaModeCase != 2 && mSkin[i].mTexture[0].mAlphaModeCase != 3)
                                continue;
                            v56 = 1;
                        }
                        if (v56)
                            goto LABEL_76;
                        if (mSkin->mTexture[0].mAlphaModeCase == 2 || mSkin->mTexture[0].mAlphaModeCase == 3)
                        {
                            pTexture = mSkin->mTexture;
                        LABEL_76:
                            mSkin[i].Draw2( iFrame, tPostTimeForEffect, pTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, 0, 0 );
                            continue;
                        }
                    }
                }
            }
        }
        //if (tCheckShadow)
        //{
        //    if (*(tWorld + 17))
        //    {
        //        v41[0] = *tCoord;
        //        v41[1] = tCoord[1] + tRangeForCulling;
        //        v41[2] = tCoord[2];
        //        v16 = sub_67EDD0(v37, &mGXD->mLightDirectionForShadow);
        //        v42[0] = *v16;
        //        v42[1] = v16[1];
        //        v42[2] = v16[2];
        //        if (WORLD_FOR_GXD::FindRayInWorld(tWorld, v41, v42, &v50, v43, 0))
        //        {
        //            if (*(*(tWorld + 39) + 156 * v50 + 128) != 0.0 && (*(*(tWorld + 39) + 156 * v50 + 136) - *(*(tWorld + 39) + 156 * v50 + 124) * *tCoord - *(*(tWorld + 39) + 156 * v50 + 132) * tCoord[2]) / *(*(tWorld + 39) + 156 * v50 + 128) <= tCoord[1] + 0.1000000014901161)
        //            {
        //                ((*mGXD->mGraphicDevice)->SetFVF)(mGXD->mGraphicDevice, mGXD->mGraphicDevice, 274);
        //                D3DXMatrixTranslation(&pOut, *tCoord, tCoord[1], tCoord[2]);
        //                v27 = *tAngle * 0.01745329238474369;
        //                D3DXMatrixRotationX(&v52, v27);
        //                v26 = tAngle[1] * 0.01745329238474369;
        //                D3DXMatrixRotationY(&a3, v26);
        //                v25 = tAngle[2] * 0.01745329238474369;
        //                D3DXMatrixRotationZ(&v54, v25);
        //                v17 = D3DXMatrixMultiply(&v54, &v36, &a3);
        //                v18 = D3DXMatrixMultiply(v17, &v35, &v52);
        //                qmemcpy(&mGXD->mWorldMatrix, D3DXMatrixMultiply(v18, &v34, &pOut), sizeof(mGXD->mWorldMatrix));
        //                v24 = *(*(tWorld + 39) + 156 * v50 + 136) * -1.0 - 0.1000000014901161;
        //                z = D3DXVECTOR4(*(*(tWorld + 39) + 156 * v50 + 124), *(*(tWorld + 39) + 156 * v50 + 128), *(*(tWorld + 39) + 156 * v50 + 132), v24);
        //                v23 = mGXD->mLightDirectionForShadow.z * -1.0;
        //                v22 = mGXD->mLightDirectionForShadow.y * -1.0;
        //                v21 = mGXD->mLightDirectionForShadow.x * -1.0;
        //                v19 = sub_68D7D0(v21, v22, v23, 0.0);
        //                D3DXMatrixShadow(&v47, v19, z);
        //                qmemcpy(&v47, D3DXMatrixMultiply(&mGXD->mWorldMatrix, &v33, &v47), sizeof(v47));
        //                (*mGXD->mGraphicDevice)->SetTransform(mGXD->mGraphicDevice, D3DTS_WORLD, &v47);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_LIGHTING, 0);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_SHADEMODE, 1);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ZWRITEENABLE, 0);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_STENCILENABLE, 1);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_STENCILFUNC, 3);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_STENCILPASS, 7u);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ALPHABLENDENABLE, 1);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_TEXTUREFACTOR, 0x40000000);
        //                (*mGXD->mGraphicDevice)->SetTextureStageState(mGXD->mGraphicDevice, 0, D3DTSS_COLOROP, 2u);
        //                (*mGXD->mGraphicDevice)->SetTextureStageState(mGXD->mGraphicDevice, 0, D3DTSS_COLORARG1, 3);
        //                (*mGXD->mGraphicDevice)->SetTextureStageState(mGXD->mGraphicDevice, 0, D3DTSS_ALPHAARG1, 3);
        //                for (i = 0; i < mSkinNum; i++)
        //                {
        //                    if (mSkin[i].mCheckValidState && !mSkin[i].mEffect.mCheckBillboard)
        //                        ((*mGXD->mGraphicDevice)->DrawIndexedPrimitiveUP)(mGXD->mGraphicDevice, 4, 0, mSkin[i].mVertexNum, mSkin[i].mTrisNum, mSkin[i].mIndexBuffer, 101, mSkin[i].mVertexBuffer, 32);
        //                }
        //                (*mGXD->mGraphicDevice)->SetTextureStageState(mGXD->mGraphicDevice, 0, D3DTSS_COLOROP, 4);
        //                (*mGXD->mGraphicDevice)->SetTextureStageState(mGXD->mGraphicDevice, 0, D3DTSS_COLORARG1, 2u);
        //                (*mGXD->mGraphicDevice)->SetTextureStageState(mGXD->mGraphicDevice, 0, D3DTSS_ALPHAARG1, 2);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_TEXTUREFACTOR, -1);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ALPHABLENDENABLE, 0);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_STENCILPASS, 1);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_STENCILFUNC, 8);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_STENCILENABLE, 0);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ZWRITEENABLE, 1);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_SHADEMODE, 2);
        //                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_LIGHTING, 1u);
        //            }
        //        }
        //    }
        //}

        return;
    }
    #endif

    if ( tCheckShadow )
    {
        //if (!tWorld->m_pVertexBuffer)
        //    return;
        //v16 = tRangeForCulling + tCoord[1];
        //v17 = tCoord[2];
        //v43 = *tCoord;
        //v45 = v17;
        //v44 = v16;
        //v50 = mGXD.mFrustumPlane[1][3] + v43;
        //v18 = mGXD.mFrustumPlane[2][0];
        //v46[0] = v50;
        //v51 = v18 + v44;
        //v19 = mGXD.mFrustumPlane[2][1];
        //v46[1] = v51;
        //v52 = v19 + v17;
        //v46[2] = v52;
        //if (!WORLD_FOR_GXD::FindRayInWorld(tWorld, &v43, v46, &v54, &v47, 0) || tRangeForCulling * 3.0 < sqrt((v49 - v45) * (v49 - v45) + (v48 - v44) * (v48 - v44) + (v47 - v43) * (v47 - v43)))
            return;
    }

    mGXD->mGraphicDevice->SetFVF(274);
    TRS();
    mGXD->mWorldMatrix = xTRSMatrix;
    mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &xTRSMatrix);

    for (i = 0; i < mSkinNum; i++)
        mSkin[i].ReadyForDraw( iFrame, tMotion, tCheckCalculateNormal, tScale);

    if (tCheckShadow)
    {
    //    for (i = 0; i < mSkinNum; i++)
    //    {
    //        if (!mCheckValidState)
    //            continue;
    //        SKIN_FOR_GXD::Draw(&mSkin[i], iFrame, tPostTimeForEffect, tTexture, tCheckDrawCameraSpecularEffect, tMotion, tCheckShadow, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
    //    }
        return;
    }


    if (tDrawSort == 2)
    {
        if (tTexture && tTexture->mTexture)
        {
            if (tTexture->mAlphaModeCase == 2)
            {
                for (i = 0; i < mSkinNum; i++)
                {
                    if ( !mCheckValidState )
                        continue;
                    mSkin[i].Draw( iFrame, 0.0f, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
                }
            }
        }
        else
        {
            for (i = 0; i < mSkinNum; i++)
            {
                SKIN_FOR_GXD* v24 = mSkin;
                SKIN_FOR_GXD* v25 = &mSkin[i];
                pDraw = FALSE;

                if (!v25->mCheckValidState)
                    continue;

                if (v25->mEffect.mCheckTextureAnimation && v25->mAnimationMap->mTexture)
                    pDraw = TRUE;

                if (!pDraw)
                {
                    if (v25->mTexture[0].mTexture ? v25->mTexture[0].mAlphaModeCase == 2 : v24->mTexture[0].mAlphaModeCase == 2)
                        pDraw = TRUE;
                }

                if(pDraw)
                    mSkin[i].Draw( iFrame, 0.0f, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
            }
        }
        return;
    }
    if (!tTexture || !tTexture->mTexture)
    {
        for (i = 0; i < mSkinNum; i++)
        {
            SKIN_FOR_GXD* v28 = mSkin;
            SKIN_FOR_GXD* v29 = &mSkin[i];
            pDraw = FALSE;
            pTexture = NULL;

            if (!v29->mCheckValidState)
                continue;


            if (v29->mEffect.mCheckTextureAnimation)
            {
                if (v29->mAnimationMap->mTexture)
                    continue;
            }
            if (v29->mTexture[0].mTexture)
            {
                if (v29->mTexture[0].mAlphaModeCase != 2)
                    pDraw = TRUE;
            }
            else if (v28->mTexture[0].mAlphaModeCase != 2)
            {
                pDraw = TRUE;
                pTexture = &v28->mTexture[0];
            }

            if(pDraw)
                mSkin[i].Draw( iFrame, 0.0f, pTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal);
        }
        return;
    }
    if ( tTexture->mAlphaModeCase != 2 )
    {
        for (i = 0; i < mSkinNum; i++)
        {
            if ( !mSkin[i].mCheckValidState )
                continue;
            mSkin[i].Draw( iFrame, 0.0f, tTexture, tCheckDrawCameraSpecularEffect, tMotion, 0, (WORLD_FOR_GXD*)tWorld, tCheckCalculateNormal );
        }
    }
}

//DrawForLOD

//DrawForSelect

#if 0
void SOBJECT_FOR_GXD::GetSkinCoord( THISC int tSelectSkinIndex, float tFrame, float tCoord[3], float tAngle[3], MOTION_FOR_GXD *tMotion, float tSkinCoord[3], float tScale[3] )
{
    #if 1

    CVOID_ARG6( SOBJECT_FOR_GXD, GetSkinCoord, 0x00689860, This, int, tSelectSkinIndex, float ,tFrame, float[3], tCoord, float[3], tAngle, MOTION_FOR_GXD *, tMotion, float[3], tSkinCoord );
    
    #else
    if ( !mCheckValidState )
        return;

    if (!tMotion || !tMotion->mCheckValidState)
        return;
    
    int pFrame = (int)tFrame;
    if( pFrame < 0 || pFrame >= tMotion->mFrameNum )
        return;

    if ( tSelectSkinIndex < 0 || tSelectSkinIndex >= mSkinNum )
        return;
    
    if (!mSkin[tSelectSkinIndex].mCheckValidState)
        return;


    TRS();

    D3DXVECTOR3 pOut;

    SKIN_FOR_GXD* s = &mSkin[tSelectSkinIndex];
    SKINWEIGHT_FOR_GXD* w = s->mWeightBuffer;
    float* mv = s->mMotionVertex;
    D3DXVECTOR3 bi0, bi1, bi2, bi3;

    float bv0 = w->mBlendValue[0];
    float bv1 = w->mBlendValue[1];
    float bv2 = w->mBlendValue[2];
    float bv3 = w->mBlendValue[3];

    bi0 = D3DXVECTOR3(0, 0, 0);
    bi1 = D3DXVECTOR3(0, 0, 0);
    bi2 = D3DXVECTOR3(0, 0, 0);
    bi3 = D3DXVECTOR3(0, 0, 0);

    D3DXMATRIX* mx = &tMotion->mKeyMatrix[pFrame * tMotion->mBoneNum];
    D3DXVec3TransformCoord(&bi0, mv, &mx[w->mBoneIndex[0]]);
    D3DXVec3TransformCoord(&bi1, mv, &mx[w->mBoneIndex[1]]);

    if (w->mBlendValue[2] > 0.0f)
        D3DXVec3TransformCoord(&bi2, mv, &mx[w->mBoneIndex[2]]);

    if (w->mBlendValue[3] > 0.0f)
        D3DXVec3TransformCoord(&bi3, mv, &mx[w->mBoneIndex[3]]);



    pOut.x = bi0.x * bv0 + bi1.x * bv1 + bi2.x * bv2 + bi3.x * bv3;
    pOut.y = bi0.y * bv0 + bi1.y * bv1 + bi2.y * bv2 + bi3.y * bv3;
    pOut.z = bi0.z * bv0 + bi1.z * bv1 + bi2.z * bv2 + bi3.z * bv3;


    D3DXVec3TransformCoord( (D3DXVECTOR3*)tSkinCoord, &pOut, &xTRSMatrix );
    #endif
}
#endif
