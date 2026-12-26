#include "H01_Platform.h"

#ifdef LNW33
#include "webui/webui.h"
BOOL mConnectFirewall = FALSE;
UINT UseDGuard = 1;
#endif

void Logic7(float dTime)
{
    #ifdef LNW33
    if ( mMAIN->mSubMode == 0 )
    {
        mMAIN->mSubMode = 1;
        mMAIN->mTicks = 0;
        UseDGuard = GetPrivateProfileIntA("Server", "UseDGuard", 1, "./GameSetting.ini");
    }
    #endif
}

void Draw7( float dTime )
{
    if (!mMAIN->ReadyForDrawing())
        return;

    if ( mMAIN->mSubMode != 1 )
        return;

    mGXD->BeginForDrawing(0);

    mMAIN->mTicks++;

    #ifdef LNW33

    mWebUI.render();

    bool checkChangeLoginMode = FALSE;
    if( !UseDGuard )
    {
        if (mMAIN->mTicks == (10 * mApp->hFrameStage)) {
            mWebUI.callJS( "ts2dguard.onInit2()" );
            checkChangeLoginMode = true;
        }
    }
    else
    {
        if (mMAIN->mTicks == (25 * mApp->hFrameStage))
        {
            mWebUI.callJS( "ts2dguard.onInit();" );
        }
        else if (mMAIN->mTicks > (35 * mApp->hFrameStage) && mMAIN->mTicks % (10 * mApp->hFrameStage) == 0)
        {
            checkChangeLoginMode = true;
        }
    }

    if (checkChangeLoginMode)
    {
        checkChangeLoginMode = mWebUI.callJS("ts2dguard.changeToLoginMode();").ToBoolean();
    }
    if ( checkChangeLoginMode )
    {
        mWebUI.callJS("ts2dguard.setText('Connecting to Login Server...'); ");
        mWebUI.callJS("setTimeout( function() { ts2dguard.off(); }, 500 ); ");
        mMAIN->mMainMode = 2;
        mMAIN->mSubMode = 0;
        mConnectFirewall = TRUE;
    }

    #endif

    mGXD->EndForDrawing();
}
