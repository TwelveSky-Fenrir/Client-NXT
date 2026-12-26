#include "H01_Platform.h"
#include <Core/Memory.h>

//#define GORET() { TRACEI();  goto RET; }
#define GORET() {  goto RET; }

SKIN_FOR_GXD::SKIN_FOR_GXD( void )
{
    Init();
}

SKIN_FOR_GXD::~SKIN_FOR_GXD( void )
{
    Free();
}

void SKIN_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mVertex = 0;
    mNormal = 0;
    mUV = 0;
    mWeight = 0;
    mTris = 0;
    mVertexBuffer = 0;
    mWeightBuffer = 0;
    mIndexBuffer = 0;
    mMotionVertex = 0;
    mMotionNormal = 0;
    mTexture[0].Init();
    mTexture[1].Init();
    mAnimationMap = 0;

    //mScaleValue = D3DXVECTOR3(1, 1, 1);
    //mScaleKeyMatrix = NULL;
}

void SKIN_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mem::release(&mVertex);
    mem::release(&mNormal);
    mem::release(&mUV);
    mem::release(&mWeight);
    mem::release(&mTris);
    mem::release(&mVertexBuffer);
    mem::release(&mWeightBuffer);
    mem::release(&mIndexBuffer);
    mem::release(&mMotionVertex);
    mem::release(&mMotionNormal);
    mTexture[0].Free();
    mTexture[1].Free();
    if (mAnimationMap)
    {
        for (int i = 0; i < mAnimationMapNum; i++)
        {
            mAnimationMap[i].Free();
        }
        mem::release(&mAnimationMap);
    }

    //mem::release(&mScaleKeyMatrix);
}

#include <Core/FileScope.h>

BOOL SKIN_FOR_GXD::Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData, BOOL isXTea, BOOL tCheckValidValue )
{
    #if 0
    CRET_ARG3( BOOL, SKIN_FOR_GXD, Load, 0x00697A80, This, HANDLE, hFile, BOOL, tCheckCreateTexture, BOOL, tCheckRemoveFileData );
    printf("vertexNum=%d: uvNum=%d: weightNum=%d: trisNum=%d, anim:%d\n", mVertexNum, mUVNum, mWeightNum, mTrisNum, mAnimationMapNum);
    return result;
    #endif

    #if 1
    BOOL result = 0;
    DWORD tReadBytes;
    DWORD tOriginalSize, tCompressSize;
    MemoryScope tOriginal, tCompress;
    int tPos = 0;
    int vtxSize;
    int idxSize;
    int f3Size;
    int fPos;

    if ( mCheckValidState )
        return 0;

    FileScope f(hFile);
    if (!f.opened)
        return FALSE;

    if (isXTea)
    {
        mCheckValidState = tCheckValidValue;
    }
    else
    {
        if (!f.Read( &mCheckValidState, 4))
             GORET();
    }

    if (!mCheckValidState)
        return 1;

    mCheckValidState = FALSE;

    if ( !f.Read( &tOriginalSize, 4))
         GORET();
    if ( !f.Read( &tCompressSize, 4))
         GORET();
    if ( !tOriginal.alloc(tOriginalSize) || !tCompress.alloc(tCompressSize) )
        GORET();
    if ( !f.Read( tCompress, tCompressSize))
         GORET();
    if ( !mGXD->Decompress( tCompressSize, tCompress, tOriginalSize, tOriginal ) )
         GORET();

    mem::cpy( &mEffect, tOriginal, sizeof(mEffect), &tPos );
    mem::cpy( &mVertexNum, tOriginal, sizeof(mVertexNum), &tPos );
    mem::cpy( &mUVNum, tOriginal, sizeof(mUVNum), &tPos );
    mem::cpy( &mWeightNum, tOriginal, sizeof(mWeightNum), &tPos );
    mem::cpy( &mTrisNum, tOriginal, sizeof(mTrisNum), &tPos );
    mem::cpy( &mSize, tOriginal, sizeof(mSize), &tPos);

    vtxSize = sizeof(SKINVERTEX_FOR_GXD) * mVertexNum;
    mVertexBuffer = mem::alloc<SKINVERTEX_FOR_GXD*>(vtxSize);
    if (!mVertexBuffer)
         GORET();
    mem::cpy( mVertexBuffer, tOriginal, vtxSize, &tPos );

    if (mVertexNum == 4 && mUVNum == 4 && mTrisNum == 2)
    {
        SKINVERTEX_FOR_GXD tBillboard[4];
        memcpy(tBillboard, mVertexBuffer, sizeof(tBillboard));
        float v21, v64[2], v65[2], v66[2], v67[2], v62[2], v63[1];

        v64[0] = tBillboard[0].mT[0];
        v64[1] = tBillboard[0].mT[1];
        v21 = tBillboard[0].mT[1];
        v65[0] = tBillboard[1].mT[0];
        v65[1] = tBillboard[1].mT[1];
        v66[0] = tBillboard[2].mT[0];
        v66[1] = tBillboard[2].mT[1];
        v67[0] = tBillboard[3].mT[0];
        v67[1] = tBillboard[3].mT[1];
        v62[0] = tBillboard[0].mT[0];
        v63[0] = tBillboard[0].mT[1];
        v63[1] = tBillboard[0].mT[0];
        if (tBillboard[0].mT[0] < tBillboard[1].mT[0])
            v62[0] = v65[0];
        if (v64[0] > v65[0])
            v63[1] = v65[0];
        if (v64[1] < v65[1])
            v63[0] = v65[1];
        if (v64[1] > v65[1])
            v21 = v65[1];
        if (v62[0] < v66[0])
            v62[0] = v66[0];
        if (v63[1] > v66[0])
            v63[1] = v66[0];
        if (v63[0] < v66[1])
            v63[0] = v66[1];
        if (v21 > v66[1])
            v21 = v66[1];
        if (v62[0] < v67[0])
            v62[0] = v67[0];
        if (v63[1] > v67[0])
            v63[1] = v67[0];
        if (v63[0] < v67[1])
            v63[0] = v67[1];
        if (v21 > v67[1])
            v21 = v67[1];

        mVertexBufferForBillboard[0].mN[0] = 0.0f;
        mVertexBufferForBillboard[0].mN[1] = 0.0f;
        mVertexBufferForBillboard[0].mN[2] = 0.0f;
        mVertexBufferForBillboard[0].mT[0] = v63[1];
        mVertexBufferForBillboard[0].mT[1] = v63[0];

        mVertexBufferForBillboard[1].mN[0] = 0.0f;
        mVertexBufferForBillboard[1].mN[1] = 0.0f;
        mVertexBufferForBillboard[1].mN[2] = 0.0f;
        mVertexBufferForBillboard[1].mT[0] = v63[1];
        mVertexBufferForBillboard[1].mT[1] = v21;

        mVertexBufferForBillboard[2].mN[0] = 0.0f;
        mVertexBufferForBillboard[2].mN[1] = 0.0f;
        mVertexBufferForBillboard[2].mN[2] = 0.0f;
        mVertexBufferForBillboard[2].mT[0] = v62[0];
        mVertexBufferForBillboard[2].mT[1] = v63[0];

        mVertexBufferForBillboard[3].mN[0] = 0.0f;
        mVertexBufferForBillboard[3].mN[1] = 0.0f;
        mVertexBufferForBillboard[3].mN[2] = 0.0f;
        mVertexBufferForBillboard[3].mT[0] = v62[0];
        mVertexBufferForBillboard[3].mT[1] = v21;
    }

    mWeightBuffer = mem::alloc<SKINWEIGHT_FOR_GXD*>(vtxSize);
    if (!mWeightBuffer)
         GORET();
    mem::cpy( mWeightBuffer, tOriginal, vtxSize, &tPos );

    idxSize = 6 * mTrisNum;
    mIndexBuffer = mem::alloc<WORD*>(idxSize);
    if (!mIndexBuffer)
         GORET();
    mem::cpy( mIndexBuffer, tOriginal, idxSize, &tPos );

    f3Size = 12 * mVertexNum;
    mMotionVertex = mem::alloc<float*>(f3Size);
    if (!mMotionVertex)
         GORET();
    mMotionNormal = mem::alloc<float*>(f3Size);
    if (!mMotionNormal)
         GORET();

    fPos = 0;
    for (int i = 0; i < mVertexNum; i++)
    {
        SKINVERTEX_FOR_GXD* vb = &mVertexBuffer[i];
        float* mv = &mMotionVertex[fPos];
        mv[0] = vb->mV[0];
        mv[1] = vb->mV[1];
        mv[2] = vb->mV[2];
        
        float* mn = &mMotionNormal[fPos];
        mn[0] = vb->mN[0];
        mn[1] = vb->mN[1];
        mn[2] = vb->mN[2];
        fPos += 3;
    }

    if (!mTexture[0].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData))
         GORET();
    if (!mTexture[1].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData))
         GORET();

    if (!f.Read(&mAnimationMapNum, 4))
         GORET();
    if (mAnimationMapNum > 0)
    {
        int animSize = sizeof(TEXTURE_FOR_GXD) * mAnimationMapNum;
        mAnimationMap = mem::alloc<TEXTURE_FOR_GXD*>(animSize);
        if(!mAnimationMap)
             GORET();
        for (int i = 0; i < mAnimationMapNum; i++)
        {
            mAnimationMap[i].Init();
        }
        for (int i = 0; i < mAnimationMapNum; i++)
        {
            if (!mAnimationMap[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData))
                 GORET();
        }
    }

    result = TRUE;

