#include "H01_Platform.h"
#include <Core/Memory.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }


MESH_FOR_GXD::MESH_FOR_GXD( void )
{
    Init();
}

MESH_FOR_GXD::~MESH_FOR_GXD( void )
{
    Free();
}

void MESH_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mVertex = 0;
    mNormal = 0;
    mUV = 0;
    mTris = 0;
    mSize = 0;
    mVertexBuffer = 0;
    mIndexBuffer = 0;
    mTexture[0].Init();
    mTexture[1].Init();
    mTextureAnimation = 0;
}

void MESH_FOR_GXD::Free( void )
{
	mCheckValidState = 0;
    mFrameNum = 0;
    mem::release(&mVertex );
    mem::release(&mNormal );
    mem::release(&mUV );
    mem::release(&mTris );
    mem::release(&mSize );
    SAFE_RELEASE( mVertexBuffer );
    SAFE_RELEASE( mIndexBuffer );
    mTexture[0].Free();
    mTexture[1].Free();
    if (mTextureAnimation)
    {
        for (int i = 0; i < mTextureAnimationNum; i++)
        {
            mTextureAnimation[i].Free();
        }
        mem::release(&mTextureAnimation);
    }
}

#include <Core/FileScope.h>

BOOL MESH_FOR_GXD::Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = FALSE;
    DWORD tReadBytes;
    DWORD tOriginalSize;
    DWORD tCompressSize;
    MemoryScope tOriginal, tCompress;
    int meshSize;
    int pos = 0;
    void* vertexData;
    int mesVertexSize;
    void* trisData;
    int trisSize;
    
    if ( mCheckValidState )
        return FALSE;

    FileScope f(hFile);

    if (!f.opened)
        return FALSE;
    
    if ( !f.Read( &mCheckValidState, 4))
        return FALSE;
    
    if( !mCheckValidState )
        return TRUE;

    mCheckValidState = FALSE;
    
    if ( !f.Read(  &tOriginalSize, 4))
        return FALSE;
    if ( !f.Read( &tCompressSize, 4) )
        return FALSE;

    if( !tCompress.alloc(tCompressSize) || !tOriginal.alloc(tOriginalSize) )
        GORET();

    if ( !f.Read( tCompress, tCompressSize))
        GORET();

    if( !mGXD->Decompress( tCompressSize, tCompress, tOriginalSize, tOriginal ) )
        GORET();

    mem::cpy( &mEffect, tOriginal, sizeof(mEffect), &pos );
    mem::cpy( &mFrameNum, tOriginal, sizeof(mFrameNum), &pos );
    mem::cpy( &mVertexNum, tOriginal, sizeof(mVertexNum), &pos );
    mem::cpy( &mUVNum, tOriginal, sizeof(mUVNum), &pos );
    mem::cpy( &mTrisNum, tOriginal, sizeof(mTrisNum), &pos );

    meshSize = mFrameNum * sizeof(MESHSIZE_FOR_GXD);
    mSize = mem::alloc<MESHSIZE_FOR_GXD*>( meshSize );
    if( !mSize )
        GORET();
    mem::cpy( mSize, tOriginal, meshSize, &pos );
    
    mesVertexSize = sizeof(MESHVERTEX_FOR_GXD) * mVertexNum * mFrameNum;
    if( FAILED( mGXD->mGraphicDevice->CreateVertexBuffer( mesVertexSize, D3DUSAGE_WRITEONLY, 274, D3DPOOL_MANAGED, &mVertexBuffer, 0 ) ) )
        GORET();
    if( FAILED( mVertexBuffer->Lock( 0, 0, &vertexData, 0 ) ) )
        GORET();
    mem::cpy( vertexData, tOriginal, mesVertexSize, &pos );
    if ( mVertexNum == 4 && mUVNum == 4 && mTrisNum == 2 )
    {
        MESHVERTEX_FOR_GXD tmp[4];
        memcpy( tmp, vertexData, sizeof(tmp) );
        float v56 = tmp[0].mT[0];
        float v57 = tmp[0].mT[1];
        float v26 = tmp[0].mT[1];
        float v58 = tmp[1].mT[0];
        float v59 = tmp[1].mT[1];
        float v60 = tmp[2].mT[0];
        float v61 = tmp[2].mT[1];
        float v62 = tmp[3].mT[0];
        float v63 = tmp[3].mT[1];
        float v54 = tmp[0].mT[0];
        float v53 = tmp[0].mT[1];
        float v52 = tmp[0].mT[0];
        if (tmp[0].mT[0] < tmp[1].mT[0])
            v54 = tmp[1].mT[0];
        if (v56 > v58)
            v52 = v58;
        if (v57 < v59)
            v53 = v59;
        if (v57 > v59)
            v26 = v59;
        if (v54 < v60)
            v54 = v60;
        if (v52 > v60)
            v52 = v60;
        if (v53 < v61)
            v53 = v61;
        if (v26 > v61)
            v26 = v61;
        if (v54 < v62)
            v54 = v62;
        if (v52 > v62)
            v52 = v62;
        if (v53 < v63)
            v53 = v63;
        if (v26 > v63)
            v26 = v63;
        mVertexBufferForBillboard[0].mT[0] = v52;
        mVertexBufferForBillboard[0].mT[1] = v53;
        mVertexBufferForBillboard[0].mN[0] = 0.0f;
        mVertexBufferForBillboard[0].mN[1] = 0.0f;
        mVertexBufferForBillboard[0].mN[2] = 0.0f;
        mVertexBufferForBillboard[1].mT[0] = v52;
        mVertexBufferForBillboard[1].mT[1] = v26;
        mVertexBufferForBillboard[1].mN[0] = 0.0f;
        mVertexBufferForBillboard[1].mN[1] = 0.0f;
        mVertexBufferForBillboard[1].mN[2] = 0.0f;
        mVertexBufferForBillboard[2].mT[0] = v54;
        mVertexBufferForBillboard[2].mT[1] = v53;
        mVertexBufferForBillboard[2].mN[0] = 0.0f;
        mVertexBufferForBillboard[2].mN[1] = 0.0f;
        mVertexBufferForBillboard[2].mN[2] = 0.0f;
        mVertexBufferForBillboard[3].mT[0] = v54;
        mVertexBufferForBillboard[3].mT[1] = v26;
        mVertexBufferForBillboard[3].mN[0] = 0.0f;
        mVertexBufferForBillboard[3].mN[1] = 0.0f;
        mVertexBufferForBillboard[3].mN[2] = 0.0f;
    }
    if( FAILED( mVertexBuffer->Unlock() ) )
        GORET();
    
    trisSize = 6 * mTrisNum;
    if( FAILED( mGXD->mGraphicDevice->CreateIndexBuffer( trisSize, D3DUSAGE_WRITEONLY, D3DFMT_INDEX16, D3DPOOL_MANAGED, &mIndexBuffer, 0 ) ) )
        GORET();

    if( FAILED( mIndexBuffer->Lock( 0, 0, &trisData, 0 ) ) )
        GORET();
    mem::cpy( trisData, tOriginal, trisSize, &pos );
    if( FAILED( mIndexBuffer->Unlock() ) )
        GORET();

    if ( !mTexture[0].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData ) )
        GORET();
    if ( !mTexture[1].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData ) )
        GORET();
    
    if ( !f.Read( &mTextureAnimationNum, 4))
        GORET();
    if ( mTextureAnimationNum > 0 )
    {
        mTextureAnimation = mem::alloc<TEXTURE_FOR_GXD*>( sizeof(TEXTURE_FOR_GXD) * mTextureAnimationNum );
        if (!mTextureAnimation)
            GORET();
        for ( int i = 0; i < mTextureAnimationNum; i++ )
        {
            mTextureAnimation[i].Init();
        }
        for ( int i = 0; i < mTextureAnimationNum; i++ )
        {
            if( !mTextureAnimation[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData ) )
                GORET();
        }
    }

    result = TRUE;


