#include "H01_Platform.h"
#include "H07_GUI.h"

#include "safestring.h"

#define TRIBE_VOTE_V2

#pragma region TRIBEVOTEUI

BOOL TRIBEVOTEUI::Init( void )
{
    mActive = 0;
    return 1;
}

void TRIBEVOTEUI::Free( void )
{
}

void TRIBEVOTEUI::InitForEnterZone( void )
{
    Init();
}

void TRIBEVOTEUI::Set()
{
    int i;

    if ( mMAIN->mWorldIndex != 40 )
    {
        if (mUTIL->CheckInfiniteBattleZone())
        {
            mBASICUI->Insert1(1352);
        }
        else if (mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe])
        {
            mActive = 1;
            for (i = 0; i < ARRAYSIZE(bIsClick); i++)
                bIsClick[i] = 0;
            mSelectIndex = -1;
        }
        else
        {
            mBASICUI->Insert1(580);
        }
    }
}

void TRIBEVOTEUI::Off()
{
    if (mActive)
        mActive = 0;
}

BOOL TRIBEVOTEUI::LBUTTONDOWN( int mX, int mY )
{
    int i;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2334]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2334]);
    for ( i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; i++ )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[594], uX + 318, uY + 37 * i + 62, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[i] = 1;
            return 1;
        }
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2342], uX + 456, uY + 37 * i + 62, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[i + 20] = 1;
            return 1;
        }
    }
    if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2386], uX + 593, uY + 435, mX, mY) )
        return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2334], uX, uY, mX, mY);
    GSOUND::PlayClick();
    bIsClick[30] = 1;
    return 1;
}

BOOL TRIBEVOTEUI::LBUTTONUP(int mX, int mY)
{
    int v29;
    int i;
    int j;

    if (!mActive)
        return 0;
    if (mMAIN->mWorldIndex == 40)
    {
        mBASICUI->Insert1(110);
        return 0;
    }
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2334]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2334]);
    for (i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; i++)
    {
        if (bIsClick[i])
            break;
        if (bIsClick[i + 20])
        {
            bIsClick[i + 20] = 0;
            if (mMAIN->mWorldIndex == 40)
                return 1;
            if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2342], uX + 456, uY + 37 * i + 62, mX, mY))
                return 1;

            //vote
            if (mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe] == 2)
            {
                #ifndef __GOD__
                if (mMYINFO->mUseAvatar.aLevel1 >= LV_M33)
                #else
                if (mMYINFO->mUseAvatar.aLevel2 >= MAX_LIMIT_HIGH_LEVEL_NUM && mMYINFO->mUseAvatar.aRebirthNum >= 6)
                #endif
                {
                    if ( IsEmptyString( mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i] ) )
                    {
                        mBASICUI->Insert1(756);//"[SYSTEM] No candidates have been registered."
                    }
                    else
                    {
                        mSelectIndex = i;
                        mCBOXUI->Set(32, mMESSAGE->Return(757), aEmptyChar);//"Do you wish to vote?"
                    }
                }
                else
                {
                    mBASICUI->Insert1(2308);//"[SYSTEM] Your level does not match."
                }
            }
            else
            {
                mBASICUI->Insert1(755);//"[SYSTEM] It is not the time to vote for candidates."
            }

            return 1;
        }
    }
    if (i == MAX_TRIBE_VOTE_AVATAR_NUM)
    {
        if (!bIsClick[30])
            return 0;
        bIsClick[30] = 0;
        if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2386], uX + 593, uY + 435, mX, mY))
            Off();
        return 1;
    }
    bIsClick[i] = 0;
    if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[594], uX + 318, uY + 37 * i + 62, mX, mY))
        return 1;
    if (mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe] != 1)
    {
        mBASICUI->Insert1(747);//"[The system] It is not the candidate registration period yet."
        return 1;
    }

    //register vote
    #ifndef __GOD__
    if ( mMYINFO->mUseAvatar.aLevel1 < LV_M33 )
    #else
    if (mMYINFO->mUseAvatar.aLevel2 < MAX_LIMIT_HIGH_LEVEL_NUM || mMYINFO->mUseAvatar.aRebirthNum < 6)
    #endif
    {
        mBASICUI->Insert1(1642);//"You level is too low to become a candidate."
        return 1;
    }
    if (mMYINFO->mUseAvatar.aKillOtherTribe < 1000)
    {
        mBASICUI->Insert1(749);//"[SYSTEM] 1000 CPs or higher to be qualified."
        return 1;
    }
    v29 = -1;
    for ( j = 0; j < MAX_TRIBE_VOTE_AVATAR_NUM; j++ )
    {
        if ( IsMatchString( mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][j], mMYINFO->mUseAvatar.aName ) )
        {
            mBASICUI->Insert1(750);//"[SYSTEM] You are already registered as a candidate."
            return 1;
        }
        if ( IsEmptyString( mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][j] ) && v29 == -1 )
            v29 = j;
    }

    #ifndef TRIBE_VOTE_V2
    if ( IsEmptyString( mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i] ) )
    {
        mSelectIndex = i;
        mCBOXUI->Set(30, mMESSAGE->Return(752), aEmptyChar);//"Do you wish to register as a candidate?"
        return 1;
    }
    if ( v29 != -1 )
    {
        mBASICUI->Insert1(1701);//"Use an empty Candidate Registration Window to register."
        return 1;
    }
    #endif
    
    if ( mMYINFO->mUseAvatar.aKillOtherTribe > mPLAY->mTribeInfo.mTribeVoteKillOtherTribe[mMYINFO->mUseAvatar.aTribe][i] )
    {
        mSelectIndex = i;
        mCBOXUI->Set(30, mMESSAGE->Return(752), aEmptyChar);//"Do you wish to register as a candidate?"
    }
    else
    {
        mBASICUI->Insert1(751);//"[SYSTEM] Your contribution is lower than the candidate."
    }

    return 1;
}