RET:

    if ( !result )
        Free();

    mCheckValidState = result;
    mCheckChangeNormalState = 0;

    //printf("vertexNum=%d: uvNum=%d: weightNum=%d: trisNum=%d, anim:%d\n", mVertexNum, mUVNum, mWeightNum, mTrisNum, mAnimationMapNum);
    return result;
    #endif
}

void SKIN_FOR_GXD::GetCenterCoord( float tCoord[3] )
{
    int i;
    if (!mCheckValidState)
        return;

    tCoord[0] = 0.0f;
    tCoord[1] = 0.0f;
    tCoord[2] = 0.0f;
    for (i = 0; i < mVertexNum; i++)
    {
        tCoord[0] = mVertexBuffer[i].mV[0] + tCoord[0];
        tCoord[1] = mVertexBuffer[i].mV[1] + tCoord[1];
        tCoord[2] = mVertexBuffer[i].mV[2] + tCoord[2];
    }
    tCoord[0] = tCoord[0] / mVertexNum;
    tCoord[1] = tCoord[1] / mVertexNum;
    tCoord[2] = tCoord[2] / mVertexNum;
}

void SKIN_FOR_GXD::ReadyForDraw( int tFrame, MOTION_FOR_GXD* tMotion, BOOL tCheckCalculateNormal, float* tScale )
{
    int i;
    D3DXVECTOR3 pOut;

    if (tMotion && tMotion->mCheckValidState)
    {
        D3DXMATRIX* mx = &tMotion->mKeyMatrix[tFrame * tMotion->mBoneNum];
        if (tCheckCalculateNormal)
        {
            for (i = 0; i < mVertexNum; i++)
            {
                SKIN_FOR_GXD* s = this;
                SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
                SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
                float* mv = &s->mMotionVertex[i * 3];
                float* mn = &s->mMotionNormal[i * 3];

                #if 1
                D3DXVECTOR3 bi0, bi1, bi2, bi3;

                bi0 = D3DXVECTOR3(0, 0, 0);
                bi1 = D3DXVECTOR3(0, 0, 0);
                bi2 = D3DXVECTOR3(0, 0, 0);
                bi3 = D3DXVECTOR3(0, 0, 0);
                D3DXVec3TransformCoord(&bi0, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
                D3DXVec3TransformCoord(&bi1, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[1]]);
                if (w->mBlendValue[2] > 0.0f)
                    D3DXVec3TransformCoord(&bi2, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[2]]);
                if (w->mBlendValue[3] > 0.0f)
                    D3DXVec3TransformCoord(&bi3, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[3]]);
                v->mV[0] = bi0.x * w->mBlendValue[0]
                    + bi1.x * w->mBlendValue[1]
                    + bi2.x * w->mBlendValue[2]
                    + bi3.x * w->mBlendValue[3];
                v->mV[1] = bi0.y * w->mBlendValue[0]
                    + bi1.y * w->mBlendValue[1]
                    + bi2.y * w->mBlendValue[2]
                    + bi3.y * w->mBlendValue[3];
                v->mV[2] = bi0.z * w->mBlendValue[0]
                    + bi1.z * w->mBlendValue[1]
                    + bi2.z * w->mBlendValue[2]
                    + bi3.z * w->mBlendValue[3];

                bi0 = D3DXVECTOR3(0, 0, 0);
                bi1 = D3DXVECTOR3(0, 0, 0);
                bi2 = D3DXVECTOR3(0, 0, 0);
                bi3 = D3DXVECTOR3(0, 0, 0);
                D3DXVec3TransformNormal(&bi0, (D3DXVECTOR3*)mn, & mx[w->mBoneIndex[0]]);
                D3DXVec3TransformNormal(&bi1, (D3DXVECTOR3*)mn, & mx[w->mBoneIndex[1]]);
                if (w->mBlendValue[2] > 0.0f)
                    D3DXVec3TransformNormal(&bi2, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[2]]);
                if (w->mBlendValue[3] > 0.0f)
                    D3DXVec3TransformNormal(&bi3, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[3]]);                
                v->mN[0] = bi0.x * w->mBlendValue[0]
                    + bi1.x * w->mBlendValue[1]
                    + bi2.x * w->mBlendValue[2]
                    + bi3.x * w->mBlendValue[3];
                v->mN[1] = bi0.y * w->mBlendValue[0]
                    + bi1.y * w->mBlendValue[1]
                    + bi2.y * w->mBlendValue[2]
                    + bi3.y * w->mBlendValue[3];
                v->mN[2] = bi0.z * w->mBlendValue[0]
                    + bi1.z * w->mBlendValue[1]
                    + bi2.z * w->mBlendValue[2]
                    + bi3.z * w->mBlendValue[3];


                #else

                D3DXVec3TransformCoord(&pOut, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
                v->mV[0] = pOut.x;
                v->mV[1] = pOut.y;
                v->mV[2] = pOut.z;

                D3DXVec3TransformNormal(&pOut, (D3DXVECTOR3*)mn, &mx[w->mBoneIndex[0]]);
                v->mN[0] = pOut.x;
                v->mN[1] = pOut.y;
                v->mN[2] = pOut.z;
                D3DXVec3Normalize((D3DXVECTOR3*)v->mN, (CONST D3DXVECTOR3*)v->mN);
                
                #endif

                mCheckChangeNormalState = 1;
            }
        }
        else
        {
            for (i = 0; i < mVertexNum; i++)
            {

                SKIN_FOR_GXD* s = this;
                SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
                SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
                float* mv = &s->mMotionVertex[i * 3];
                float* mn = &s->mMotionNormal[i * 3];

                #if 1
                D3DXVECTOR3 bi0, bi1, bi2, bi3;

                bi0 = D3DXVECTOR3(0, 0, 0);
                bi1 = D3DXVECTOR3(0, 0, 0);
                bi2 = D3DXVECTOR3(0, 0, 0);
                bi3 = D3DXVECTOR3(0, 0, 0);
                D3DXVec3TransformCoord(&bi0, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
                D3DXVec3TransformCoord(&bi1, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[1]]);
                if (w->mBlendValue[2] > 0.0f)
                    D3DXVec3TransformCoord(&bi2, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[2]]);
                if (w->mBlendValue[3] > 0.0f)
                    D3DXVec3TransformCoord(&bi3, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[3]]);
                v->mV[0] = bi0.x * w->mBlendValue[0]
                    + bi1.x * w->mBlendValue[1]
                    + bi2.x * w->mBlendValue[2]
                    + bi3.x * w->mBlendValue[3];
                v->mV[1] = bi0.y * w->mBlendValue[0]
                    + bi1.y * w->mBlendValue[1]
                    + bi2.y * w->mBlendValue[2]
                    + bi3.y * w->mBlendValue[3];
                v->mV[2] = bi0.z * w->mBlendValue[0]
                    + bi1.z * w->mBlendValue[1]
                    + bi2.z * w->mBlendValue[2]
                    + bi3.z * w->mBlendValue[3];
                #else

                D3DXVec3TransformCoord(&pOut, (D3DXVECTOR3*)mv, &mx[w->mBoneIndex[0]]);
                v->mV[0] = pOut.x;
                v->mV[1] = pOut.y;
                v->mV[2] = pOut.z;

                #endif

                if (mCheckChangeNormalState)
                {
                    mCheckChangeNormalState = 0;
                    memcpy(v->mN, mn, 12);
                }
            }
        }
    }
    else
    {
        for (i = 0; i < mVertexNum; i++)
        {
            SKINVERTEX_FOR_GXD* v = &mVertexBuffer[i];
            memcpy(v->mV, &mMotionVertex[i * 3], 12);
            memcpy(v->mN, &mMotionNormal[i * 3], 12);
        }
    }
}

