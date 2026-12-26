#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region TRIBENOTICEUI

BOOL TRIBENOTICEUI::Init( void )
{
    mActive = FALSE;
    return TRUE;
}

void TRIBENOTICEUI::Free( void )
{
}

void TRIBENOTICEUI::InitForEnterZone( void )
{
    Init();
}

void TRIBENOTICEUI::Set( void )
{
    if ( mMAIN->mWorldIndex == 40 )
    {
        mBASICUI->Insert1(110);
    }
    else if ( mUTIL->CheckInfiniteBattleZone() || mMYINFO->mPresentZoneNumber == 291 )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) )
    {
        mActive = TRUE;
        for ( int i = 0; i < 1; ++i )
            bIsClick[i] = 0;
        mEDITBOX->Set( 16 );
        SetWindowTextA( mEDITBOX->mDATA[15], aEmptyChar );
        mINVENUI->Set();
    }
    else
    {
        mBASICUI->Insert1(842);
    }
}

void TRIBENOTICEUI::Off( void )
{
    if ( mActive )
    {
        mActive = 0;
        if ( mEDITBOX->mDataIndex == 16 )
            mEDITBOX->Set(0);
    }
}

BOOL TRIBENOTICEUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1602]);
    uY = mMYINFO->mScreenYSize - 160;
    if ( mX <= mEDITBOX->mEditBoxInfo[15][0] || mX >= mEDITBOX->mEditBoxInfo[15][2] || mY <= mEDITBOX->mEditBoxInfo[15][1] || mY >= mEDITBOX->mEditBoxInfo[15][3] )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1604], uX + 334, uY + 72, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            return 1;
        }
        return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1602], uX, uY, mX, mY);
    }
    mEDITBOX->Set(16);
    return 1;
}

BOOL TRIBENOTICEUI::LBUTTONUP( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1602]);
    uY = mMYINFO->mScreenYSize - 160;
    if ( !bIsClick[0] )
        return 0;
    bIsClick[0] = 0;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1604], uX + 334, uY + 72, mX, mY) )
        mTRIBENOTICEUI->Off();
    return 1;
}

BOOL TRIBENOTICEUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL TRIBENOTICEUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL TRIBENOTICEUI::KEYBOARD( void )
{
    return 0;
}

void TRIBENOTICEUI::Draw( int mX, int mY )
{
    char tString[1000];

    if ( mActive )
    {
        uX =  GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[1602]);
        uY = mMYINFO->mScreenYSize - 160;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1602], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[1602], uX, uY);
        GetWindowTextA(mEDITBOX->mDATA[15], tString, 1000);
        mUTIL->DrawFont2D(tString, uX + 13, uY + 42, 1);
        if ( mEDITBOX->mDataIndex == 16 )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 14, (uY + 42) );
        }
        if ( bIsClick[0] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1604], uX + 334, uY + 72);
    }
}

BOOL TRIBENOTICEUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

void TRIBENOTICEUI::ProcessForTribeNotice( void )
{
    char tString[1000];

    mEDITBOX->Set(0);
    if ( GetWindowTextA( mEDITBOX->mDATA[15], tString, 1000 ) )
    {
        SetWindowTextA(mEDITBOX->mDATA[15], aEmptyChar);
        if ( mBADCHAT->Compare( tString ) )
        {
            mBASICUI->Insert1(112);
        }
        else
        {
           mTRANSFER->T_TRIBE_NOTICE_SEND( tString );
        }
    }
}

#pragma endregion TRIBENOTICEUI
