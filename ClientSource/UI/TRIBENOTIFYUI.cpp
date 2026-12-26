#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region TRIBENOTIFYUI

BOOL TRIBENOTIFYUI::Init( void )
{
    mActive = FALSE;
    return TRUE;
}

void TRIBENOTIFYUI::Free( void )
{
}

void TRIBENOTIFYUI::InitForEnterZone( void )
{
    Init();
}

void TRIBENOTIFYUI::Set( void )
{
    int i;

    if ( mUTIL->CheckInfiniteBattleZone() || mMYINFO->mPresentZoneNumber == 291 )
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = TRUE;
        for ( i = 0; i < 2; ++i )
            bIsClick[i] = FALSE;
        mEDITBOX->Set(21);
        SetWindowTextA(mEDITBOX->mDATA[20], aEmptyChar);
    }
}

void TRIBENOTIFYUI::Off( void )
{
    if ( mActive )
    {
        mActive = FALSE;
        if ( mEDITBOX->mDataIndex == 21 )
            mEDITBOX->Set(0);
    }
}

BOOL TRIBENOTIFYUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3587]);
    uY = mMYINFO->mScreenYSize - 160;
    if ( mX <= mEDITBOX->mEditBoxInfo[20][0] || mX >= mEDITBOX->mEditBoxInfo[20][2] || mY <= mEDITBOX->mEditBoxInfo[20][1] || mY >= mEDITBOX->mEditBoxInfo[20][3] )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            result = 1;
        }
        else
        {
            result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3587], uX, uY, mX, mY);
        }
    }
    else
    {
        mEDITBOX->Set(21);
        result = 1;
    }
    return result;
}

BOOL TRIBENOTIFYUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3587]);
    uY = mMYINFO->mScreenYSize - 160;
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71, mX, mY) )
            Off();
        result = 1;
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71, mX, mY) )
            ProcessForTribeNotify();
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL TRIBENOTIFYUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL TRIBENOTIFYUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL TRIBENOTIFYUI::KEYBOARD( void )
{
    return 0;
}

void TRIBENOTIFYUI::Draw( int mX, int mY )
{
    char tString[1000];

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3587]);
        uY = mMYINFO->mScreenYSize - 160;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3587], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3587], uX, uY);
        GetWindowTextA(mEDITBOX->mDATA[20], tString, 1000);
        mUTIL->DrawFont2D(tString, uX + 13, uY + 42, 1);
        if ( mEDITBOX->mDataIndex == 21 )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 14, (uY + 42));
        }
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[838], uX + 331, uY + 71);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[837], uX + 331, uY + 71);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[836], uX + 272, uY + 71);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[835], uX + 272, uY + 71);
        }
    }
}

BOOL TRIBENOTIFYUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

void TRIBENOTIFYUI::ProcessForTribeNotify( void )
{
    char tString[1000];

    mEDITBOX->Set(0);
    if ( GetWindowTextA( mEDITBOX->mDATA[20], tString, 1000 ) )
    {
        SetWindowTextA(mEDITBOX->mDATA[20], aEmptyChar);
        if ( mBADCHAT->Compare( tString ) )
        {
            mBASICUI->Insert1(mMESSAGE->Return(112), mFONTCOLOR[0].mSystemColor[0]);
        }
        else
        {
           mTRANSFER->T_TRIBE_NOTIFY_SEND(tString);
            TRIBENOTIFYUI::Off();
        }
    }
    else
    {
        mBASICUI->Insert1(2120);
    }
}

#pragma endregion TRIBENOTIFYUI
