#include "H01_Platform.h"
#include <Core/FileScope.h>

#define GORET() { goto RET; }
SKY_FOR_GXD::SKY_FOR_GXD( void )
{
    Init();
}

SKY_FOR_GXD::~SKY_FOR_GXD( void )
{
    Free();
}

void SKY_FOR_GXD::Init( void )
{
    int i;

    mCheckValidState = 0;

    for (i = 0; i < ARRAYSIZE(mTextureForSkyBox); i++)
    {
        mTextureForSkyBox[i].Init();
    }

    for( i = 0; i < ARRAYSIZE(mTextureForLensFlare); i++ )
    {
        mTextureForLensFlare[i].Init();
    }
    mLensFlareShapeRatio = 1.0f;
    mPostFarPlane = 0.0f;
    mLensFlareVertexBuffer[0].mV[1] = 1.0f;
    mLensFlareVertexBuffer[0].mV[3] = 1.0f;
    mLensFlareVertexBuffer[0].mT[1] = 1.0f;
    mLensFlareVertexBuffer[1].mV[3] = 1.0f;
    mLensFlareVertexBuffer[2].mV[0] = 1.0f;
    mLensFlareVertexBuffer[2].mV[1] = 1.0f;
    mLensFlareVertexBuffer[2].mV[3] = 1.0f;
    mLensFlareVertexBuffer[2].mT[0] = 1.0f;
    mLensFlareVertexBuffer[2].mT[1] = 1.0f;
    mLensFlareVertexBuffer[3].mV[0] = 1.0f;
    mLensFlareVertexBuffer[3].mV[3] = 1.0f;
    mLensFlareVertexBuffer[3].mT[0] = 1.0f;
    mLensFlareVertexBuffer[0].mV[0] = 0.0f;
    mLensFlareVertexBuffer[0].mV[2] = 0.0f;
    mLensFlareVertexBuffer[0].mT[0] = 0.0f;
    mLensFlareVertexBuffer[1].mV[0] = 0.0f;
    mLensFlareVertexBuffer[1].mV[1] = 0.0f;
    mLensFlareVertexBuffer[1].mV[2] = 0.0f;
    mLensFlareVertexBuffer[1].mT[0] = 0.0f;
    mLensFlareVertexBuffer[1].mT[1] = 0.0f;
    mLensFlareVertexBuffer[2].mV[2] = 0.0f;
    mLensFlareVertexBuffer[3].mV[1] = 0.0f;
    mLensFlareVertexBuffer[3].mV[2] = 0.0f;
    mLensFlareVertexBuffer[3].mT[1] = 0.0f;
}
void SKY_FOR_GXD::Free( void )
{
    int i;

    mCheckValidState = 0;

    for (i = 0; i < ARRAYSIZE(mTextureForSkyBox); i++)
    {
        mTextureForSkyBox[i].Free();
    }

    for( i = 0; i < ARRAYSIZE(mTextureForLensFlare); i++ )
    {
        mTextureForLensFlare[i].Free();
    }
    mLensFlareShapeRatio = 1.0f;
    mPostFarPlane = 0.0f;
    mLensFlareVertexBuffer[0].mV[1] = 1.0f;
    mLensFlareVertexBuffer[0].mV[3] = 1.0f;
    mLensFlareVertexBuffer[0].mT[1] = 1.0f;
    mLensFlareVertexBuffer[1].mV[3] = 1.0f;
    mLensFlareVertexBuffer[2].mV[0] = 1.0f;
    mLensFlareVertexBuffer[2].mV[1] = 1.0f;
    mLensFlareVertexBuffer[2].mV[3] = 1.0f;
    mLensFlareVertexBuffer[2].mT[0] = 1.0f;
    mLensFlareVertexBuffer[2].mT[1] = 1.0f;
    mLensFlareVertexBuffer[3].mV[0] = 1.0f;
    mLensFlareVertexBuffer[3].mV[3] = 1.0f;
    mLensFlareVertexBuffer[3].mT[0] = 1.0f;
    mLensFlareVertexBuffer[0].mV[0] = 0.0f;
    mLensFlareVertexBuffer[0].mV[2] = 0.0f;
    mLensFlareVertexBuffer[0].mT[0] = 0.0f;
    mLensFlareVertexBuffer[1].mV[0] = 0.0f;
    mLensFlareVertexBuffer[1].mV[1] = 0.0f;
    mLensFlareVertexBuffer[1].mV[2] = 0.0f;
    mLensFlareVertexBuffer[1].mT[0] = 0.0f;
    mLensFlareVertexBuffer[1].mT[1] = 0.0f;
    mLensFlareVertexBuffer[2].mV[2] = 0.0f;
    mLensFlareVertexBuffer[3].mV[1] = 0.0f;
    mLensFlareVertexBuffer[3].mV[2] = 0.0f;
    mLensFlareVertexBuffer[3].mT[1] = 0.0f;
}

