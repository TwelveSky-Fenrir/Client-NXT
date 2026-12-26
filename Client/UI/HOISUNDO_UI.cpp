#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"

#pragma region HOISUNDO_UI

BOOL HOISUNDO_UI::Init( void )
{
    mActive = 0;
    return 1;
}

void HOISUNDO_UI::Free( void )
{
}

void HOISUNDO_UI::InitForEnterZone( void )
{
    Init();
}

void HOISUNDO_UI::Set( void )
{
    int index01, index02;

    mActive = 1;
    for ( index01 = 0; index01 < 3; index01++ )
        bIsClick[index01] = 0;
    for ( index01 = 0; index01 < 4; index01++ )
    {
        mEnterNum[index01][0] = 0;
        mEnterNum[index01][1] = 0;
        mEnterNum[index01][2] = 0;
    }
    for ( index01 = 0; index01 < 4; index01++ )
    {
        for ( index02 = 0; index02 < 5; index02++ )
        {
            if ( strcmp(mPLAY->mTribeInfo.mHoisundoName1[index01][index02], aEmptyChar) )
                ++mEnterNum[index01][0];
        }
    }
    for ( index01 = 0; index01 < 4; index01++ )
    {
        for ( index02 = 0; index02 < 5; index02++ )
        {
            if ( strcmp(mPLAY->mTribeInfo.mHoisundoName2[index01][index02], aEmptyChar) )
                ++mEnterNum[index01][1];
        }
    }
    for ( index01 = 0; index01 < 4; index01++ )
    {
        for ( index02 = 0; index02 < 5; index02++ )
        {
            if ( strcmp(mPLAY->mTribeInfo.mHoisundoName3[index01][index02], aEmptyChar) )
                ++mEnterNum[index01][2];
        }
    }
}

void HOISUNDO_UI::Off( void )
{
    if ( mActive )
        mActive = FALSE;
}

BOOL HOISUNDO_UI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3443]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3443]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3444], uX + 303, uY + 373, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3446], uX + 367, uY + 373, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
    else
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 424, uY + 7, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
        }
    }
    return 1;
}

BOOL HOISUNDO_UI::LBUTTONUP( int mX, int mY )
{
    BOOL result = 1;
    float tCoord[3] = {0,0,0};
    int tZoneNumber;
    int tPossibleEnter;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3443]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3443]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3444], uX + 303, uY + 373, mX, mY) )
            return 1;
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return 1;
        if ( mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112 )
        {
            if ( mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145 || mMYINFO->mUseAvatar.aLevel2 )
            {
                if ( mMYINFO->mUseAvatar.aLevel2 <= 0 )
                    return 1;
                tZoneNumber = 299;
            }
            else
            {
                tZoneNumber = 298;
            }
        }
        else
        {
            tZoneNumber = 297;
        }
        if ( mMYINFO->mPresentZoneNumber == tZoneNumber )
            return 1;
        if ( !mZONEMAININFO->CheckPossibleEnterHoisundoZoneNumber(tZoneNumber) )
        {
            mBASICUI->Insert1(229);
            return 1;
        }
        int tPossibleEnter = mZONEMAININFO->CheckPossibleEnterHoisundoName(tZoneNumber);
        if ( tPossibleEnter )
        {
            if ( tPossibleEnter != 1 )
            {
                if ( tPossibleEnter == 2 )
                {
                    mBASICUI->Insert1(229);
                }
                return 1;
            }
            mBASICUI->Insert1(1769);
            return 1;
        }
        if ( !mZONEMOVEINFO->ReturnNPCTelepoterCoord2(mMYINFO->mUseAvatar.aTribe, tZoneNumber, tCoord) )
            mZONEMOVEINFO->SetFirstCoord(tZoneNumber, tCoord);
        if ( !mMYINFO->mMoveZoneState )
        {
            mMYINFO->Teleport(6, 0, tZoneNumber, tCoord);
        }
        Off();
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3446], uX + 367, uY + 373, mX, mY) )
            return 1;
        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return 1;
        if ( mMYINFO->mUseAvatar.aLevel1 < 100 || mMYINFO->mUseAvatar.aLevel1 > 112 )
        {
            if ( mMYINFO->mUseAvatar.aLevel1 < 113 || mMYINFO->mUseAvatar.aLevel1 > 145 || mMYINFO->mUseAvatar.aLevel2 )
            {
                if ( mMYINFO->mUseAvatar.aLevel2 <= 0 )
                    return 1;
                tZoneNumber = 299;
            }
            else
            {
                tZoneNumber = 298;
            }
        }
        else
        {
            tZoneNumber = 297;
        }
        tPossibleEnter = mZONEMAININFO->CheckPossibleEnterHoisundoName(tZoneNumber);
        switch ( tPossibleEnter )
        {
            case 0:
                mTRANSFER->T_297_TYPE_CANCEL_SEND(tZoneNumber, mMYINFO->mUseAvatar.aTribe, mMYINFO->mUseAvatar.aName);
                Off();
                return 1;
            case 1:
                mBASICUI->Insert1(1769);
                return 1;
            case 2:
                mBASICUI->Insert1(1349);
                return 1;
        }
    }
    else if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 424, uY + 7, mX, mY) )
            Off();
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL HOISUNDO_UI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL HOISUNDO_UI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL HOISUNDO_UI::KEYBOARD( void )
{
    return 0;
}

void HOISUNDO_UI::Draw( int mX, int mY )
{
    char tString[1000] = {0};
    int v7;
    int i;
    int j;
    int v10;
    int v11;

    v10 = 163;
    v11 = 118;
    v7 = 101;
    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3443]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3443]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3443], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3443], uX, uY);
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3445], uX + 303, uY + 373);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3444], uX + 303, uY + 373, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3444], uX + 303, uY + 373);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3447], uX + 367, uY + 373);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3446], uX + 367, uY + 373, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3446], uX + 367, uY + 373);
        }
        for ( i = 0; i < MAX_TRIBE_NUM; i++ )
        {
            for ( j = 0; j < 3; j++ )
            {
                if ( i != 3 || j )
                {
                    sprintf(tString, "%d / %d", mEnterNum[i][j], 5);
                    mUTIL->DrawFont2D(tString, v7 * j + v10 + uX, (i << 6) + v11 + uY, 1);
                }
            }
        }
        if ( bIsClick[2] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 424, uY + 7);
    }
}

BOOL HOISUNDO_UI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

#pragma endregion HOISUNDO_UI