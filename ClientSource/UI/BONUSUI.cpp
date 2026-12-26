#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region BONUSUI
BOOL BONUSUI::Init( void )
{
    mActive = 0;
    return 1;
}

void BONUSUI::Free( void )
{
}

void BONUSUI::InitForEnterZone( void )
{
    BONUSUI::Init();
}

void BONUSUI::Set( void )
{
    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = TRUE;
        for ( int i = 0; i < 2; ++i )
            bIsClick[i] = FALSE;
    }
}

void BONUSUI::Off( void )
{
    if ( mActive )
        mActive = FALSE;
}

BOOL BONUSUI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2982]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2982]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 86, uY + 142, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        return 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 161, uY + 142, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        return 1;
    }
    return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2982], uX, uY, mX, mY);
}

BOOL BONUSUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    BYTE tData[MAX_TRIBE_WORK_SIZE];

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2982]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2982]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 86, uY + 142, mX, mY) )
        {
            if ( !mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket )
            {
                mTRANSFER->T_TRIBE_WORK_SEND(8, tData);
                Off();
            }
        }
        result = 1;
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 161, uY + 142, mX, mY) )
            Off();
        return 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL BONUSUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}
BOOL BONUSUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}
BOOL BONUSUI::KEYBOARD( void )
{
    return 0;
}

void BONUSUI::Draw( int mX, int mY )
{
    if (mActive)
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2982]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2982]);
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2982], uX, uY, mX, mY))
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2982], uX, uY);
        if (bIsClick[0])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 86, uY + 142);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 86, uY + 142, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 86, uY + 142);
        }
        if (bIsClick[1])
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 161, uY + 142);
        }
        else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 161, uY + 142, mX, mY))
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 161, uY + 142);
        }
    }
}

BOOL BONUSUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion BONUSUI