//BOOL SKY_FOR_GXD::Save( char *tFileName )
//{
//}

BOOL SKY_FOR_GXD::Load( char *tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = FALSE;
    HANDLE hFile;
    DWORD tReadBytes;
    int i;
    char tBuffer[4];

    if ( mCheckValidState )
        return 0;

    FileScope f( tFileName );
    hFile = f.hfile;
    if ( !f.opened )
        return 0;
    
    for (i = 0; i < ARRAYSIZE(mTextureForSkyBox); i++)
    {
        if (!mTextureForSkyBox[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData))
            GORET();
    }

    if ( !ReadFile( hFile, &mLensFlareShapeRatio, 4, &tReadBytes, 0) || tReadBytes != 4 )
        GORET();

    if ( !ReadFile( hFile, tBuffer, 4, &tReadBytes, 0) || tReadBytes != 4 )
        GORET();

    for (i = 0; i < ARRAYSIZE(mTextureForLensFlare); i++)
    {
        if ( !mTextureForLensFlare[i].Load( hFile, tCheckCreateTexture, tCheckRemoveFileData) )
            GORET();
    }
    result = TRUE;

RET:

    if ( result )
        result = CloseHandle(hFile);

    if ( !result )
        Free();

    mCheckValidState = result;

    return result;
}

void SKY_FOR_GXD::DrawForSkyBox( void )
{
    if (mCheckValidState)
    {
        if (mPostFarPlane != mGXD->mFarPlane)
        {
            long double scaleFactor = mGXD->mFarPlane / sqrt(3.0);

            for (int i = 0; i < 24; ++i)
            {
                mSkyBoxVertexBuffer[i].mT[0] = (i % 2) * 1.0;
                mSkyBoxVertexBuffer[i].mT[1] = ((i / 2) % 2) * 1.0;
            }

            for (int i = 0; i < 24; ++i)
            {
                int x = i % 4 - 1;
                int y = (i / 4) % 2 * 2 - 1;
                int z = (i / 8) % 3 - 1;
                mSkyBoxVertexBuffer[i].mV[0] = x * scaleFactor;
                mSkyBoxVertexBuffer[i].mV[1] = y * scaleFactor;
                mSkyBoxVertexBuffer[i].mV[2] = z * scaleFactor;
            }

            mPostFarPlane = mGXD->mFarPlane;
        }

        mGXD->mGraphicDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
        mGXD->SetAmbientLight(TRUE, D3DXCOLOR());
        if (mGXD->mUseFog)
            mGXD->mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, FALSE);

        mGXD->mGraphicDevice->SetFVF(D3DFVF_XYZ | D3DFVF_TEX1);
        D3DXMatrixTranslation(&mGXD->mWorldMatrix, mGXD->mCameraEye.x, mGXD->mCameraEye.y, mGXD->mCameraEye.z);
        mGXD->mGraphicDevice->SetTransform(D3DTS_WORLD, &mGXD->mWorldMatrix);

        mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

        for (int i = 0; i < 6; ++i)
        {
            mGXD->mGraphicDevice->SetTexture(0, mTextureForSkyBox[i].mTexture);
            mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, &mSkyBoxVertexBuffer[i * 4], sizeof(SKYBOXVERTEX_FOR_GXD));
        }

        mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        mGXD->mGraphicDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);

        if (mGXD->mUseFog)
            mGXD->mGraphicDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);

        mGXD->OffAmbientLight();
        mGXD->mGraphicDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
    }
}