BOOL TRIBEVOTEUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL TRIBEVOTEUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL TRIBEVOTEUI::KEYBOARD( void )
{
    return 0;
}

void TRIBEVOTEUI::Draw( int mX, int mY )
{
    char tString[1000];
    int i;
    int tPosX, tPosY;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2334]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2334]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2334], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2334], uX, uY);
        for ( i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; ++i )
        {
            if ( strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], aEmptyChar) )
            {
                int lv = mPLAY->mTribeInfo.mTribeVoteLevel[mMYINFO->mUseAvatar.aTribe][i];
                if( lv <= 33 )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2730], uX + 25, uY + 37 * i + 64);
                else
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[2731], uX + 25, uY + 37 * i + 64);

                //GIMAGE2D::Display(&mGDATA->mUI_MAIN[4174], uX + 25, uY + 37 * i + 64);

                sprintf(tString, "%d", lv);
                tPosY = uY + 37 * i + 67;
                tPosX = uX + 61;
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
                sprintf(tString, "%d", mPLAY->mTribeInfo.mTribeVoteKillOtherTribe[mMYINFO->mUseAvatar.aTribe][i]);
                tPosX = uX + 159;
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
                sprintf(tString, "%s", mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i]);
                tPosX = uX + 249;
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
                sprintf(tString, "%d", mPLAY->mTribeInfo.mTribeVotePoint[mMYINFO->mUseAvatar.aTribe][i]);
                tPosX = uX + 611;
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
            }
        }
        tPosX = uX + 115;
        tPosY = uY + 440;
        switch ( mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe] )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                strcpy(tString, mMESSAGE->Return(742+mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe]));
                mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 3);
                break;
        }
        for ( i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; i++ )
        {
            if ( bIsClick[i] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[595], uX + 318, uY + 37 * i + 62);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[594], uX + 318, uY + 37 * i + 62, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[594], uX + 318, uY + 37 * i + 62);
            }
            if ( bIsClick[i + 20] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2343], uX + 456, uY + 37 * i + 62);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2342], uX + 456, uY + 37 * i + 62, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2342], uX + 456, uY + 37 * i + 62);
            }
        }
        if ( bIsClick[30] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[1604], uX + 593, uY + 435);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2386], uX + 593, uY + 435, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2386], uX + 593, uY + 435);
        }
        for ( i = 0; i < MAX_TRIBE_VOTE_AVATAR_NUM; ++i )
        {
            if ( strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], aEmptyChar) && mPLAY->mWorldInfo.mTribeVoteState[mMYINFO->mUseAvatar.aTribe] == 4 && !strcmp(mPLAY->mTribeInfo.mTribeVoteName[mMYINFO->mUseAvatar.aTribe][i], mPLAY->mTribeInfo.mTribeMaster[mMYINFO->mUseAvatar.aTribe]) )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2649], uX + 18, uY + 37 * i + 30);
        }
    }
}

BOOL TRIBEVOTEUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion TRIBEVOTEUI
