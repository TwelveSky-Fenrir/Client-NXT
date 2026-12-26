#include "H01_Platform.h"
#include <Core/Memory.h>

BEGIN_NS

NSAPI SKIN2_FOR_GXD::SKIN2_FOR_GXD( void )
{
    Init();
}

NSAPI SKIN2_FOR_GXD::~SKIN2_FOR_GXD( void )
{
    Free();
}
void NSAPI SKIN2_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mVertexNum = 0;
    mVertexBuffer = 0;
    mTrisNum = 0;
    mIndexBuffer = 0;
    mShadowVertexBuffer = 0;
    mShadowIndexBuffer = 0;
    mShadowEdgeBuffer = 0;
    ZeroMemory(&mDiffuseMap, sizeof(mDiffuseMap));
    ZeroMemory(&mNormalMap, sizeof(mNormalMap));
    ZeroMemory(&mSpecularMap, sizeof(mSpecularMap));
    mAnimationMap = 0;
}

void NSAPI SKIN2_FOR_GXD::Free( void )
{
    mCheckValidState = 0;

    mem::release(&mVertexNum);
    if (mVertexBuffer)
    {
        for (int i = 0; i < mLODStepNum; i++)
        {
            SAFE_RELEASE(mVertexBuffer[i]);
        }
        mem::release(&mVertexBuffer);
    }

    mem::release(&mTrisNum);
    if (mIndexBuffer)
    {
        for (int i = 0; i < mLODStepNum; i++)
        {
            SAFE_RELEASE(mIndexBuffer[i]);
        }
        mem::release(&mIndexBuffer);
    }
    
    if (mShadowVertexBuffer)
    {
        for (int i = 0; i < mLODStepNum; i++)
        {
            mem::release(&mShadowVertexBuffer[i]);
        }
        mem::release(&mShadowVertexBuffer);
    }

    if (mShadowIndexBuffer)
    {
        for (int i = 0; i < mLODStepNum; i++)
        {
            mem::release(&mShadowIndexBuffer[i]);
        }
        mem::release(&mShadowIndexBuffer);
    }
    
    if (mShadowEdgeBuffer)
    {
        for (int i = 0; i < mLODStepNum; i++)
        {
            mem::release(&mShadowEdgeBuffer[i]);
        }
        mem::release(&mShadowEdgeBuffer);
    }

    mDiffuseMap.Free();
    mNormalMap.Free();
    mSpecularMap.Free();

    if (mAnimationMap)
    {
        for (int i = 0; i < mAnimationMapNum; i++)
        {
            mAnimationMap[i].Free();
        }
        mem::release(&mAnimationMap);
    }
}

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