void SKIN_FOR_GXD::ReadyForDraw2( int tFrame, MOTION_FOR_GXD* tMotion, BOOL tCheckCalculateNormal, float* tScale )
{
    //int i;
    //D3DXVECTOR3 pOut;
    //if (tMotion && tMotion->mCheckValidState)
    //{
    //    int v11;
    //    D3DXMATRIX* v12;
    //    D3DXMATRIX pM;
    //    
    //    int v14;
    //    int v15;
    //    int v16;
    //    mScaleValue.x = tScale[0];
    //    mScaleValue.y = tScale[1];
    //    mScaleValue.z = tScale[2];
    //    if (
    //        (
    //            mScaleValue.x <= 0.9998999834060669f || mScaleValue.x >= 1.000100016593933f || 
    //            mScaleValue.y <= 0.9998999834060669f || mScaleValue.y >= 1.000100016593933f || 
    //            mScaleValue.z <= 0.9998999834060669f || mScaleValue.z >= 1.000100016593933f
    //         ) && 
    //            tMotion->mCheckValidState && !mScaleKeyMatrix
    //        )
    //    {
    //        mScaleKeyMatrix = mem::alloc<D3DXMATRIX*>( tMotion->mBoneNum * sizeof(D3DXMATRIX) );
    //    }
    //    v12 = &tMotion->mKeyMatrix[tMotion->mBoneNum * tFrame];
    //    if (mScaleKeyMatrix)
    //    {
    //        D3DXMatrixScaling(&pM, mScaleValue.x, mScaleValue.y, mScaleValue.z);
    //        for (i = 0; i < tMotion->mBoneNum; i++)
    //        {
    //            D3DXMatrixMultiply(&v12[i], &v12[i], &pM);
    //            memcpy( &mScaleKeyMatrix[i], &v12[i], sizeof(mScaleKeyMatrix[i]) );
    //        }
    //        v12 = mScaleKeyMatrix;
    //    }
    //    if (mEffect.mCheckBillboard)
    //        memcpy(&mBillboardMatrix, &v12[mWeightBuffer->mBoneIndex[0]], sizeof(mBillboardMatrix));
    //    if (tCheckCalculateNormal)
    //    {
    //        for (i = 0; i < mVertexNum; i++)
    //        {
    //            v11 = mWeightBuffer[i].mBoneIndex[0];
    //            v15 = mWeightBuffer[i].mBoneIndex[1];
    //            v16 = mWeightBuffer[i].mBoneIndex[2];
    //            v14 = mWeightBuffer[i].mBoneIndex[3];
    //            D3DXVec3TransformCoord( (float*)&pM, (D3DXVECTOR3*)&mMotionVertex[3 * i], &v12[v11] );
    //            mVertexBuffer[i].mV[0] = pOut.x;
    //            mVertexBuffer[i].mV[1] = pOut.y;
    //            mVertexBuffer[i].mV[2] = pOut.z;
    //            mCheckChangeNormalState = 1;
    //            D3DXVec3TransformNormal(&pOut, &mMotionNormal[3 * i], &v12[v11]);
    //            mVertexBuffer[i].mN[0] = pOut.x;
    //            mVertexBuffer[i].mN[1] = pOut.y;
    //            mVertexBuffer[i].mN[2] = pOut.z;
    //            D3DXVec3Normalize(mVertexBuffer[i].mN, mVertexBuffer[i].mN);                
    //        }
    //    }
    //    else
    //    {
    //        for (i = 0; i < mVertexNum; i++)
    //        {
    //            v11 = mWeightBuffer[i].mBoneIndex[0];
    //            v15 = mWeightBuffer[i].mBoneIndex[1];
    //            v16 = mWeightBuffer[i].mBoneIndex[2];
    //            v14 = mWeightBuffer[i].mBoneIndex[3];
    //            D3DXVec3TransformCoord(&pOut, &mMotionVertex[3 * i], &v12[v11]);
    //            mVertexBuffer[i].mV[0] = pOut.x;
    //            mVertexBuffer[i].mV[1] = pOut.y;
    //            mVertexBuffer[i].mV[2] = pOut.z;
    //            if (mCheckChangeNormalState)
    //            {
    //                mCheckChangeNormalState = 0;
    //                memcpy(mVertexBuffer[i].mN, &mMotionNormal[3 * i], sizeof(mVertexBuffer[i].mN));
    //            }
    //        }
    //    }
    //}
    //else
    //{
    //    for (i = 0; i < mVertexNum; i++)
    //    {
    //        memcpy(&mVertexBuffer[i], &mMotionVertex[3 * i], 12);
    //        memcpy(mVertexBuffer[i].mN, &mMotionNormal[3 * i], sizeof(mVertexBuffer[i].mN));
    //    }
    //}
}

