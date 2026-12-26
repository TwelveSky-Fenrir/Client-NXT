#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region TRIBEBANKUI

BOOL TRIBEBANKUI::Init()
{
    mActive = 0;
    return 1;
}

void TRIBEBANKUI::Free()
{
}

void TRIBEBANKUI::InitForEnterZone()
{
    mActive = FALSE;
}

void TRIBEBANKUI::Set()
{
    int i;
    int j;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mMYINFO->mUserSort >= 1 || mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) )
    {
        mActive = 1;
        for ( i = 0; i < 51; ++i )
            bIsClick[i] = 0;
        for ( j = 0; j < 50; ++j )
            mMoney[j] = 0;
       mTRANSFER->T_TRIBE_BANK_SEND(1, 0);
    }
    else
    {
        mBASICUI->Insert1(384);
    }
}

void TRIBEBANKUI::Off()
{
    if ( mActive )
        mActive = 0;
}

BOOL TRIBEBANKUI::LBUTTONDOWN( int mX, int mY )
{
    int i;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2127]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2127]);
    for ( i = 0; i < 50; ++i )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2128], uX + 185 * (i % 5) + 140, uY + 35 * (i / 5) + 57, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[i] = 1;
            return 1;
        }
    }
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413, mX, mY) )
        return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2127], uX, uY, mX, mY);
    GSOUND::PlayClick();
    bIsClick[50] = 1;
    return 1;
}

BOOL TRIBEBANKUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    int a3;

    if ( !mActive )
        return 0;
    if ( mMAIN->mWorldIndex == 40 )
    {
        mBASICUI->Insert1(110);
        result = 0;
    }
    else
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2127]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2127]);
        for ( a3 = 0; a3 < 50; ++a3 )
        {
            if ( bIsClick[a3] )
            {
                bIsClick[a3] = 0;
                if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2128], uX + 185 * (a3 % 5) + 140, uY + 35 * (a3 / 5) + 57, mX, mY) )
                    return 1;
                if ( mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 1 )
                {
                    if ( mPLAY->ReturnTribeSubMasterNum( mMYINFO->mUseAvatar.aTribe ) >= 3 )
                    {
                        if ( mMoney[a3] >= 1 )
                        {
                            if ( mUTIL->CheckOverMaximum(mMYINFO->mUseAvatar.aMoney, mMoney[a3]) )
                            {
                                mBASICUI->Insert1(639);
                                result = 1;
                            }
                            else if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                            {
                                result = 1;
                            }
                            else
                            {
                               mTRANSFER->T_TRIBE_BANK_SEND(2, a3);
                                mMYINFO->mCheckSendItemPacket = 1;
                                mMYINFO->mSendItemPacketPostTime = mApp->hPresentElapsedSeconds;
                                result = 1;
                            }
                        }
                        else
                        {
                            mBASICUI->Insert1(638);
                            result = 1;
                        }
                    }
                    else
                    {
                        mBASICUI->Insert1(637);
                        result = 1;
                    }
                }
                else
                {
                    mBASICUI->Insert1(436);
                    result = 1;
                }
                return result;
            }
        }
        if ( bIsClick[50] )
        {
            bIsClick[50] = 0;
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413, mX, mY) )
                TRIBEBANKUI::Off();
            result = 1;
        }
        else
        {
            result = 0;
        }
    }
    return result;
}

BOOL TRIBEBANKUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL TRIBEBANKUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL TRIBEBANKUI::KEYBOARD()
{
    return 0;
}

void TRIBEBANKUI::Draw( int mX, int mY )
{
    int tColorNumber;
    char tString[1000];
    int i;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2127]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2127]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2127], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2127], uX, uY);
        for ( i = 0; i < 50; ++i )
        {
            mUTIL->ChangeMoneyToString(mMoney[i], tString, &tColorNumber);
            mUTIL->DrawFont2D(tString, (uX + 185 * (i % 5) + 129) - mUTIL->ReturnStringLength(tString), (uY + 35 * (i / 5) + 63), tColorNumber);
            if ( bIsClick[i] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2128], uX + 185 * (i % 5) + 140, uY + 35 * (i / 5) + 57);
        }
        if ( bIsClick[50] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1601], uX + 401, uY + 413);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1600], uX + 401, uY + 413);
        }
    }
}

BOOL TRIBEBANKUI::DrawForRollover(int mX, int mY)
{
    return 0;
}

#pragma endregion TRIBEBANKUI
