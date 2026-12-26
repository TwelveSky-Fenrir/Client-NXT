#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"

#ifdef LNW33
#include "webui/webui.h"
#endif

int mEnterZone;
void SetEnterZone(int tZoneNumber)
{
    mEnterZone = tZoneNumber + 11223344;
}
int GetEnterZone()
{
    return mEnterZone - 11223344;
}

DWORD mTickCLoad = 0;
void MAIN::Logic5(float dTime)
{
    int i;

    switch (mSubMode)
    {
    case 0:
        if (++mTicks >= (10 * mApp->hFrameStage))
        {
            mUI->InitForEnterZone();
            mPOINTER->Set(0);
            mEDITBOX->Set(0);
            for (i = 0; i < 150; i++)
                bIsClick[i] = 0;
            mSOUND.Stop();
            mSOUND.Free();
            mLoadStep = 0;

            #ifndef LNW33
            mLoadImg = mMYINFO->mNextZoneNumber - 1;
            #else

            switch ( mMYINFO->mNextZoneNumber )
            {
            case 39:
            case 144:
            case 145:
            case 313:
            case 314:
            case 315:
            case 316:
                mLoadImg = 126 - 1;
                break;
            case 335:
                mLoadImg = 310 - 1;
                break;
            case 344: mLoadImg = 37 - 1; break;
            default:
                mLoadImg = mMYINFO->mNextZoneNumber - 1;
                break;
            }
            #endif

            mSubMode = 1;
            mTicks = 0;
            mTickCLoad = 0;

            #ifdef LNW33
            mWebUI.callJS("onEnterZone()");
            #endif
        }
        break;
    case 1:

        //if (++mTicks >= 10)
        if (++mTicks >= (5 * mApp->hFrameStage))
        {
            mGDATA->mZONE.Load(mMYINFO->mNextZoneNumber, mLoadStep);

            if (++mLoadStep >= 20)
            {
                mLoadStep = 20;
                mSubMode = 2;
            }

            mTicks = 0;
        }
        break;
    case 2:
        if (++mTicks >= (15 * mApp->hFrameStage))
        {
            mMYINFO->mPreviousZoneNumber = mMYINFO->mPresentZoneNumber;
            mMYINFO->mPresentZoneNumber = mMYINFO->mNextZoneNumber;
            SetEnterZone( mMYINFO->mNextZoneNumber );
            if (mTRANSFER->T_REGISTER_AVATAR_SEND(mMYINFO->uID, mMYINFO->mUseAvatar.aName, &mMYINFO->mAction))
            {
                mSubMode = 3;
            }
            else
            {
                mMBOXUI->Set(2, mMESSAGE->Return(67), aEmptyChar);
                mSubMode = 4;
            }
            mTicks = 0;
        }
        break;
    case 3:
        ++mTicks;
        /*if ((mTicks >= (2500 * mApp->hFrameStage) && mNETWORK->mSocket == SOCKET_ERROR) || mTicks >= (5000 * mApp->hFrameStage))
        {
            mMBOXUI->Set(2, mMESSAGE->Return(68), aEmptyChar);
            mSubMode = 4;
            mTicks = 0;
        }*/
        if (mTicks >= (2500 * mApp->hFrameStage) && mNETWORK->mSocket == SOCKET_ERROR)
        {
            goto SHOW_BOX;
        }
        if (++mTicks >= (5000 * mApp->hFrameStage))
        {
        SHOW_BOX:
            mMBOXUI->Set(2, mMESSAGE->Return(68), aEmptyChar);
            mSubMode = 4;
            mTicks = 0;
        }
        break;
    }
}

void MAIN::Draw5(float dTime)
{
    int sX, sY;
    char tZoneName[101];
    char tString[1000];
    int tLoadImg;
    
    if( !ReadyForDrawing() )
        return;

    mGXD->BeginForDrawing(0);
    TW2AddIn::mGXD->mViewMatrix = mGXD->mViewMatrix;
    TW2AddIn::mGXD->mWorldMatrix = mGXD->mWorldMatrix;
    TW2AddIn::mGXD->mCameraForward = mGXD->mCameraForward;
    TW2AddIn::mGXD->SetDefaultTextureSamplerState();
    mGXD->mGraphicDevice->Clear(0, 0, 7, 0, 1.0f, 0);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_ALPHAFUNC, 5);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_SRCBLEND, 5);
    mGXD->mGraphicDevice->SetRenderState(D3DRS_DESTBLEND, 6);
    if (TW2AddIn::mGXD->mPresentShaderProgramNumber)
    {
        TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
        TW2AddIn::mGXD->mGraphicDevice->SetVertexShader(0);
        TW2AddIn::mGXD->mGraphicDevice->SetPixelShader(0);
    }

    if (mSubMode)
    {
        mGXD->BeginFor2D();
        //sX = GIMAGE2D::GetMyXSize(&my.mLoadingPng);
        //sY = GIMAGE2D::GetMyYSize(&my.mLoadingPng);
        //sX = GIMAGE2D::GetXScreen(&my.mLoadingPng);
        //sY = GIMAGE2D::GetYScreen(&my.mLoadingPng);
        //GIMAGE2D::DisplayPNG( &my.mLoadingPng, sX, sY );

        sX = GIMAGE2D::GetXScreen(&mGDATA->mUI_LOAD[mLoadImg]);
        sY = GIMAGE2D::GetYScreen(&mGDATA->mUI_LOAD[mLoadImg]);
        GIMAGE2D::Display(&mGDATA->mUI_LOAD[mLoadImg], sX, sY);
        strcpy(tZoneName, mZONENAME->Return(mMYINFO->mNextZoneNumber));
        strcpy(tString, tZoneName);
        strcat(tString, mMESSAGE->Return(69));
        mUTIL->DrawFont2D(tZoneName, (sX + 363) - mUTIL->ReturnStringLength(tString) / 2, sY + 475, 3);
        mUTIL->DrawFont2D(mMESSAGE->Return(69), ((sX + 363) - mUTIL->ReturnStringLength(tString) / 2) + mUTIL->ReturnStringLength(tZoneName), sY + 475, 1);
        tLoadImg = mLoadStep + 1140;
        if (tLoadImg > 1160)
            tLoadImg = 1160;
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tLoadImg], sX + 123, sY + 504);
        mUI->Draw();
        mGXD->EndFor2D();
    }

    mGXD->EndForDrawing();
}