void SKIN_FOR_GXD::Draw( int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, BOOL tCheckShadow, WORLD_FOR_GXD* tWorld, BOOL tCheckCalculateNormal )
{
    #if 0

    CVOID_ARG8( SKIN_FOR_GXD, Draw, 0x0069BA00, This, 
        int, tFrame, 
        float, tPostTimeForEffect, 
        TEXTURE_FOR_GXD *, tTexture, 
        BOOL, tCheckDrawCameraSpecularEffect, 
        MOTION_FOR_GXD *, tMotion, 
        BOOL, tCheckShadow, 
        WORLD_FOR_GXD *, tWorld, 
        BOOL, tCheckCalculateNormal
        );
    
    #else

    //int f3Pos;
    float v72;
    float v73;
    int bSpecular;
    int bAlphaBlend;
    D3DXVECTOR3* v84;
    float v85;
    float v86;
    float spEffect;
    //D3DXVECTOR4 pPlane;
    D3DXVECTOR3 pOut;
    D3DXVECTOR3 v103;
    D3DXVECTOR3 v104;
    D3DXVECTOR3 v105;
    float v106;
    int tmpLight;
    D3DXVECTOR3 v109;
    D3DXMATRIX pMatrix;
    int bAlphaTest;
    D3DXVECTOR3 v112;
    int tmpSpecular;
    float rColor[4];
    IDirect3DTexture9* pTexture = NULL;
    int i;

    if (!mCheckValidState)
        return;

    v106 = mGXD->GetTotalElapsedSeconds() + tPostTimeForEffect;
    tmpLight = 1;
    tmpSpecular = 0;
    bAlphaTest = 0;
    if (tCheckShadow)
    {
        //if (!mEffect.mCheckBillboard)
        //{
            //if (tMotion && tMotion->mCheckValidState)
            //{
            //    mx = &tMotion->mKeyMatrix[tFrame * tMotion->mBoneNum];
            //    f3Pos = 0;
            //    for (i = 0; i < mVertexNum; i++)
            //    {
            //        SKIN_FOR_GXD* s = This;
            //        SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
            //        SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
            //        float* mv = &s->mMotionVertex[f3Pos];
            //        D3DXVECTOR3 bi0, bi1, bi2, bi3;
            //
            //        bi0 = D3DXVECTOR3(0, 0, 0);
            //        bi1 = D3DXVECTOR3(0, 0, 0);
            //        bi2 = D3DXVECTOR3(0, 0, 0);
            //        bi3 = D3DXVECTOR3(0, 0, 0);
            //
            //        D3DXVec3TransformCoord(&bi0, mv, &mx[w->mBoneIndex[0]]);
            //        D3DXVec3TransformCoord(&bi1, mv, &mx[w->mBoneIndex[1]]);
            //
            //        if (w->mBlendValue[2] > 0.0f)
            //            D3DXVec3TransformCoord(&bi2, mv, &mx[w->mBoneIndex[2]]);
            //
            //        if (w->mBlendValue[3] > 0.0f)
            //            D3DXVec3TransformCoord(&bi3, mv, &mx[w->mBoneIndex[3]]);
            //
            //        float bv0 = w->mBlendValue[0];
            //        float bv1 = w->mBlendValue[1];
            //        float bv2 = w->mBlendValue[2];
            //        float bv3 = w->mBlendValue[3];
            //        pOut.x = bi0.x * bv0 + bi1.x * bv1 + bi2.x * bv2 + bi3.x * bv3;
            //        pOut.y = bi0.y * bv0 + bi1.y * bv1 + bi2.y * bv2 + bi3.y * bv3;
            //        pOut.z = bi0.z * bv0 + bi1.z * bv1 + bi2.z * bv2 + bi3.z * bv3;
            //
            //        v->mV[0] = pOut.x;
            //        v->mV[1] = pOut.y;
            //        v->mV[2] = pOut.z;
            //        f3Pos += 3;
            //    }
            //}
            //else
            //{
            //    f3Pos = 0;
            //    for (i = 0; i < mVertexNum; i++)
            //    {
            //        SKINVERTEX_FOR_GXD* v = &mVertexBuffer[i];
            //        float* mv = &mMotionVertex[f3Pos];
            //        v->mV[0] = mv[0];
            //        v->mV[1] = mv[1];
            //        v->mV[2] = mv[2];
            //        f3Pos += 3;
            //    }
            //}

            //SKIN_FOR_GXD::GetCenterCoord(This, &pOut.x);
            //D3DXVec3TransformCoord(&pOut, &pOut, &mGXD->mWorldMatrix);
            //v109.x = mGXD->mLight.Direction.x + pOut.x;
            //v109.y = mGXD->mLight.Direction.y + pOut.y;
            //v109.z = pOut.z + mGXD->mLight.Direction.z;
            //v103 = v109;
            //if (WORLD_FOR_GXD::FindRayInWorld(tWorld, *&tWorld, &pOut.x, &v103.x, &v115, &v104, 0))
            //{
            //    v25 = tWorld->mWorldTris;
            //    v26 = fabs(v25[v115].mPlaneInfo[1]);
            //    v27 = &v25[v115];
            //    if (v26 >= fabs(v27->mPlaneInfo[0]) && v26 >= fabs(v27->mPlaneInfo[2]) && v27->mPlaneInfo[1] >= 0.0)
            //    {
            //        v28 = v27->mPlaneInfo[1];
            //        v29 = v27->mPlaneInfo[3] * -1.0;
            //        pPlane.x = v27->mPlaneInfo[0];
            //        v30 = v27->mPlaneInfo[2];
            //        pPlane.y = v28;
            //        pPlane.w = v29 - 0.1;
            //        pPlane.z = v30;
            //        pLight[0] = mGXD->mLight.Direction.x * -1.0;
            //        pLight[3] = 0.0;
            //        pLight[1] = mGXD->mLight.Direction.y * -1.0;
            //        pLight[2] = mGXD->mLight.Direction.z * -1.0;
            //        D3DXMatrixShadow(&v110, pLight, &pPlane);
            //        D3DXMatrixMultiply(pLight, &mGXD->mWorldMatrix, &v110);
            //        qmemcpy(&v110, pLight, sizeof(v110));
            //        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &v110);
            //        ((*mGXD->mGraphicDevice)->DrawIndexedPrimitiveUP)(mGXD->mGraphicDevice, 4, 0, mVertexNum, mTrisNum, mIndexBuffer, 101, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
            //        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
            //    }
            //}
        //}
        return;
    }

    //if (tMotion && tMotion->mCheckValidState)
    //{
    //    mx = &tMotion->mKeyMatrix[tFrame * tMotion->mBoneNum];
    //    if (tCheckCalculateNormal)
    //    {
    //        f3Pos = 0;
    //        for (i = 0; i < mVertexNum; i++)
    //        {
    //            SKIN_FOR_GXD* s = This;
    //            SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
    //            SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
    //            float* mv = &s->mMotionVertex[f3Pos];
    //            float* mn = &s->mMotionNormal[f3Pos];
    //            D3DXVECTOR3 bi0, bi1, bi2, bi3;
    //
    //            bi0 = D3DXVECTOR3(0, 0, 0);
    //            bi1 = D3DXVECTOR3(0, 0, 0);
    //            bi2 = D3DXVECTOR3(0, 0, 0);
    //            bi3 = D3DXVECTOR3(0, 0, 0);
    //
    //            D3DXVec3TransformCoord(&bi0, mv, &mx[w->mBoneIndex[0]]);
    //            D3DXVec3TransformCoord(&bi1, mv, &mx[w->mBoneIndex[1]]);
    //
    //            if (w->mBlendValue[2] > 0.0f)
    //                D3DXVec3TransformCoord(&bi2, mv, &mx[w->mBoneIndex[2]]);
    //
    //            if (w->mBlendValue[3] > 0.0f)
    //                D3DXVec3TransformCoord(&bi3, mv, &mx[w->mBoneIndex[3]]);
    //
    //            float bv0 = w->mBlendValue[0];
    //            float bv1 = w->mBlendValue[1];
    //            float bv2 = w->mBlendValue[2];
    //            float bv3 = w->mBlendValue[3];
    //            pOut.x = bi0.x * bv0 + bi1.x * bv1 + bi2.x * bv2 + bi3.x * bv3;
    //            pOut.y = bi0.y * bv0 + bi1.y * bv1 + bi2.y * bv2 + bi3.y * bv3;
    //            pOut.z = bi0.z * bv0 + bi1.z * bv1 + bi2.z * bv2 + bi3.z * bv3;
    //
    //            v->mV[0] = pOut.x;
    //            v->mV[1] = pOut.y;
    //            v->mV[2] = pOut.z;
    //
    //
    //            bi0 = D3DXVECTOR3(0, 0, 0);
    //            bi1 = D3DXVECTOR3(0, 0, 0);
    //            bi2 = D3DXVECTOR3(0, 0, 0);
    //            bi3 = D3DXVECTOR3(0, 0, 0);
    //
    //            D3DXVec3TransformCoord(&bi0, mn, &mx[w->mBoneIndex[0]]);
    //            D3DXVec3TransformCoord(&bi1, mn, &mx[w->mBoneIndex[1]]);
    //
    //            if (w->mBlendValue[2] > 0.0f)
    //                D3DXVec3TransformCoord(&bi2, mn, &mx[w->mBoneIndex[2]]);
    //
    //            if (w->mBlendValue[3] > 0.0f)
    //                D3DXVec3TransformCoord(&bi3, mn, &mx[w->mBoneIndex[3]]);
    //
    //
    //            v->mN[0] = pOut.x;
    //            v->mN[1] = pOut.y;
    //            v->mN[2] = pOut.z;
    //            D3DXVec3Normalize(v->mN, v->mN);
    //            mCheckChangeNormalState = 1;
    //
    //            f3Pos += 3;
    //        }
    //    }
    //    else if (mVertexNum > 0)
    //    {
    //        f3Pos = 0;
    //        for (i = 0; i < mVertexNum; i++)
    //        {
    //            SKIN_FOR_GXD* s = This;
    //            SKINWEIGHT_FOR_GXD* w = &s->mWeightBuffer[i];
    //            SKINVERTEX_FOR_GXD* v = &s->mVertexBuffer[i];
    //            float* mv = &s->mMotionVertex[f3Pos];
    //            float* mn = &s->mMotionNormal[f3Pos];
    //            D3DXVECTOR3 bi0, bi1, bi2, bi3;
    //
    //            bi0 = D3DXVECTOR3(0, 0, 0);
    //            bi1 = D3DXVECTOR3(0, 0, 0);
    //            bi2 = D3DXVECTOR3(0, 0, 0);
    //            bi3 = D3DXVECTOR3(0, 0, 0);
    //
    //            D3DXVec3TransformCoord(&bi0, mv, &mx[w->mBoneIndex[0]]);
    //            D3DXVec3TransformCoord(&bi1, mv, &mx[w->mBoneIndex[1]]);
    //
    //            if (w->mBlendValue[2] > 0.0f)
    //                D3DXVec3TransformCoord(&bi2, mv, &mx[w->mBoneIndex[2]]);
    //
    //            if (w->mBlendValue[3] > 0.0f)
    //                D3DXVec3TransformCoord(&bi3, mv, &mx[w->mBoneIndex[3]]);
    //
    //            float bv0 = w->mBlendValue[0];
    //            float bv1 = w->mBlendValue[1];
    //            float bv2 = w->mBlendValue[2];
    //            float bv3 = w->mBlendValue[3];
    //            pOut.x = bi0.x * bv0 + bi1.x * bv1 + bi2.x * bv2 + bi3.x * bv3;
    //            pOut.y = bi0.y * bv0 + bi1.y * bv1 + bi2.y * bv2 + bi3.y * bv3;
    //            pOut.z = bi0.z * bv0 + bi1.z * bv1 + bi2.z * bv2 + bi3.z * bv3;
    //
    //            if (mCheckChangeNormalState)
    //            {
    //                mCheckChangeNormalState = 0;
    //                v->mN[0] = mn[0];
    //                v->mN[1] = mn[1];
    //                v->mN[2] = mn[2];
    //            }
    //
    //            f3Pos += 3;
    //        }
    //    }
    //}
    //else
    //{
    //    f3Pos = 0;
    //    for (i = 0; i < mVertexNum; i++)
    //    {
    //        SKINVERTEX_FOR_GXD* v = &mVertexBuffer[i];
    //        float* mv = &mMotionVertex[f3Pos];
    //        float* mn = &mMotionNormal[f3Pos];
    //
    //        v->mV[0] = mv[0];
    //        v->mV[1] = mv[1];
    //        v->mV[2] = mv[2];
    //        v->mN[0] = mn[0];
    //        v->mN[1] = mn[1];
    //        v->mN[2] = mn[2];
    //        f3Pos += 3;
    //    }
    //}

    if ( mEffect.mCheckRadiation )
    {
        float rspd = v106 * mEffect.mRadiationSpeed;
        for(i = 0; i < 4; i++)
        {
            float low = mEffect.mRadiationLowLimit[i];
            float high = mEffect.mRadiationHighLimit[i];
            float res = high - low;
            if (res <= 0.0f)
            {
                rColor[i] = low;
            }
            else
            {
                v72 = rspd / res;
                int rd = (int)v72;
                v73 = res * (v72 - rd);
                if (rd % 2)
                    rColor[i] = high - v73;
                else
                    rColor[i] = v73 + low;
            }
        } 
        tmpLight = 0;
        mGXD->SetAmbientLight(2, D3DXCOLOR(rColor));
    }
    if ( mEffect.mCheckLightBright && tmpLight )
    {
        tmpLight = 0;
        mGXD->SetAmbientLight(1, D3DXCOLOR());
    }
    if ( !tCheckDrawCameraSpecularEffect || !mEffect.mCheckCameraSpecularEffect || mTexture[1].mTexture )
    {
        bSpecular = tmpSpecular;
    }
    else
    {
        spEffect = 0.0f;
        if ( mEffect.mCameraSpecularEffectSort == 1 )
        {
            spEffect = 1.0f;
        }
        else if ( mEffect.mCameraSpecularEffectSort == 2 )
        {
            GetCenterCoord(&pOut.x);
            D3DXVec3TransformCoord(&pOut, &pOut, &mGXD->mWorldMatrix);
            pOut = mGXD->mCameraEye - pOut;
            D3DXVec3Normalize(&pOut, &pOut);
            spEffect =
                mGXD->mLight.Direction.x * -1.0f * pOut.x +
                mGXD->mLight.Direction.y * -1.0f * pOut.y +
                mGXD->mLight.Direction.z * -1.0f * pOut.z
                ;
        }
        else
        {
            bSpecular = tmpSpecular;
        }
        if ( spEffect > 0.0f )
        {
            bSpecular = 1;
            tmpSpecular = 1;
            mGXD->SetPresentMaterialForSpecular(mEffect.mCameraSpecularEffectMaterialValue, mEffect.mCameraSpecularEffectMaterialPower);
            mGXD->SetCameraSpecularEffect(mEffect.mCameraSpecularEffectLightAddValue, spEffect);
        }
    }

    const DWORD alphaRef = 128;

    if ( tTexture && tTexture->mTexture )
    {
        if ( tTexture->mAlphaModeCase == 1 )
        {
            bAlphaTest = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, alphaRef);
        }
        else if ( tTexture->mAlphaModeCase == 2 )
        {
            bAlphaBlend = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        }
        else
        {
            bAlphaBlend = 0;
        }
        mGXD->mGraphicDevice->SetTexture( 0, tTexture->mTexture );
    }
    else
    {
        if ( mEffect.mCheckTextureAnimation && mAnimationMap->mTexture )
        {
            bAlphaBlend = 1;
            bSpecular = tmpSpecular;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            mGXD->mGraphicDevice->SetTexture(0, mAnimationMap[int(v106 * mEffect.mTextureAnimationSpeed) % mAnimationMapNum].mTexture);
        }
        else
        {
            pTexture = mTexture[0].mTexture;
            if (pTexture)
            {
                if (mTexture[0].mAlphaModeCase == 1)
                {
                    bAlphaTest = 1;
                    mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
                    mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, alphaRef);
                }
                else if (mTexture[0].mAlphaModeCase == 2)
                {
                    bAlphaBlend = 1;
                    mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                    mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                }
                else
                {
                    bAlphaBlend = 0;
                }
            }
            else
            {
                bAlphaBlend = 0;
            }
            mGXD->mGraphicDevice->SetTexture(0, pTexture);
        }
    }

    if ( mEffect.mCheckUVScroll1 )
    {
        mGXD->mGraphicDevice->SetTextureStageState( 0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
        D3DXMatrixIdentity( &pMatrix );
        switch ( mEffect.mUVScrollSort1 )
        {
        case 1:
            pMatrix._31 = v106 * mEffect.mUVScrollSpeed1;
            pMatrix._32 = 0.0f;
            break;
        case 2:
            pMatrix._31 = 0.0f;
            pMatrix._32 = v106 * mEffect.mUVScrollSpeed1;
            break;
        case 3:
            pMatrix._31 = v106 * mEffect.mUVScrollSpeed1;
            pMatrix._32 = pMatrix._31;
            break;
        case 4:
            pMatrix._31 = v106 * mEffect.mUVScrollSpeed1;
            pMatrix._32 = pMatrix._31 * -1.0f;
            break;
        }
        mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
    }

    if ( mEffect.mCheckBillboard )
    {
        if ( tmpLight )
        {
            tmpLight = 0;
            mGXD->SetAmbientLight(1, D3DXCOLOR());
        }
        D3DXMatrixIdentity(&pMatrix);
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &pMatrix);
        GetCenterCoord(&pOut.x);
        D3DXVec3TransformCoord(&pOut, &pOut, &mGXD->mWorldMatrix);
        v84 = mGXD->mBillboardVertexInfoForAll;
        if (mEffect.mBillboardSort != 1)
            v84 = mGXD->mBillboardVertexInfoForY;
        v85 = (mSize.mBoxMax[0] - mSize.mBoxMin[0]) * 0.5f;
        v86 = (mSize.mBoxMax[1] - mSize.mBoxMin[1]) * 0.5f;
        mVertexBufferForBillboard[0].mV[0] = pOut.x - v85 * v84->x - v86 * v84[1].x;
        mVertexBufferForBillboard[0].mV[1] = pOut.y - v85 * v84->y - v86 * v84[1].y;
        mVertexBufferForBillboard[0].mV[2] = pOut.z - v85 * v84->z - v86 * v84[1].z;
        mVertexBufferForBillboard[1].mV[0] = pOut.x - v85 * v84->x + v86 * v84[1].x;
        mVertexBufferForBillboard[1].mV[1] = pOut.y - v85 * v84->y + v86 * v84[1].y;
        mVertexBufferForBillboard[1].mV[2] = pOut.z - v85 * v84->z + v86 * v84[1].z;
        mVertexBufferForBillboard[2].mV[0] = v85 * v84->x + pOut.x - v86 * v84[1].x;
        mVertexBufferForBillboard[2].mV[1] = v85 * v84->y + pOut.y - v86 * v84[1].y;
        mVertexBufferForBillboard[2].mV[2] = v85 * v84->z + pOut.z - v86 * v84[1].z;
        mVertexBufferForBillboard[3].mV[0] = v86 * v84[1].x + v85 * v84->x + pOut.x;
        mVertexBufferForBillboard[3].mV[1] = v85 * v84->y + v86 * v84[1].y + pOut.y;
        mVertexBufferForBillboard[3].mV[2] = v85 * v84->z + v86 * v84[1].z + pOut.z;
        mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, mVertexBufferForBillboard, sizeof(SKINVERTEX_FOR_GXD));
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
    }
    else
    {
        mGXD->mGraphicDevice->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, mVertexNum, mTrisNum, mIndexBuffer, D3DFMT_INDEX16, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
    }

    if ( mEffect.mCheckUVScroll1 )
    {
        D3DXMatrixIdentity(&pMatrix);
        mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
        mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    }

    if ( mTexture[1].mTexture )
    {
        if ( tCheckDrawCameraSpecularEffect && mEffect.mCheckCameraSpecularEffect )
        {
            spEffect = 0.0f;
            if (mEffect.mCameraSpecularEffectSort == 1)
            {
                spEffect = 1.0f;
            }
            else if (mEffect.mCameraSpecularEffectSort == 2)
            {
                GetCenterCoord(&pOut.x);
                D3DXVec3TransformCoord(&pOut, &pOut, &mGXD->mWorldMatrix);
                pOut = mGXD->mCameraEye - pOut;
                D3DXVec3Normalize(&pOut, &pOut);
                spEffect =
                    mGXD->mLight.Direction.x * -1.0f * pOut.x +
                    mGXD->mLight.Direction.y * -1.0f * pOut.y +
                    mGXD->mLight.Direction.z * -1.0f * pOut.z
                    ;
            }
            if ( spEffect > 0.0f )
            {
                bSpecular = 1;
                mGXD->SetPresentMaterialForSpecular(mEffect.mCameraSpecularEffectMaterialValue, mEffect.mCameraSpecularEffectMaterialPower);
                mGXD->SetCameraSpecularEffect(mEffect.mCameraSpecularEffectLightAddValue, spEffect);
            }
        }
        if ( mTexture[1].mAlphaModeCase == 1 )
        {
            if ( !bAlphaTest )
            {
                bAlphaTest = 1;
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, alphaRef);
            }
        }
        else if ( mTexture[1].mAlphaModeCase == 2 && !bAlphaBlend )
        {
            bAlphaBlend = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        }
        mGXD->mGraphicDevice->SetTexture(0, mTexture[1].mTexture);
        if ( mEffect.mCheckUVScroll2 )
        {
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 2);
            D3DXMatrixIdentity(&pMatrix);
            switch ( mEffect.mUVScrollSort2 )
            {
            case 1:
                pMatrix._31 = v106 * mEffect.mUVScrollSpeed2;
                pMatrix._32 = 0.0f;
            case 2:
                pMatrix._31 = 0.0f;
                pMatrix._32 = v106 * mEffect.mUVScrollSpeed2;
                break;
            case 3:
                pMatrix._31 = v106 * mEffect.mUVScrollSpeed2;
                pMatrix._32 = pMatrix._31;
                break;
            case 4:
                pMatrix._31 = v106 * mEffect.mUVScrollSpeed2;
                pMatrix._32 = pMatrix._31 * -1.0f;
                break;
            }
            mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
        }
        if ( mEffect.mCheckBillboard )
        {
            if ( tmpLight )
            {
                tmpLight = 0;
                mGXD->SetAmbientLight(1, D3DXCOLOR());
            }
            D3DXMatrixIdentity(&pMatrix);
            mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &pMatrix);
            mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, mVertexBufferForBillboard, sizeof(SKINVERTEX_FOR_GXD));
            mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
        }
        else
        {
            mGXD->mGraphicDevice->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, mVertexNum, mTrisNum, mIndexBuffer, D3DFMT_INDEX16, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
        }
        if ( mEffect.mCheckUVScroll2 )
        {
            D3DXMatrixIdentity(&pMatrix);
            mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
        }
    }
    if ( bAlphaBlend )
    {
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    if ( bAlphaTest )
    {
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 0);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    }
    if ( bSpecular )
    {
        mGXD->SetDefaultMaterial();
        mGXD->OffCameraSpecularEffect();
    }

    if ( !tmpLight )
        mGXD->OffAmbientLight();
    #endif
}