BOOL NSAPI SKIN2_FOR_GXD::Load( HANDLE hFile )
{
    int i;
    BOOL result = 0;
    DWORD tReadBytes;
    int lodSize;
    HRESULT hr;
    int vtxSize;
    int idxSize;
    int shdSize;
    void* vbuffer = NULL;
    void* ibuffer = NULL;

    if( !ReadFile( hFile, &mCheckValidState, 4, &tReadBytes, 0 ) || tReadBytes != 4 )
        return 0;
    if ( !mCheckValidState )
        return 1;
    
    if( !ReadFile( hFile, &mEffect, sizeof(mEffect), &tReadBytes, 0 ) || tReadBytes != sizeof(mEffect) )
        return 0;

    if( !ReadFile( hFile, &mSize, sizeof(mSize), &tReadBytes, 0 ) || tReadBytes != sizeof(mSize) )
        return 0;

    if( !ReadFile( hFile, mVertexBufferForBillboard, sizeof(mVertexBufferForBillboard), &tReadBytes, 0 ) || tReadBytes != sizeof(mVertexBufferForBillboard) )
        return 0;
    
    if( !ReadFile( hFile, &mLODStepNum, sizeof(mLODStepNum), &tReadBytes, 0 ) || tReadBytes != sizeof(mLODStepNum) )
        return 0;
    if (!mLODStepNum)
        return 1;

    lodSize = 4 * mLODStepNum;
    mem::alloc(&mVertexNum, lodSize);
    if (!mVertexNum)
        GORET();

    mem::alloc(&mVertexBuffer, lodSize);
    if (!mVertexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mVertexBuffer[i] = 0;

    mem::alloc(&mTrisNum, lodSize);
    if (!mTrisNum)
        GORET();

    mem::alloc(&mIndexBuffer, lodSize);
    if (!mIndexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mIndexBuffer[i] = 0;

    mem::alloc(&mShadowVertexBuffer, lodSize);
    if (!mShadowVertexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mShadowVertexBuffer[i] = 0;

    mem::alloc(&mShadowIndexBuffer, lodSize);
    if (!mShadowIndexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mShadowIndexBuffer[i] = 0;

    mem::alloc(&mShadowEdgeBuffer, lodSize);
    if (!mShadowEdgeBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mShadowEdgeBuffer[i] = 0;

    for (i = 0; i < mLODStepNum; i++)
    {
        if( !ReadFile( hFile, &mVertexNum[i], sizeof(mVertexNum[i]), &tReadBytes, 0 ) || tReadBytes != sizeof(mVertexNum[i]) )
            GORET();
        vtxSize = sizeof(SKINVERTEX2_FOR_GXD) * mVertexNum[i];

        vbuffer = NULL;
        hr = mGXD->mGraphicDevice->CreateVertexBuffer(vtxSize, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, &mVertexBuffer[i], 0);
        if(FAILED(hr))
            GORET();
        hr = mVertexBuffer[i]->Lock(0, 0, &vbuffer, 0);
        if (FAILED(hr) || vbuffer == NULL || !ReadFile( hFile, vbuffer, vtxSize, &tReadBytes, 0 ) || tReadBytes != vtxSize )
        {
            mVertexBuffer[i]->Unlock();
            GORET();
        }
        mVertexBuffer[i]->Unlock();
        
        if( !ReadFile( hFile, &mTrisNum[i], sizeof(mTrisNum[i]), &tReadBytes, 0 ) || tReadBytes != sizeof(mTrisNum[i]) )
            GORET();

        idxSize = 6 * mTrisNum[i];
        ibuffer = NULL;
        hr = mGXD->mGraphicDevice->CreateIndexBuffer(idxSize, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, &mIndexBuffer[i], 0);
        if (FAILED(hr))
            GORET();
        hr = mIndexBuffer[i]->Lock(0, 0, &ibuffer, 0);
        if (FAILED(hr) || ibuffer == NULL || !ReadFile( hFile, ibuffer, idxSize, &tReadBytes, 0 ) || tReadBytes != idxSize )
        {
            mIndexBuffer[i]->Unlock();
            GORET();
        }
        mIndexBuffer[i]->Unlock();

        shdSize = sizeof(SKINSHADOWVERTEX2_FOR_GXD) * mVertexNum[i];
        mem::alloc(&mShadowVertexBuffer[i], shdSize);
        if (!mShadowVertexBuffer[i])
            GORET();
        if( !ReadFile(hFile, mShadowVertexBuffer[i], shdSize, &tReadBytes, 0) || tReadBytes != shdSize )
            GORET();

        mem::alloc(&mShadowIndexBuffer[i], idxSize);
        if (!mShadowIndexBuffer[i])
            GORET();
        if (!ReadFile(hFile, mShadowIndexBuffer[i], idxSize, &tReadBytes, 0) || tReadBytes != idxSize)
            GORET();

        mem::alloc(&mShadowEdgeBuffer[i], idxSize);
        if (!mShadowEdgeBuffer[i])
            GORET();
        if (!ReadFile(hFile, mShadowEdgeBuffer[i], idxSize, &tReadBytes, 0) || tReadBytes != idxSize)
            GORET();

        #ifndef USE_SHADOW
        mem::release(&mShadowVertexBuffer[i]);
        mShadowVertexBuffer[i] = NULL;

        mem::release(&mShadowIndexBuffer[i]);
        mShadowIndexBuffer[i] = NULL;

        mem::release(&mShadowEdgeBuffer[i]);
        mShadowEdgeBuffer[i] = NULL;
        #endif

    }

    #ifndef USE_SHADOW
    mem::release(&mShadowVertexBuffer);
    mShadowVertexBuffer = NULL;

    mem::release(&mShadowIndexBuffer);
    mShadowIndexBuffer = NULL;

    mem::release(&mShadowEdgeBuffer);
    mShadowEdgeBuffer = NULL;
    #endif
    
    if (!mDiffuseMap.Load( hFile, 1, 1))
        GORET();
    if (!mNormalMap.Load( hFile, 1, 1))
        GORET();

    if (mGXD->mNormalMapOptionValue == 0)
        mNormalMap.Free();

    if (!mSpecularMap.Load( hFile, 1, 1))
        GORET();

    if (mGXD->mNormalMapOptionValue != 2)
        mSpecularMap.Free();

    if ( !ReadFile(hFile, &mAnimationMapNum, 4, &tReadBytes, 0) || tReadBytes != 4 )
        GORET();
    if (mAnimationMapNum > 0)
    {
        mem::alloc(&mAnimationMap, sizeof(TEXTURE_FOR_GXD) * mAnimationMapNum);
        if (!mAnimationMap)
            GORET();

        for (i = 0; i < mAnimationMapNum; i++)
            mAnimationMap[i].Init();

        for (i = 0; i < mAnimationMapNum; i++)
        {
            if (!mAnimationMap[i].Load( hFile, 1, 1))
                GORET();
        }
    }
    result = TRUE;

RET:

    if (!result)
        Free();

    return result;
}

BOOL NSAPI SKIN2_FOR_GXD::Load( BYTE *tBuffer, int *tPos, int xxteaVersion )
{
    int i;
    BOOL result = 0;
    HRESULT hr;
    int vtxSize;
    int idxSize;
    int shdSize;
    void* vbuffer = NULL;
    void* ibuffer = NULL;
    int lodSize;
    
    mem::cpy( &mCheckValidState, tBuffer, sizeof(mCheckValidState), &*tPos );
    if (!mCheckValidState)
    {
        result = 1;
        GORET();
    }

    mem::cpy( &mEffect, tBuffer, sizeof(mEffect), &*tPos );
    mem::cpy (&mSize, tBuffer, sizeof(mSize), &*tPos );
    mem::cpy( mVertexBufferForBillboard, tBuffer, sizeof(mVertexBufferForBillboard), &*tPos );
    
    mem::cpy (&mLODStepNum, tBuffer, sizeof(mLODStepNum), &*tPos );
    if (!mLODStepNum)
    {
        result = 1;
        GORET();
    }

    lodSize = 4 * mLODStepNum;
    mem::alloc(&mVertexNum, lodSize);
    if (!mVertexNum)
        GORET();

    mem::alloc(&mVertexBuffer, lodSize);
    if (!mVertexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mVertexBuffer[i] = 0;

    mem::alloc(&mTrisNum, lodSize);
    if (!mTrisNum)
        GORET();

    mem::alloc(&mIndexBuffer, lodSize);
    if (!mIndexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mIndexBuffer[i] = 0;

    mem::alloc(&mShadowVertexBuffer, lodSize);
    if (!mShadowVertexBuffer)
        GORET();    
    for (i = 0; i < mLODStepNum; i++)
        mShadowVertexBuffer[i] = 0;

    mem::alloc(&mShadowIndexBuffer, lodSize);
    if (!mShadowIndexBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mShadowIndexBuffer[i] = 0;

    mem::alloc(&mShadowEdgeBuffer, lodSize);
    if (!mShadowEdgeBuffer)
        GORET();
    for (i = 0; i < mLODStepNum; i++)
        mShadowEdgeBuffer[i] = 0;

    for (i = 0; i < mLODStepNum; i++)
    {
        mVertexNum[i] = *(int*)&tBuffer[*tPos]; *tPos += 4;
        vtxSize = sizeof(SKINVERTEX2_FOR_GXD) * mVertexNum[i];

        vbuffer = NULL;
        hr = mGXD->mGraphicDevice->CreateVertexBuffer(vtxSize, D3DUSAGE_WRITEONLY, 0, D3DPOOL_MANAGED, &mVertexBuffer[i], 0);
        if(FAILED(hr))
            GORET();
        hr = mVertexBuffer[i]->Lock(0, 0, &vbuffer, 0);
        if (FAILED(hr) || vbuffer == NULL)
            GORET();
        mem::cpy(vbuffer, tBuffer, vtxSize, &*tPos);
        mVertexBuffer[i]->Unlock();

        mem::cpy(&mTrisNum[i], tBuffer, sizeof(mTrisNum[i]), &*tPos);
        idxSize = 6 * mTrisNum[i];

        ibuffer = NULL;
        hr = mGXD->mGraphicDevice->CreateIndexBuffer(idxSize, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, &mIndexBuffer[i], 0);
        if (FAILED(hr))
            GORET();
        hr = mIndexBuffer[i]->Lock(0, 0, &ibuffer, 0);
        if (FAILED(hr) || ibuffer == NULL)
            GORET();
        mem::cpy(ibuffer, tBuffer, idxSize, &*tPos);
        mIndexBuffer[i]->Unlock();

        shdSize = sizeof(SKINSHADOWVERTEX2_FOR_GXD) * mVertexNum[i];
        mem::alloc(&mShadowVertexBuffer[i], shdSize);
        if (!mShadowVertexBuffer[i])
            GORET();
        mem::cpy(mShadowVertexBuffer[i], tBuffer, shdSize, &*tPos);

        mem::alloc(&mShadowIndexBuffer[i], idxSize);
        if (!mShadowIndexBuffer[i])
            GORET();
        mem::cpy(mShadowIndexBuffer[i], tBuffer, idxSize, &*tPos);

        mem::alloc(&mShadowEdgeBuffer[i], idxSize);
        if (!mShadowEdgeBuffer[i])
            GORET();
        mem::cpy(mShadowEdgeBuffer[i], tBuffer, idxSize, &*tPos);

        
        #ifndef USE_SHADOW
        mem::release(&mShadowVertexBuffer[i]);
        mShadowVertexBuffer[i] = NULL;

        mem::release(&mShadowIndexBuffer[i]);
        mShadowIndexBuffer[i] = NULL;

        mem::release(&mShadowEdgeBuffer[i]);
        mShadowEdgeBuffer[i] = NULL;
        #endif

    }

    #ifndef USE_SHADOW
    mem::release(&mShadowVertexBuffer);
    mShadowVertexBuffer = NULL;

    mem::release(&mShadowIndexBuffer);
    mShadowIndexBuffer = NULL;

    mem::release(&mShadowEdgeBuffer);
    mShadowEdgeBuffer = NULL;
    #endif

    if (!mDiffuseMap.Load2(tBuffer, tPos))
        GORET();
    if (!mNormalMap.Load2( tBuffer, tPos))
        GORET();

    if (mGXD->mNormalMapOptionValue == 0)
        mNormalMap.Free();

    if (!mSpecularMap.Load2( tBuffer, tPos))
        GORET();

    if (mGXD->mNormalMapOptionValue != 2)
        mSpecularMap.Free();

    //XXTEA222
    if (xxteaVersion == 2)
    {
        //alberdo
        TEXTURE_FOR_GXD tmp;
        tmp.Init();
        if (!tmp.Load2( tBuffer, tPos))
            GORET();
    }

    mem::cpy(&mAnimationMapNum, tBuffer, sizeof(mAnimationMapNum), &*tPos);
    if (mAnimationMapNum > 0)
    {
        mem::alloc(&mAnimationMap, sizeof(TEXTURE_FOR_GXD) * mAnimationMapNum);
        if (!mAnimationMap)
            GORET();

        for (i = 0; i < mAnimationMapNum; i++)
            mAnimationMap[i].Init();

        for (i = 0; i < mAnimationMapNum; i++)
        {
            if (!mAnimationMap[i].Load2( tBuffer, tPos))
                GORET();
        }
    }
    result = TRUE;

RET:

    if (!result)
        Free();

    return result;
}

void SKIN2_FOR_GXD::Transform( int tTransformSort, float tCoord[3], D3DXMATRIX *tMatrix, float tResult[3] )
{
    if ( tTransformSort == 1 )
    {
        tResult[0] = tCoord[0] * tMatrix->_11 + tCoord[1] * tMatrix->_21 + tCoord[2] * tMatrix->_31 + tMatrix->_41;
        tResult[1] = tCoord[0] * tMatrix->_12 + tCoord[1] * tMatrix->_22 + tCoord[2] * tMatrix->_32 + tMatrix->_42;
        tResult[2] = tCoord[0] * tMatrix->_13 + tCoord[1] * tMatrix->_23 + tCoord[2] * tMatrix->_33 + tMatrix->_43;
    }
    else
    {
        tResult[0] = tCoord[0] * tMatrix->_11 + tCoord[1] * tMatrix->_21 + tCoord[2] * tMatrix->_31;
        tResult[1] = tCoord[0] * tMatrix->_12 + tCoord[1] * tMatrix->_22 + tCoord[2] * tMatrix->_32;
        tResult[2] = tCoord[0] * tMatrix->_13 + tCoord[1] * tMatrix->_23 + tCoord[2] * tMatrix->_33;
    }
}

void NSAPI SKIN2_FOR_GXD::Draw( int tDrawSort, MOTION2_FOR_GXD *tMotion, float tFrame, float tLODRatio, TEXTURE_FOR_GXD* tDiffuseMap, TEXTURE_FOR_GXD *tNormalMap, TEXTURE_FOR_GXD *tSpecularMap )
{
    float v12;
    int tLODStep;
    int pCurTrisNum;
    float pPostEffect;
    D3DXVECTOR3 dir_light = D3DXVECTOR3();
    D3DCOLORVALUE amb_light = {};
    D3DCOLORVALUE dif_light = {};

    //WorldViewProj
    D3DXMATRIX wvp = D3DXMATRIX();


    D3DXVECTOR3 camEye = D3DXVECTOR3();
    D3DXMATRIX worldMatrix = D3DXMATRIX();

    TEXTURE_FOR_GXD* txDiffuse = 0;
    TEXTURE_FOR_GXD* txNormal = 0;
    TEXTURE_FOR_GXD* txSpecular = 0;

    if ( !mCheckValidState )
        return;
    D3DXMATRIX* pMotionMatrix = &tMotion->mKeyMatrix[(int)tFrame * tMotion->mBoneNum];
    int pBoneNum = tMotion->mBoneNum;
    LARGE_INTEGER* li = &mGXD->mHighResolutionTicks;
    QueryPerformanceCounter( li );
    mGXD->mTicksForTime2 = (double)li->QuadPart;
    pPostEffect = float( (mGXD->mTicksForTime2 - mGXD->mTicksForTime1) / mGXD->mTicksForRange );
    if ( tDiffuseMap )
    {
        txNormal = tNormalMap;
        txSpecular = tSpecularMap;
        txDiffuse = tDiffuseMap;
    }
    else
    {
        txDiffuse = &mDiffuseMap;
        txNormal = &mNormalMap;
        txSpecular = &mSpecularMap;
    }
    v12 = 0.01f;
    if ( mEffect.mAnimationMapInfo[0] == 1 )
    {
        txNormal = 0;
        txSpecular = 0;
        txDiffuse = &mAnimationMap[( (mEffect.mAnimationMapInfo[1] * int(pPostEffect * v12)) % mAnimationMapNum )];
    }
    if ( tDrawSort == 1 )
    {
        if ( txDiffuse->mAlphaModeCase == 2 )
            return;
    }
    else if ( txDiffuse->mAlphaModeCase != 2 )
    {
        return;
    }
    if ( tLODRatio >= 1.0f )
    {
        pCurTrisNum = mTrisNum[0];
    }
    else
    {
        pCurTrisNum = (int)(tLODRatio * (mTrisNum[0] - 1)) + 1;
        if ( pCurTrisNum < mTrisNum[mLODStepNum - 1] )
            pCurTrisNum = mTrisNum[mLODStepNum - 1];
    }
    tLODStep = 0;
    for (tLODStep = 0; tLODStep < mLODStepNum && pCurTrisNum < mTrisNum[tLODStep]; tLODStep++ )
        ;
    if ( tLODStep != mLODStepNum )
    {
        switch ( txDiffuse->mAlphaModeCase )
        {
        case 1:
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHATESTENABLE, TRUE );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATER );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAREF, 128 );
            break;
        case 2:
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ZWRITEENABLE, FALSE );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
            break;
        //case 0:
        //    mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
        //    mGXD->mGraphicDevice->SetRenderState( D3DRS_ZWRITEENABLE, FALSE );
        //    mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, TRUE );
        //    break;
        }
        if ( mEffect.mRadiationInfo[0] == 1 )
        {
            float f38 = pPostEffect;
            float f49 = mEffect.mRadiationInfo[1] * f38 * v12;
            float f53[3] = {0,0,0};
            for ( int i = 0; i < 3; i++ )
            {
                float v50 = float(mEffect.mRadiationInfo[i + 6] - mEffect.mRadiationInfo[i + 2]) * v12;
                if ( v50 <= 0.0f )
                {
                    f53[i] = (float)mEffect.mRadiationInfo[i + 2] * v12;
                }
                else
                {
                    float v51 = f49 / v50;
                    float v52 = (v51 - v51) * v50;
                    if ( (int)v51 % 2 )
                        f53[i] = (float)mEffect.mRadiationInfo[i + 6] * v12 - v52;
                    else
                        f53[i] = (float)mEffect.mRadiationInfo[i + 2] * v12 + v52;
                }
            }
            amb_light.r = f53[0];
            amb_light.g = f53[1];
            amb_light.b = f53[2];
            dif_light.r = 0.0f;
            dif_light.g = 0.0f;
            dif_light.b = 0.0f;
        }
        else
        {
            if ( mEffect.mBillboardInfo[0] == 1 )
            {
                amb_light.r = mGXD->mLight.Diffuse.r * 0.5f + mGXD->mLight.Ambient.r;
                amb_light.g = mGXD->mLight.Diffuse.g * 0.5f + mGXD->mLight.Ambient.g;
                amb_light.b = mGXD->mLight.Diffuse.b * 0.5f + mGXD->mLight.Ambient.b;
                dif_light.r = 0.0f;
                dif_light.g = 0.0f;
                dif_light.b = 0.0f;
            }
            else
            {
                amb_light.r = mGXD->mLight.Ambient.r;
                amb_light.g = mGXD->mLight.Ambient.g;
                amb_light.b = mGXD->mLight.Ambient.b;
                dif_light.r = mGXD->mLight.Diffuse.r;
                dif_light.g = mGXD->mLight.Diffuse.g;
                dif_light.b = mGXD->mLight.Diffuse.b;
            }
        }
        amb_light.a = 1.0f;
        dif_light.a = 1.0f;
        if ( mEffect.mBillboardInfo[0] == 1 )
        {
            D3DXVECTOR3* f58;
            float f27 = 0.0f, f28 = 0.0f;
            if ( mEffect.mBillboardInfo[1] == 1 )
            {
                f58 = mGXD->mBillboardVertexInfoForAll;
                f27 = mSize.mBoxSize[0] * 0.5f;
                f28 = mSize.mBoxSize[0] * 0.5f;
            }
            else
            {
                f58 = mGXD->mBillboardVertexInfoForY;
                f27 = mSize.mBoxSize[0] * 0.5f;
                f28 = mSize.mBoxSize[1] * 0.5f;
            }
            D3DXMATRIX* f44 = pMotionMatrix;
            float f29 = 0.0f;
            float f30 = 0.0f;
            float f31 = 0.0f;
            for ( int i = 0; i < 4; i++ )
            {
                float f45 = mVertexBufferForBillboard[i].mW[0];
                float f46 = mVertexBufferForBillboard[i].mW[1];
                float f47 = mVertexBufferForBillboard[i].mW[2];
                float f48 = 1.0f - f45 - f46 - f47;
                float f22[3], f23[3], f24[3], f25[3];
                BYTE f39[4];
                memcpy( f39, &mVertexBufferForBillboard[i].mB, sizeof(f39) );
                Transform( 1, mVertexBufferForBillboard[i].mV, &f44[f39[0]], f22 );
                Transform( 1, mVertexBufferForBillboard[i].mV, &f44[f39[1]], f23 );
                Transform( 1, mVertexBufferForBillboard[i].mV, &f44[f39[2]], f24 );
                Transform( 1, mVertexBufferForBillboard[i].mV, &f44[f39[3]], f25 );
                f29 = f22[0] * f45 + f23[0] * f46 + f24[0] * f47 + f25[0] * f48 + f29;
                f30 = f22[1] * f45 + f23[1] * f46 + f24[1] * f47 + f25[1] * f48 + f30;
                f31 = f22[2] * f45 + f23[2] * f46 + f24[2] * f47 + f25[2] * f48 + f31;
            }
            f29 = f29 * 0.25f;
            f30 = f30 * 0.25f;
            f31 = f31 * 0.25f;
            mVertexBufferForBillboard[0].mV[0] = f29 - f58->x * f27 - f58[1].x * f28;
            mVertexBufferForBillboard[0].mV[1] = f30 - f58->y * f27 - f58[1].y * f28;
            mVertexBufferForBillboard[0].mV[2] = f31 - f58->z * f27 - f58[1].z * f28;
            mVertexBufferForBillboard[1].mV[0] = f29 - f58->x * f27 + f58[1].x * f28;
            mVertexBufferForBillboard[1].mV[1] = f30 - f58->y * f27 + f58[1].y * f28;
            mVertexBufferForBillboard[1].mV[2] = f31 - f58->z * f27 + f58[1].z * f28;
            mVertexBufferForBillboard[2].mV[0] = f58->x * f27 + f29 - f58[1].x * f28;
            mVertexBufferForBillboard[2].mV[1] = f58->y * f27 + f30 - f58[1].y * f28;
            mVertexBufferForBillboard[2].mV[2] = f58->z * f27 + f31 - f58[1].z * f28;
            mVertexBufferForBillboard[3].mV[0] = f58->x * f27 + f29 + f58[1].x * f28;
            mVertexBufferForBillboard[3].mV[1] = f58->y * f27 + f30 + f58[1].y * f28;
            mVertexBufferForBillboard[3].mV[2] = f58->z * f27 + f31 + f58[1].z * f28;
            if ( mGXD->mPresentShaderProgramNumber != 1 )
            {
                mGXD->mPresentShaderProgramNumber = 1;
                mGXD->mGraphicDevice->SetVertexShader( mGXD->mAmbient1_VS_Shader );
                mGXD->mGraphicDevice->SetPixelShader( mGXD->mAmbient1_PS_Shader );
            }
            D3DXMatrixMultiply( &wvp, &mGXD->mViewMatrix, &mGXD->mPerspectiveMatrix );
            mGXD->mAmbient1_VS_ConstantTable->SetMatrix( mGXD->mGraphicDevice, mGXD->mAmbient1_VS_WorldViewProjMatrix, &wvp );
            
            #if 0
            D3DXMATRIX pOut;
            D3DXMatrixMultiply(&pOut, &mGXD->mWorldMatrix, &mGXD->mViewMatrix);
            D3DXMatrixMultiply(&pOut, &pOut, &mGXD->mPerspectiveMatrix);
            D3DXMatrixInverse(&pOut, 0, &mGXD->mWorldMatrix);
            D3DXVECTOR3 pV;
            pV.x = mGXD->mLight.Position.x * -1.0f;
            pV.y = mGXD->mLight.Position.y * -1.0f;
            pV.z = mGXD->mLight.Position.z * -1.0f;
            D3DXVec3TransformNormal(&pV, &pV, &pOut);
            D3DXVec3Normalize(&pV, &pV);
            extern D3DXHANDLE mAmbient1_VS_LightDirection;
            mGXD->mAmbient1_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mAmbient1_VS_LightDirection, (const FLOAT*)&pV, 3 );
            #endif
            
            mGXD->mAmbient1_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mAmbient1_VS_LightAmbient, (const FLOAT*)&amb_light, 3 );
            mGXD->mGraphicDevice->SetTexture( mGXD->mAmbient1_PS_Texture0_DESC.RegisterIndex, txDiffuse->mTexture );
            
            #if 0
            extern D3DXHANDLE mAmbient1_VS_Diffuse;
            mGXD->mAmbient1_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mAmbient1_VS_Diffuse, (const FLOAT*)&dif_light, 3 );
            #endif
            
            mGXD->mGraphicDevice->SetVertexDeclaration( mGXD->mDECLForSKIN2 );
            mGXD->mGraphicDevice->DrawPrimitiveUP( D3DPT_TRIANGLESTRIP, 2, (const void*)mVertexBillboardForUse, sizeof(SKINVERTEX2_FOR_GXD) );
            mGXD->mDRAW_POLYGON_NUM += 2;
        }
        else
        {
            int renderType = 1;
            if ( mGXD->mNormalMapOptionValue >= 1 )
            {
                if ( mGXD->mNormalMapOptionValue == 1 )
                {
                    if ( tLODStep )
                    {
                        renderType = 1;
                    }
                    else if ( txNormal && txNormal->mTexture )
                    {
                        renderType = 2;
                    }
                    else
                    {
                        renderType = 1;
                    }
                }
                else if ( tLODStep )
                {
                    renderType = 1;
                }
                else if ( txNormal && txNormal->mTexture || txSpecular && txSpecular->mTexture )
                {
                    if ( !txNormal || !txNormal->mTexture || txSpecular && txSpecular->mTexture )
                        renderType = 3;
                    else
                        renderType = 2;
                }
                else
                {
                    renderType = 1;
                }
            }
            switch ( renderType )
            {
            case 1:
                if ( mGXD->mPresentShaderProgramNumber != 2 )
                {
                    mGXD->mPresentShaderProgramNumber = 2;
                    mGXD->mGraphicDevice->SetVertexShader( mGXD->mAmbient2_VS_Shader );
                    mGXD->mGraphicDevice->SetPixelShader( mGXD->mAmbient2_PS_Shader );
                }
                wvp = mGXD->mWorldMatrix * mGXD->mViewMatrix * mGXD->mPerspectiveMatrix;
                D3DXMatrixInverse( &worldMatrix, 0, &mGXD->mWorldMatrix );
                dir_light.x = mGXD->mLight.Direction.x * -1.0f;
                dir_light.y = mGXD->mLight.Direction.y * -1.0f;
                dir_light.z = mGXD->mLight.Direction.z * -1.0f;
                D3DXVec3TransformNormal( &dir_light, &dir_light, &worldMatrix );
                D3DXVec3Normalize( &dir_light, &dir_light );
                mGXD->mAmbient2_VS_ConstantTable->SetMatrixArray( mGXD->mGraphicDevice, mGXD->mAmbient2_VS_KeyMatrix, pMotionMatrix, pBoneNum );
                mGXD->mAmbient2_VS_ConstantTable->SetMatrix( mGXD->mGraphicDevice, mGXD->mAmbient2_VS_WorldViewProjMatrix, &wvp );
                mGXD->mAmbient2_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mAmbient2_VS_LightDirection, (const FLOAT*)&dir_light, 3 );
                mGXD->mAmbient2_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mAmbient2_VS_LightAmbient, (const FLOAT*)&amb_light, 3 );
                mGXD->mAmbient2_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mAmbient2_VS_LightDiffuse, (const FLOAT*)&dif_light, 3 );
                mGXD->mGraphicDevice->SetTexture( mGXD->mAmbient2_PS_Texture0_DESC.RegisterIndex, txDiffuse->mTexture );
                break;
            case 2:
                if ( mGXD->mPresentShaderProgramNumber != 3 )
                {
                    mGXD->mPresentShaderProgramNumber = 3;
                    mGXD->mGraphicDevice->SetVertexShader( mGXD->mNormal1_VS_Shader );
                    mGXD->mGraphicDevice->SetPixelShader( mGXD->mNormal1_PS_Shader );
                }

                wvp = mGXD->mWorldMatrix * mGXD->mViewMatrix * mGXD->mPerspectiveMatrix;
                D3DXMatrixInverse( &worldMatrix, 0, &mGXD->mWorldMatrix );
                dir_light.x = mGXD->mLight.Direction.x * -1.0f;
                dir_light.y = mGXD->mLight.Direction.y * -1.0f;
                dir_light.z = mGXD->mLight.Direction.z * -1.0f;
                D3DXVec3TransformNormal( &dir_light, &dir_light, &worldMatrix );
                D3DXVec3Normalize( &dir_light, &dir_light );

                mGXD->mNormal1_VS_ConstantTable->SetMatrixArray( mGXD->mGraphicDevice, mGXD->mNormal1_VS_KeyMatrix, pMotionMatrix, pBoneNum );
                mGXD->mNormal1_VS_ConstantTable->SetMatrix( mGXD->mGraphicDevice, mGXD->mNormal1_VS_WorldViewProjMatrix, &wvp );
                mGXD->mNormal1_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal1_VS_LightDirection, (const FLOAT*)&dir_light, 3 );
                mGXD->mGraphicDevice->SetTexture( mGXD->mNormal1_PS_Texture0_DESC.RegisterIndex, txDiffuse->mTexture );
                mGXD->mGraphicDevice->SetTexture( mGXD->mNormal1_PS_Texture1_DESC.RegisterIndex, txNormal->mTexture );
                mGXD->mNormal1_PS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal1_PS_LightAmbient, (const FLOAT*)&amb_light, 3 );
                mGXD->mNormal1_PS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal1_PS_LightDiffuse, (const FLOAT*)&dif_light, 3 );
                break;
            case 3:
                if ( mGXD->mPresentShaderProgramNumber != 4 )
                {
                    mGXD->mPresentShaderProgramNumber = 4;
                    mGXD->mGraphicDevice->SetVertexShader( mGXD->mNormal2_VS_Shader );
                    mGXD->mGraphicDevice->SetPixelShader( mGXD->mNormal2_PS_Shader );
                }
                wvp = mGXD->mWorldMatrix * mGXD->mViewMatrix * mGXD->mPerspectiveMatrix;
                D3DXMatrixInverse( &worldMatrix, 0, &mGXD->mWorldMatrix );
                dir_light.x = mGXD->mLight.Direction.x * -1.0f;
                dir_light.y = mGXD->mLight.Direction.y * -1.0f;
                dir_light.z = mGXD->mLight.Direction.z * -1.0f;
                D3DXVec3TransformNormal( (D3DXVECTOR3*)&dir_light, (D3DXVECTOR3*)&dir_light, &worldMatrix );
                D3DXVec3Normalize( &dir_light, &dir_light );
                camEye = mGXD->mCameraEye;
                D3DXVec3TransformCoord( (D3DXVECTOR3*)&camEye, (const D3DXVECTOR3*)&camEye, &worldMatrix );

                mGXD->mNormal2_VS_ConstantTable->SetMatrixArray( mGXD->mGraphicDevice, mGXD->mNormal2_VS_KeyMatrix, pMotionMatrix, pBoneNum );
                mGXD->mNormal2_VS_ConstantTable->SetMatrix( mGXD->mGraphicDevice, mGXD->mNormal2_VS_WorldViewProjMatrix, &wvp );
                mGXD->mNormal2_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal2_VS_LightDirection, (const FLOAT*)&dir_light, 3 );
                mGXD->mNormal2_VS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal2_VS_CameraEye, (const FLOAT*)&camEye, 3 );
                mGXD->mGraphicDevice->SetTexture( mGXD->mNormal2_PS_Texture0_DESC.RegisterIndex, txDiffuse->mTexture );
                mGXD->mGraphicDevice->SetTexture( mGXD->mNormal2_PS_Texture1_DESC.RegisterIndex, txNormal->mTexture );
                mGXD->mGraphicDevice->SetTexture( mGXD->mNormal2_PS_Texture2_DESC.RegisterIndex, txSpecular->mTexture );
                mGXD->mNormal2_PS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal2_PS_LightAmbient, (const FLOAT*)&amb_light, 3 );
                mGXD->mNormal2_PS_ConstantTable->SetFloatArray( mGXD->mGraphicDevice, mGXD->mNormal2_PS_LightDiffuse, (const FLOAT*)&dif_light, 3 );
                break;
            //case 4:
            //default:
            //    break;
            }
            mGXD->mGraphicDevice->SetStreamSource( 0, mVertexBuffer[tLODStep], 0, sizeof(SKINVERTEX2_FOR_GXD) );
            mGXD->mGraphicDevice->SetIndices( mIndexBuffer[tLODStep] );
            mGXD->mGraphicDevice->SetVertexDeclaration( mGXD->mDECLForSKIN2 );
            mGXD->mGraphicDevice->DrawIndexedPrimitive( D3DPT_TRIANGLELIST, 0, 0, mVertexNum[tLODStep], 0, mTrisNum[tLODStep] );
            mGXD->mDRAW_POLYGON_NUM += mTrisNum[tLODStep];
        }
        if ( txDiffuse->mAlphaModeCase == 1 )
        {
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAREF, 0 );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_ALWAYS );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHATESTENABLE, FALSE );
        }
        else if ( txDiffuse->mAlphaModeCase == 2 )
        {
            mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_ZERO );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_ONE );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHABLENDENABLE, FALSE );
            mGXD->mGraphicDevice->SetRenderState( D3DRS_ZWRITEENABLE, TRUE );
        }
    }
}


END_NS