void SKY_FOR_GXD::DrawForLensFlare( WORLD_FOR_GXD *tWorld )
{
//    int v3; // ebp
//    int v4; // eax
//    IDirect3DTexture9** v5; // ecx
//    int v6; // edi
//    double v7; // st7
//    double v8; // st7
//    double v9; // st7
//    double v10; // st6
//    float v11; // [esp+2Ch] [ebp-44h]
//    float v12; // [esp+2Ch] [ebp-44h]
//    float v13; // [esp+30h] [ebp-40h]
//    float v14; // [esp+30h] [ebp-40h]
//    float v15; // [esp+30h] [ebp-40h]
//    float v16; // [esp+34h] [ebp-3Ch]
//    float v17; // [esp+38h] [ebp-38h]
//    float v18; // [esp+3Ch] [ebp-34h]
//    int a3; // [esp+40h] [ebp-30h] BYREF
//    int a4; // [esp+44h] [ebp-2Ch] BYREF
//    float v21; // [esp+48h] [ebp-28h]
//    float v22; // [esp+4Ch] [ebp-24h]
//    float i; // [esp+50h] [ebp-20h]
//    float a2[7]; // [esp+54h] [ebp-1Ch] BYREF
//    int v25; // [esp+74h] [ebp+4h]
//    float v26; // [esp+74h] [ebp+4h]
//    float v27; // [esp+74h] [ebp+4h]
//
//    if (mCheckValidState)
//    {
//        v13 = mGXD->mScreenXSize * 0.5f;
//        v11 = mGXD->mScreenYSize * 0.5f;
//        a2[0] = mGXD->mCameraEye.x - mGXD->mLight.Direction.x * 1000000.0f;
//        a2[1] = mGXD->mCameraEye.y - mGXD->mLight.Direction.y * 1000000.0f;
//        a2[2] = mGXD->mCameraEye.z - mGXD->mLight.Direction.z * 1000000.0f;
//        if (!tWorld || !WORLD_FOR_GXD::TestSegmentInWorld(tWorld, *&this, 8086472, a2, 1))
//        {
//            v3 = 0;
//            v4 = 0;
//            v5 = &mTextureForLensFlare[0].mTexture;
//            do
//            {
//                if (!*v5)
//                    break;
//                ++v3;
//                ++v4;
//                v5 += 13;
//            } while (v4 < 10);
//            if (v3 && GXD::WorldCoordToScreenCoord(a2, &a3, &a4))
//            {
//                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ZENABLE, 0);
//                a2[3] = 0.0f;
//                a2[4] = 0.0f;
//                a2[5] = 0.0f;
//                a2[6] = 0.0f;
//                GXD::SetAmbientLight(1, 0);
//                if (mGXD->mUseFog)
//                    (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_FOGENABLE, 0);
//                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ALPHABLENDENABLE, 1);
//                (*mGXD->mGraphicDevice)->SetFVF(mGXD->mGraphicDevice, 260);
//                v6 = 0;
//                v16 = a3;
//                v25 = 0;
//                v17 = a4;
//                v21 = v13 + v13 - v16;
//                v22 = v11 + v11 - v17;
//                v18 = sqrt(v11 * v11 + v13 * v13);
//                for (i = v18 - sqrt((v16 - v13) * (v16 - v13) + (v17 - v11) * (v17 - v11)); v6 < v3; v25 = v6)
//                {
//                    if (v6)
//                        v7 = v25 / (v3 - 1);
//                    else
//                        v7 = 0.0f;
//                    v12 = v16 * (1.0f - v7) + v7 * v21;
//                    v14 = (1.0f - v7) * v17 + v7 * v22;
//                    if (v6)
//                        v8 = mTextureForLensFlare[v6].mTextureInfo.Width / v18 * mLensFlareShapeRatio * i;
//                    else
//                        v8 = mTextureForLensFlare[0].mTextureInfo.Width;
//                    v26 = v8 * 0.5f;
//                    v9 = v12 - v26;
//                    mLensFlareVertexBuffer[0].mV[0] = v9;
//                    v10 = v26 + v14;
//                    mLensFlareVertexBuffer[0].mV[1] = v10;
//                    mLensFlareVertexBuffer[1].mV[0] = v9;
//                    v15 = v14 - v26;
//                    mLensFlareVertexBuffer[1].mV[1] = v15;
//                    mLensFlareVertexBuffer[3].mV[1] = v15;
//                    v27 = v26 + v12;
//                    mLensFlareVertexBuffer[2].mV[0] = v27;
//                    mLensFlareVertexBuffer[2].mV[1] = v10;
//                    mLensFlareVertexBuffer[3].mV[0] = v27;
//                    ((*mGXD->mGraphicDevice)->SetTexture)(mGXD->mGraphicDevice, 0, mTextureForLensFlare[v6].mTexture);
//                    (*mGXD->mGraphicDevice)->DrawPrimitiveUP(mGXD->mGraphicDevice, D3DPT_TRIANGLESTRIP, 2, mLensFlareVertexBuffer, 24);
//                    ++v6;
//                }
//                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ALPHABLENDENABLE, 0);
//                if (mGXD->mUseFog)
//                    (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_FOGENABLE, 1);
//                GXD::OffAmbientLight();
//                (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_ZENABLE, 1);
//            }
//        }
//    }
}