void SKIN_FOR_GXD::Draw2( int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, MOTION_FOR_GXD* tMotion, BOOL tCheckShadow, WORLD_FOR_GXD* tWorld, BOOL tCheckCalculateNormal )
{
    D3DMATERIAL9 mat;
    int v22;
    D3DXVECTOR3 pOut;
    D3DXVECTOR3* v24;
    int v25;
    TEXTURE_FOR_GXD* pTexture;
    float v27;
    float v28;
    int v29;
    float tEffectTime;
    int v31;
    int i;
    float espd;
    float v34;
    float v35;
    float v36;
    float rColor[4];
    D3DXMATRIX pMatrix; 

    if (!mCheckValidState)
        return;

    tEffectTime = mGXD->GetTotalElapsedSeconds() + tPostTimeForEffect;
    v31 = 1;
    v22 = 0;
    v29 = 0;
    v25 = 0;
    if ( mEffect.mCheckRadiation )
    {
        espd = tEffectTime * mEffect.mRadiationSpeed;
        for (i = 0; i < 4; i++)
        {
            v34 = mEffect.mRadiationHighLimit[i] - mEffect.mRadiationLowLimit[i];
            if (v34 <= 0.0f)
            {
                rColor[i] = mEffect.mRadiationLowLimit[i];
            }
            else
            {
                v35 = espd / v34;
                v36 = (v35 - v35) * v34;
                if ((int)v35 % 2)
                    rColor[i] = mEffect.mRadiationHighLimit[i] - v36;
                else
                    rColor[i] = mEffect.mRadiationLowLimit[i] + v36;
            }
        }
        v31 = 0;
        mGXD->SetAmbientLight(2, D3DXCOLOR(rColor));
    }
    //mGXD->SetShader(0);
    if ( mEffect.mCheckLightBright && v31 )
    {
        v31 = 0;
        mGXD->SetAmbientLight(1, D3DXCOLOR());
    }
    if ( tTexture && tTexture->mTexture )
    {
        if (tTexture->mAlphaModeCase == 1)
        {
            v22 = 1;
            mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
            mGXD->SetRenderState(D3DRS_ALPHAREF, 128);
        }
        else if (tTexture->mAlphaModeCase == 2)
        {
            v29 = 1;
            mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
            mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        }
        mGXD->SetTexture(0, tTexture->mTexture);
    }
    else if ( mEffect.mCheckTextureAnimation && mAnimationMap->mTexture )
    {
        v29 = 1;
        mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
        mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        mGXD->SetTexture(0, mAnimationMap[int(tEffectTime * mEffect.mTextureAnimationSpeed) % mAnimationMapNum].mTexture);
    }
    else if ( mTexture[0].mTexture )
    {
        if (mTexture[0].mAlphaModeCase && mTexture[0].mAlphaModeCase != 1)
        {
            if (mTexture[0].mAlphaModeCase == 2)
            {
                v29 = 1;
                mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
                mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
            }
            else if (mTexture[0].mAlphaModeCase == 3)
            {
                v25 = 1;
                memset(&mat, 0, sizeof(mat));
                mat.Ambient.r = 1.0f;
                mat.Diffuse.r = 1.0f;
                mat.Ambient.g = 1.0f;
                mat.Diffuse.g = 1.0f;
                mat.Ambient.b = 1.0f;
                mat.Diffuse.b = 1.0f;
                mat.Ambient.a = 1.0f;
                mat.Diffuse.a = 1.0f;
                mGXD->SetMaterial(&mat);
                mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
                mGXD->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
                mGXD->SetTextureStageState(0, D3DTSS_COLOROP, 13);
                mGXD->SetTextureStageState(0, D3DTSS_COLORARG2, 3);
                mGXD->SetTextureStageState(0, D3DTSS_ALPHAARG1, 0);
                mGXD->SetTextureStageState(0, D3DTSS_ALPHAARG2, 0);
                mGXD->SetTextureStageState(1, D3DTSS_COLOROP, 4);
                mGXD->SetTextureStageState(1, D3DTSS_COLORARG1, 1);
                mGXD->SetTextureStageState(1, D3DTSS_COLORARG2, 0);
                mGXD->SetTextureStageState(1, D3DTSS_ALPHAOP, 2);
                mGXD->SetTextureStageState(1, D3DTSS_ALPHAARG1, 1);
                mGXD->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 0);
            }
        }
        else
        {
            v22 = 1;
            mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
            mGXD->SetRenderState(D3DRS_ALPHAREF, 128);
            mGXD->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
        }
        mGXD->SetTexture(0, mTexture[0].mTexture);
    }
    else
    {
        mGXD->SetTexture(0, 0);
    }
    if ( mEffect.mCheckUVScroll1 )
    {
        mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
        D3DXMatrixIdentity(&pMatrix);
        switch ( mEffect.mUVScrollSort1 )
        {
        case 1:
            pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed1;
            pMatrix._32 = 0.0f;
            break;
        case 2:
            pMatrix._31 = 0.0f;
            pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed1;
            break;
        case 3:
            pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed1;
            pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed1;
            break;
        case 4:
            pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed1;
            pMatrix._32 = tEffectTime * -1.0f * mEffect.mUVScrollSpeed1;
            break;
        }
        mGXD->SetTransform( D3DTS_TEXTURE0, &pMatrix );
    }
    if ( mEffect.mCheckBillboard )
    {
        if (v31)
        {
            v31 = 0;
            mGXD->SetAmbientLight(1, D3DXCOLOR());
        }
        D3DXMatrixIdentity(&pMatrix);
        mGXD->SetTransform(D3DTS_WORLD, &pMatrix);
        GetCenterCoord((float*)&pOut);
        D3DXVec3TransformCoord(&pOut, &pOut, &mGXD->mWorldMatrix);
        if (mEffect.mBillboardSort == 1)
            v24 = mGXD->mBillboardVertexInfoForAll;
        else
            v24 = mGXD->mBillboardVertexInfoForY;
        v27 = (mSize.mBoxMax[0] - mSize.mBoxMin[0]) * 0.5f;
        v28 = (mSize.mBoxMax[1] - mSize.mBoxMin[1]) * 0.5f;

        mVertexBufferForBillboard[0].mV[0] = pOut.x - v24[0].x * v27 - v24[1].x * v28;
        mVertexBufferForBillboard[0].mV[1] = pOut.y - v24[0].y * v27 - v24[1].y * v28;
        mVertexBufferForBillboard[0].mV[2] = pOut.z - v24[0].z * v27 - v24[1].z * v28;
        mVertexBufferForBillboard[1].mV[0] = pOut.x - v24->x * v27 + v24[1].x * v28;
        mVertexBufferForBillboard[1].mV[1] = pOut.y - v24[0].y * v27 + v24[1].y * v28;
        mVertexBufferForBillboard[1].mV[2] = pOut.z - v24[0].z * v27 + v24[1].z * v28;
        mVertexBufferForBillboard[2].mV[0] = v24[0].x * v27 + pOut.x - v24[1].x * v28;
        mVertexBufferForBillboard[2].mV[1] = v24[0].y * v27 + pOut.y - v24[1].y * v28;
        mVertexBufferForBillboard[2].mV[2] = v24[0].z * v27 + pOut.z - v24[1].z * v28;
        mVertexBufferForBillboard[3].mV[0] = v24[0].x * v27 + pOut.x + v24[1].x * v28;
        mVertexBufferForBillboard[3].mV[1] = v24[0].y * v27 + pOut.y + v24[1].y * v28;
        mVertexBufferForBillboard[3].mV[2] = v24[0].z * v27 + pOut.z + v24[1].z * v28;
        mGXD->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, mVertexBufferForBillboard, sizeof(SKINVERTEX_FOR_GXD));
        mGXD->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
    }
    else
    {
        mGXD->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, mVertexNum, mTrisNum, mIndexBuffer, D3DFMT_INDEX16, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
    }

    if ( mEffect.mCheckUVScroll1 )
    {
        D3DXMatrixIdentity(&pMatrix);
        mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
        mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
    }
    pTexture = 0;
    if (mTexture[1].mCheckValidState)
        pTexture = &mTexture[1];
    if (pTexture)
    {
        if (pTexture->mAlphaModeCase == 1)
        {
            if (!v22)
            {
                v22 = 1;
                mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, 1);
                mGXD->SetRenderState(D3DRS_ALPHAREF, 128);
            }
        }
        else if (pTexture->mAlphaModeCase == 2 && !v29)
        {
            v29 = 1;
            mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 0);
            mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 1);
        }
        if (pTexture)
            mGXD->SetTexture(0, pTexture->mTexture);
        else
            mGXD->SetTexture(0, 0);
        if (mEffect.mCheckUVScroll2)
        {
            mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 2);
            D3DXMatrixIdentity(&pMatrix);
            switch (mEffect.mUVScrollSort2)
            {
            case 1:
                pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed2;
                pMatrix._32 = 0.0f;
                break;
            case 2:
                pMatrix._31 = 0.0f;
                pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed2;
                break;
            case 3:
                pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed2;
                pMatrix._32 = tEffectTime * mEffect.mUVScrollSpeed2;
                break;
            case 4:
                pMatrix._31 = tEffectTime * mEffect.mUVScrollSpeed2;
                pMatrix._32 = tEffectTime * -1.0f * mEffect.mUVScrollSpeed2;
                break;
            }
            mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
        }
        if (mEffect.mCheckBillboard)
        {
            if (v31)
            {
                v31 = 0;
                mGXD->SetAmbientLight(1, D3DXCOLOR());
            }
            mGXD->SetTransform(D3DTS_WORLD, &pMatrix);
            mGXD->DrawPrimitiveUP(5, 2, mVertexBufferForBillboard, sizeof(SKINVERTEX_FOR_GXD));
            mGXD->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
        }
        else
        {
            mGXD->DrawIndexedPrimitiveUP(4, 0, mVertexNum, mTrisNum, mIndexBuffer, D3DFMT_INDEX16, mVertexBuffer, sizeof(SKINVERTEX_FOR_GXD));
        }
        if (mEffect.mCheckUVScroll2)
        {
            D3DXMatrixIdentity(&pMatrix);
            mGXD->SetTransform(D3DTS_TEXTURE0, &pMatrix);
            mGXD->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
        }
    }

    if (v29)
    {
        mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
        mGXD->SetRenderState(D3DRS_ZWRITEENABLE, 1);
    }
    if (v22)
    {
        mGXD->SetRenderState(D3DRS_ALPHAREF, 0);
        mGXD->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
    }
    if (v25 == 1)
    {
        mGXD->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
        mGXD->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
    }
    if (!v31)
        mGXD->SetDefaultLight();
}
