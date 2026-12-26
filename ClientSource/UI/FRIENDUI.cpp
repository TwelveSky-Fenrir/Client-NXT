#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region FRIENDUI

BOOL FRIENDUI::Init( void )
{
    mActive = 0;
    return 1;
}

void FRIENDUI::Free( void )
{
}

void FRIENDUI::InitForEnterZone( void )
{
    Init();
}

void FRIENDUI::Set( void )
{
    int i, j, k;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else
    {
        mActive = 1;
        for ( i = 0; i < 2; ++i )
            bIsClick[i] = 0;
        mSelectIndex = -1;
        for ( j = 0; j < 10; ++j )
            mOnlineZoneNumber[j] = -2;
        for ( k = 0; k < 10; ++k )
        {
            if ( strcmp(mMYINFO->mUseAvatar.aFriend[k], aEmptyChar) )
            {
               mTRANSFER->T_FRIEND_FIND_SEND(k);
                return;
            }
        }
    }
}

void FRIENDUI::Off( void )
{
    if ( mActive )
    {
        mActive = 0;
    }
}

BOOL FRIENDUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;
    int i;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[711]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[711]);
    for ( i = 0; ; ++i )
    {
        if ( i >= 10 )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[0] = 1;
                result = 1;
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[718], uX + 214, uY + 298, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[1] = 1;
                result = 1;
            }
            else
            {
                result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[711], uX, uY, mX, mY);
            }
            return result;
        }
        if ( strcmp(mMYINFO->mUseAvatar.aFriend[i], aEmptyChar) && GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[712], uX + 17, uY + 20 * i + 81, mX, mY) )
            break;
    }
    if ( i == mSelectIndex )
        return 1;
    GSOUND::PlayClick();
    mSelectIndex = i;
    if ( mOnlineZoneNumber[i] > 0 )
    {
        mBASICUI->mChatType = 0;
        strcpy(mBASICUI->mChatTypeString, mMYINFO->mUseAvatar.aFriend[i]);
    }
    return 1;
}

BOOL FRIENDUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[711]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[711]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24, mX, mY) )
            Off();
        result = 1;
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[718], uX + 214, uY + 298, mX, mY) )
        {
            if ( mSelectIndex == -1 )
            {
                mBASICUI->Insert1(529);
            }
            else
            {
                mCBOXUI->Set(21, mMESSAGE->Return(530), aEmptyChar);
            }
            result = 1;
        }
        else
        {
            result = 1;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL FRIENDUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL FRIENDUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL FRIENDUI::KEYBOARD( void )
{
    BOOL result;
    DWORD i, j;

    if ( mActive )
    {
        for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
            ;
        if ( i == mGXD->mKeyboardBufferedDataNum )
        {
            result = 0;
        }
        else if ( mGXD->mKeyboardBufferedData[i].dwOfs == DIK_F )
        {
            Off();
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    else if ( mMAIN->mMainMode == 6 && mMAIN->mSubMode == 4 )
    {
        for ( j = 0; j < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[j].dwData & 0x80) == 0; ++j )
            ;
        if ( j == mGXD->mKeyboardBufferedDataNum )
        {
            result = 0;
        }
        else if ( mGXD->mKeyboardBufferedData[j].dwOfs == DIK_F )
        {
            mUI->OffAllSubUI(1);
            Set();
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        result = 0;
    }
    return result;
}

void FRIENDUI::Draw( int mX, int mY )
{
    int tPosY;
    int tColorNumber;
    char tString[1000];
    int i;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[711]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[711]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[711], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[711], uX, uY);
        for ( i = 0; i < 10; ++i )
        {
            if ( strcmp(mMYINFO->mUseAvatar.aFriend[i], aEmptyChar) )
            {
                if ( i == mSelectIndex )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 17, uY + 20 * i + 81);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[712], uX + 17, uY + 20 * i + 81);
                strcpy(tString, mMYINFO->mUseAvatar.aFriend[i]);
                tPosY = (uY + 20 * i + 83);
                mUTIL->DrawFont2D(tString, (uX + 92) - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
                if ( mOnlineZoneNumber[i] == -2 )
                {
                    strcpy(tString, mMESSAGE->Return(527));
                    tColorNumber = 3;
                }
                else if ( mOnlineZoneNumber[i] > -2 && mOnlineZoneNumber[i] <= 0 )
                {
                    strcpy(tString, mMESSAGE->Return(528));
                    tColorNumber = 2;
                }
                else
                {
                    strcpy(tString, mZONENAME->Return(mOnlineZoneNumber[i]));
                    tColorNumber = 15;
                }
                mUTIL->DrawFont2D(tString, (uX + 205) - mUTIL->ReturnStringLength(tString) / 2, tPosY, tColorNumber );
            }
        }
        if ( bIsClick[0] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 252, uY + 24);
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[719], uX + 214, uY + 298);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[718], uX + 214, uY + 298, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[718], uX + 214, uY + 298);
        }
    }
}

BOOL FRIENDUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion FRIENDUI