RET:

    mCheckValidState = result;
    if (!result)
        Free();

    return result;
}

void MESH_FOR_GXD::Draw( int tFrame, float tPostTimeForEffect, TEXTURE_FOR_GXD* tTexture, BOOL tCheckDrawCameraSpecularEffect, BYTE tBlendValue )
{
    int i;
    int iFrame = tFrame;
    int tAmbientLight = 1;
    int tIsSpecular = 0;
    int tIsAlpha = 0;
    int zIsWrite = 0;
    int tIsBlend = 0;
    float tTimeEffect;
    float tLightAdd;
    float tESpd;
    float rgba[4];

    D3DXVECTOR3 pOut, pV;
    D3DXMATRIX pMatrix;
    float v28, v29;
    D3DXVECTOR3* v30;

    if ( !mCheckValidState )
        return;
    
    tTimeEffect = mGXD->GetTotalElapsedSeconds() + tPostTimeForEffect;
    if ( mEffect.mCheckRadiation )
    {
        tESpd = tTimeEffect * mEffect.mRadiationSpeed;
        for( i = 0; i < 4; i++ )
        {
            float low = mEffect.mRadiationLowLimit[i];
            float high = mEffect.mRadiationHighLimit[i];
            float v10 = high - low;
            if ( v10 <= 0.0f )
            {
                rgba[i] = low;
            }
            else
            {
                float v11 = tESpd / v10;
                int v52 = (int)v11;
                float v12 = v10 * (v11 - v52);
                if ( v52 % 2 )
                    rgba[i] = high - v12;
                else
                    rgba[i] = v12 + low;
            }
        }
        tAmbientLight = 0;
        mGXD->SetAmbientLight(2, D3DXCOLOR(rgba));
    }
    if ( mEffect.mCheckLightBright && tAmbientLight )
    {
        tAmbientLight = 0;
        mGXD->SetAmbientLight(1, D3DXCOLOR());
    }

    if ( tCheckDrawCameraSpecularEffect && mEffect.mCheckCameraSpecularEffect && !mTexture[1].mTexture )
    {
        if ( mEffect.mCameraSpecularEffectSort == 1 || mEffect.mCameraSpecularEffectSort == 2 )
        {
            if ( mEffect.mCameraSpecularEffectSort == 1 )
            {
                tLightAdd = 1.0f;
            }
            else
            {
                D3DXVec3TransformCoord( &pOut, (D3DXVECTOR3*)mSize[tFrame].mCenter, &mGXD->mWorldMatrix );
                pV.x = mGXD->mCameraEye.x - pOut.x;
                pV.y = mGXD->mCameraEye.y - pOut.y;
                pV.z = mGXD->mCameraEye.z - pOut.z;
                D3DXVec3Normalize(&pOut, &pV);
                pV.x = mGXD->mLight.Direction.x * -1.0f;
                pV.y = mGXD->mLight.Direction.y * -1.0f;
                pV.z = mGXD->mLight.Direction.z * -1.0f;
                //tLightAdd = pV.z * pOut.z + pV.y * pOut.y + pV.x * pOut.x;
                tLightAdd = D3DXVec3Dot(&pV, &pOut);
            }
            if ( tLightAdd > 0.0f )
            {
                tIsSpecular = 1;
                mGXD->SetPresentMaterialForSpecular(mEffect.mCameraSpecularEffectMaterialValue, mEffect.mCameraSpecularEffectMaterialPower);
                mGXD->SetCameraSpecularEffect(mEffect.mCameraSpecularEffectLightAddValue, tLightAdd);
            }
        }
    }

    if ( tTexture && tTexture->mTexture )
    {
        if ( tTexture->mAlphaModeCase == 1 )
        {
            tIsAlpha = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 128);
            if ( tBlendValue )
            {
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, tBlendValue << 24);
                mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_BUMPENVMAT11);
                mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTSS_COLORARG2);
            }
        }
        else if ( tTexture->mAlphaModeCase == 2 )
        {
            zIsWrite = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        }
        else if ( tBlendValue )
        {
            tIsBlend = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, (-1 - tBlendValue) << 24);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG2);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTSS_COLORARG2);
        }
        mGXD->mGraphicDevice->SetTexture(0, tTexture->mTexture);
    }
    else if ( mEffect.mCheckTextureAnimation && mTextureAnimation->mTexture )
    {
        zIsWrite = 1;
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        mGXD->mGraphicDevice->SetTexture(0, mTextureAnimation[int(tTimeEffect * mEffect.mTextureAnimationSpeed) % mTextureAnimationNum].mTexture);
    }
    else if ( mTexture[0].mTexture )
    {
        if ( mTexture[0].mAlphaModeCase == 1 )
        {
            tIsAlpha = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 128);
            if ( tBlendValue )
            {
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, tBlendValue << 24);
                mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_BUMPENVMAT11);
                mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTSS_COLORARG2);
            }
        }
        else if ( mTexture[0].mAlphaModeCase == 2 )
        {
            zIsWrite = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
        }
        else if ( tBlendValue )
        {
            tIsBlend = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, tBlendValue << 24);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG2);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTSS_COLORARG2);

        }
        mGXD->mGraphicDevice->SetTexture(0, mTexture[0].mTexture);
    }
    else
    {
        mGXD->mGraphicDevice->SetTexture(0, 0);
    }

    if ( mEffect.mCheckUVScroll1 )
    {
        mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
        D3DXMatrixIdentity(&pMatrix);
        switch ( mEffect.mUVScrollSort1 )
        {
        case 1:
            pMatrix._32 = 0.0f;
            pMatrix._31 = tTimeEffect * mEffect.mUVScrollSpeed1;
            break;
        case 2:
            pMatrix._31 = 0.0f;
            pMatrix._32 = tTimeEffect * mEffect.mUVScrollSpeed1;
            break;
        case 3:
            pMatrix._32 = pMatrix._31 = tTimeEffect * mEffect.mUVScrollSpeed1;
            break;
        case 4:
            pMatrix._31 = tTimeEffect * mEffect.mUVScrollSpeed1;
            pMatrix._32 = tTimeEffect * mEffect.mUVScrollSpeed1 * -1.0f;
            break;
        }
        mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
    }

    if ( mEffect.mCheckBillboard )
    {
        if ( tAmbientLight )
        {
            tAmbientLight = 0;
            mGXD->SetAmbientLight(1, D3DXCOLOR());
        }
        D3DXMatrixIdentity(&pMatrix);
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &pMatrix);
        D3DXVec3TransformCoord(&pOut, (D3DXVECTOR3*)mSize[iFrame].mCenter, &mGXD->mWorldMatrix);
        if ( mEffect.mBillboardSort == 1 )
        {
            v28 = mSize[iFrame].mExtent[0];
            v29 = mSize[iFrame].mExtent[0];
            v30 = mGXD->mBillboardVertexInfoForAll;
        }
        else
        {
            /*
            float mAxis[3][3];012 345 678
            float mExtent[3];9 10 11
            float mCenter[3];12 13 14
            float mRadius;15
            */
            v30 = mGXD->mBillboardVertexInfoForY;
            if (fabsf(mSize[iFrame].mAxis[1][0]) >= fabsf(mSize[iFrame].mAxis[0][0]))
            {
                v28 = mSize[iFrame].mExtent[1];
                v29 = mSize[iFrame].mExtent[0];
            }
            else
            {
                v28 = mSize[iFrame].mExtent[0];
                v29 = mSize[iFrame].mExtent[1];
            }
        }
        mVertexBufferForBillboard[0].mV[0] = pOut.x - v28 * v30->x - v29 * v30[1].x;
        mVertexBufferForBillboard[0].mV[1] = pOut.y - v28 * v30->y - v29 * v30[1].y;
        mVertexBufferForBillboard[0].mV[2] = pOut.z - v28 * v30->z - v29 * v30[1].z;
        mVertexBufferForBillboard[1].mV[0] = pOut.x - v28 * v30->x + v29 * v30[1].x;
        mVertexBufferForBillboard[1].mV[1] = pOut.y - v28 * v30->y + v29 * v30[1].y;
        mVertexBufferForBillboard[1].mV[2] = pOut.z - v28 * v30->z + v29 * v30[1].z;
        mVertexBufferForBillboard[2].mV[0] = v28 * v30->x + pOut.x - v29 * v30[1].x;
        mVertexBufferForBillboard[2].mV[1] = v28 * v30->y + pOut.y - v29 * v30[1].y;
        mVertexBufferForBillboard[2].mV[2] = v28 * v30->z + pOut.z - v29 * v30[1].z;
        mVertexBufferForBillboard[3].mV[0] = v29 * v30[1].x + v28 * v30->x + pOut.x;
        mVertexBufferForBillboard[3].mV[1] = v29 * v30[1].y + v28 * v30->y + pOut.y;
        mVertexBufferForBillboard[3].mV[2] = v29 * v30[1].z + v28 * v30->z + pOut.z;
        mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, mVertexBufferForBillboard, sizeof(MESHVERTEX_FOR_GXD));
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
    }
    else
    {
        mGXD->mGraphicDevice->SetStreamSource(0, mVertexBuffer, sizeof(MESHVERTEX_FOR_GXD)* iFrame * mVertexNum, sizeof(MESHVERTEX_FOR_GXD));
        mGXD->mGraphicDevice->SetIndices(mIndexBuffer);
        mGXD->mGraphicDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, mVertexNum, 0, mTrisNum);
    }

    if ( mEffect.mCheckUVScroll1 )
    {
        D3DXMatrixIdentity(&pMatrix);
        mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
        mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    }

    if ( mTexture[1].mTexture )
    {
        if ( tIsBlend )
        {
            tIsBlend = 0;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG1);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        }
        if ( tIsAlpha && tBlendValue )
        {
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG1);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        }
        if ( tCheckDrawCameraSpecularEffect && mEffect.mCheckCameraSpecularEffect )
        {
            if ( mEffect.mCameraSpecularEffectSort == 1 || mEffect.mCameraSpecularEffectSort == 2 )
            {
                if( mEffect.mCameraSpecularEffectSort == 1 )
                {
                    tLightAdd = 1.0f;
                }
                else
                {
                    D3DXVec3TransformCoord(&pOut, (D3DXVECTOR3*)mSize[iFrame].mCenter, &mGXD->mWorldMatrix);
                    pV.x = mGXD->mCameraEye.x - pOut.x;
                    pV.y = mGXD->mCameraEye.y - pOut.y;
                    pV.z = mGXD->mCameraEye.z - pOut.z;
                    D3DXVec3Normalize(&pOut, &pV);
                    pV.x = mGXD->mLight.Direction.x * -1.0f;
                    pV.y = mGXD->mLight.Direction.y * -1.0f;
                    pV.z = mGXD->mLight.Direction.z * -1.0f;
                    //tLightAdd = pV.z * pOut.z + pV.y * pOut.y + pV.x * pOut.x;
                    tLightAdd = D3DXVec3Dot(&pV, &pOut);
                }
                if ( tLightAdd > 0.0f )
                {
                    tIsSpecular = 1;
                    mGXD->SetPresentMaterialForSpecular( mEffect.mCameraSpecularEffectMaterialValue, mEffect.mCameraSpecularEffectMaterialPower );
                    mGXD->SetCameraSpecularEffect( mEffect.mCameraSpecularEffectLightAddValue, tLightAdd );
                }
            }
        }
        if ( mTexture[1].mAlphaModeCase == 1 )
        {
            if ( !tIsAlpha )
            {
                tIsAlpha = 1;
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 128);
            }
            if ( tBlendValue )
            {
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, tBlendValue << 24);
                mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_BUMPENVMAT11);
                mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            }
        }
        else if ( mTexture[1].mAlphaModeCase == 2 )
        {
            if ( !zIsWrite )
            {
                zIsWrite = 1;
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
                mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            }
        }
        else if ( tBlendValue )
        {
            tIsBlend = 1;
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, (-1 - tBlendValue) << 24);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG2);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
        }
        mGXD->mGraphicDevice->SetTexture(0, mTexture[1].mTexture);
        if ( mEffect.mCheckUVScroll2 )
        {
            D3DXMatrixIdentity(&pMatrix);
            switch ( mEffect.mUVScrollSort2 )
            {
            case 1:
                pMatrix._32 = 0.0f;
                pMatrix._31 = tTimeEffect * mEffect.mUVScrollSpeed2;
                break;
            case 2:
                pMatrix._31 = 0.0f;
                pMatrix._32 = tTimeEffect * mEffect.mUVScrollSpeed2;
                break;
            case 3:
                pMatrix._32 = pMatrix._31 = tTimeEffect * mEffect.mUVScrollSpeed2;
                break;
            case 4:
                pMatrix._31 = tTimeEffect * mEffect.mUVScrollSpeed2 * -1.0f;
                pMatrix._32 = tTimeEffect * mEffect.mUVScrollSpeed2;
                break;
            }
            mGXD->mGraphicDevice->SetTransform(D3DTS_TEXTURE0, &pMatrix);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
        }
    }
    
    if ( mEffect.mCheckBillboard )
    {
        if (tAmbientLight)
        {
            tAmbientLight = 0;
            mGXD->SetAmbientLight(1, D3DXCOLOR());
        }
        //if ( pScaleMat && pRotationMat && pTransMat )
        D3DXMatrixIdentity( &pMatrix );
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &pMatrix);
        mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, mVertexBufferForBillboard, sizeof(MESHVERTEX_FOR_GXD));
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);
    }
    else
    {
        mGXD->mGraphicDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, mVertexNum, 0, mTrisNum);
    }
    if ( mEffect.mCheckUVScroll2 )
    {
        D3DXMatrixIdentity( &pMatrix );
        mGXD->mGraphicDevice->SetTransform( D3DTS_TEXTURE0, &pMatrix );
        mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
    }

    if ( tIsBlend )
    {
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_GREATER);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
        mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG1);
        mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    if ( zIsWrite )
    {
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
    }
    if ( tIsAlpha )
    {
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAREF, 0);
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        if ( tBlendValue )
        {
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_TEXTUREFACTOR, -1);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTSS_COLORARG1);
            mGXD->mGraphicDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
            mGXD->mGraphicDevice->SetRenderState(D3DRS_ZWRITEENABLE, TRUE);
        }
    }
    if ( tIsSpecular )
    {
        mGXD->SetDefaultMaterial();
        mGXD->OffCameraSpecularEffect();
    }
    if ( !tAmbientLight )
        mGXD->OffAmbientLight();
}

