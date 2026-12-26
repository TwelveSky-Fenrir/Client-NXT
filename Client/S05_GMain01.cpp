#include "H01_Platform.h"

void MAIN::Logic1( float dTime )
{
    int i;

    if ( mSubMode == 0 )
    {
        if (++mTicks >= (90 * mApp->hFrameStage))
        {
            mPOINTER->Set(0);
            mEDITBOX->Set(0);
            for ( i = 0; i < 150; ++i )
                bIsClick[i] = 0;
            mSubMode = 1;
            mTicks = 0;
        }
    }
    else if ( mSubMode >= 1 && mSubMode <= 33 )
    {
        if (++mTicks >= (3 * mApp->hFrameStage))
        {
            mSubMode++;
            mTicks = 0;
        }
    }
    else if ( mSubMode == 34 )
    {
        if (++mTicks >= (90 * mApp->hFrameStage))
        {
            mMainMode = 2;
            mSubMode = 0;
            mTicks = 0;
        }
    }
}

void MAIN::Draw1(float dTime)
{
    int sX, sY;
    int tImg;
    
    if( !ReadyForDrawing() )
        return;
    
    mGXD->BeginForDrawing(0);
    TW2AddIn::mGXD->mViewMatrix = mGXD->mViewMatrix;
    TW2AddIn::mGXD->mWorldMatrix = mGXD->mWorldMatrix;
    TW2AddIn::mGXD->mCameraForward = mGXD->mCameraForward;
    TW2AddIn::mGXD->SetDefaultTextureSamplerState();
    mGXD->mGraphicDevice->Clear( 0, 0, 7, 0, 1.0f, 0 );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATER );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
    mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
    if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
    {
        TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
        TW2AddIn::mGXD->mGraphicDevice->SetVertexShader( 0 );
        TW2AddIn::mGXD->mGraphicDevice->SetPixelShader( 0 );
    }
    mGXD->BeginFor2D();
    if ( mSubMode )
    {
        tImg = mSubMode + 797;
        if ( tImg > 830 )
            tImg = 830;
        sX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[tImg]);
        sY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[tImg]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[tImg], sX, sY);
    }
    mGXD->EndFor2D();
    mGXD->EndForDrawing();
}
