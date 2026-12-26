#include "H01_Platform.h"
#include "H02_GNetwork.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#include "function.h"


#pragma region MBOXUI

BOOL MBOXUI::Init( void )
{
    mActive = 0;
    return 1;
}

void MBOXUI::Free( void )
{
}

void MBOXUI::InitForEnterZone( void )
{
    Init();
}

void MBOXUI::Set( int tIndex, char *tString01, char *tString02 )
{
    int i, len = sizeof(mString01) - 1;

    mPOINTER->Set(0);
    mEDITBOX->Set(0);
    mActive = 1;
    for ( i = 0; i < 1; ++i )
        bIsClick[i] = 0;
    mIndex = tIndex;    
    if ( len >= 1 && len <= sizeof(mString01) )
    {
        strncpy( mString01, tString01, len );
        strncpy( mString02, tString02, len );
    }
    else
    {
        len = 0;
    }
    mString01[len] = '\0';
    mString01[len] = '\0';
}

void MBOXUI::Off( void )
{
    if ( mActive )
        mActive = 0;
}

BOOL MBOXUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX =  GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]);
    uY =  GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 203, uY + 90, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    return 1;
}

BOOL MBOXUI::LBUTTONUP( int mX, int mY )
{
    if ( !mActive )
        return FALSE;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]);
    if ( !bIsClick[0] )
        return TRUE;
    bIsClick[0] = 0;
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 203, uY + 90, mX, mY) )
        return TRUE;
    Off();
    switch ( mIndex )
    {
    case 1:
        break;
    case 2:
        mNETWORK->CLOSE();
        mMAIN->mMainMode = 2;
        mMAIN->mSubMode = 0;
        mMAIN->mTicks = 0;
        break;
    case 3:
        mApp->hAbortProgram = 1;
        break;
    case 4:
        mTRANSFER->T_DUEL_CANCEL_SEND();
        break;
    case 5:
        mTRANSFER->T_TRADE_CANCEL_SEND();
        break;
    case 6:
        mTRANSFER->T_FRIEND_CANCEL_SEND();
        break;
    case 7:
        mTRANSFER->T_PARTY_CANCEL_SEND();
        break;
    case 8:
        mTRANSFER->T_GUILD_CANCEL_SEND();
        break;
    case 9:
        mTRANSFER->T_TEACHER_CANCEL_SEND();
        break;
    case 110:
        mMAIN->mMainMode = 2;
        mMAIN->mSubMode = 0;
        mMAIN->mTicks = 0;
        break;
    case 222:
        mNETWORK->CLOSE();
        mMAIN->mMainMode = 3;
        mMAIN->mSubMode = 0;
        mMAIN->mTicks = 0;
        break;
    }
    return TRUE;
}

BOOL MBOXUI::RBUTTONDOWN( int mX, int mY )
{
    return mActive;
}

BOOL MBOXUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL MBOXUI::KEYBOARD( void )
{
    return mActive;
}

void MBOXUI::Draw( int mX, int mY )
{
    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[7]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[7]);
        mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[7], uX, uY);
        if ( !strcmp(mString02, aEmptyChar) )
        {
            mUTIL->DrawFont2D(mString01, (uX + 234) - mUTIL->ReturnStringLength(mString01) / 2, (uY + 42), 1);
        }
        else
        {
            mUTIL->DrawFont2D(mString01, (uX + 234) - mUTIL->ReturnStringLength(mString01) / 2, (uY + 34), 1);
            mUTIL->DrawFont2D(mString02, (uX + 234) - mUTIL->ReturnStringLength(mString02) / 2, (uY + 50), 1);
        }
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 203, uY + 90);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[8], uX + 203, uY + 90, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 203, uY + 90);
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[8], uX + 203, uY + 90);
        }
    }
}

BOOL MBOXUI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

#pragma endregion MBOXUI
