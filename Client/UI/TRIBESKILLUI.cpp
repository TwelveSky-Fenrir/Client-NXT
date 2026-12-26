#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region TRIBESKILLUI

BOOL TRIBESKILLUI::Init( void )
{
    mActive = 0;
    return 1;
}

void TRIBESKILLUI::Free( void )
{
}

void TRIBESKILLUI::InitForEnterZone( void )
{
    TRIBESKILLUI::Init();
}

void TRIBESKILLUI::Set( void )
{
    int i;

    if ( mMAIN->mWorldIndex == 40 )
    {
        mBASICUI->Insert1(110);
    }
    else if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( mPLAY->ReturnTribeRole(mMYINFO->mUseAvatar.aName, mMYINFO->mUseAvatar.aTribe) == 1 )
    {
        if ( mPLAY->mWorldInfo.mTribePoint[0] > 100 && mPLAY->mWorldInfo.mTribePoint[1] > 100 && mPLAY->mWorldInfo.mTribePoint[2] > 100 && mPLAY->mWorldInfo.mTribePoint[3] > 100 )
        {
            int iMinTribe = mPLAY->ReturnSmallTribe();
            if ( iMinTribe == mMYINFO->mUseAvatar.aTribe )
            {
                if ( 100 * mPLAY->mWorldInfo.mTribePoint[iMinTribe] / (mPLAY->mWorldInfo.mTribePoint[3] + mPLAY->mWorldInfo.mTribePoint[2] + mPLAY->mWorldInfo.mTribePoint[1] + mPLAY->mWorldInfo.mTribePoint[0]) < 20 )
                {
                    if ( mPLAY->mWorldInfo.mTribeSymbolBattle == 1 )
                    {
                        mActive = 1;
                        for ( i = 0; i < ARRAYSIZE(bIsClick); i++ )
                            bIsClick[i] = 0;
                        mTribeSkillSort = -1;
                    }
                    else
                    {
                        mBASICUI->Insert1(937);
                    }
                }
                else
                {
                    mBASICUI->Insert1(1770);
                }
            }
            else
            {
                mBASICUI->Insert1(360);
            }
        }
        else
        {
            mBASICUI->Insert1(635);
        }
    }
    else
    {
        mBASICUI->Insert1(935);
    }
}

void TRIBESKILLUI::Off( void )
{
    if ( mActive )
        mActive = FALSE;
}

BOOL TRIBESKILLUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2800]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2800]);
    if ( mX <= uX + 54 || mX >= uX + 104 || mY <= uY + 59 || mY >= uY + 109 )
    {
        if ( mX <= uX + 54 || mX >= uX + 104 || mY <= uY + 128 || mY >= uY + 178 )
        {
            if ( mX <= uX + 54 || mX >= uX + 104 || mY <= uY + 197 || mY >= uY + 247 )
            {
                if ( mX <= uX + 54 || mX >= uX + 104 || mY <= uY + 266 || mY >= uY + 316 )
                {
                    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2801], uX + 45, uY + 18, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[0] = 1;
                        result = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2803], uX + 143, uY + 18, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[1] = 1;
                        result = 1;
                    }
                    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 240, uY + 6, mX, mY) )
                    {
                        GSOUND::PlayClick();
                        bIsClick[2] = 1;
                        result = 1;
                    }
                    else
                    {
                        result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2800], uX, uY, mX, mY);
                    }
                }
                else
                {
                    GSOUND::PlayClick();
                    mTribeSkillSort = 3;
                    result = 1;
                }
            }
            else
            {
                GSOUND::PlayClick();
                mTribeSkillSort = 2;
                result = 1;
            }
        }
        else
        {
            GSOUND::PlayClick();
            mTribeSkillSort = 1;
            result = 1;
        }
    }
    else
    {
        GSOUND::PlayClick();
        mTribeSkillSort = 0;
        result = 1;
    }
    return result;
}

BOOL TRIBESKILLUI::LBUTTONUP( int mX, int mY )
{
    int tTribeSkillIndex;
    BYTE tData[MAX_TRIBE_WORK_SIZE];

    if ( !mActive )
        return FALSE;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2800]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2800]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2801], uX + 45, uY + 18, mX, mY) )
            return TRUE;
        if ( mTribeSkillSort == -1 )
        {
            mBASICUI->Insert1(938);
            return TRUE;
        }

        if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
            return TRUE;

        tTribeSkillIndex = mTribeSkillSort + 1;
        CopyMemory(tData, &tTribeSkillIndex, 4);
        mTRANSFER->T_TRIBE_WORK_SEND(5, tData);
        return TRUE;
    }
    if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2803], uX + 143, uY + 18, mX, mY) )
        {
            if ( mMYINFO->mMoveZoneState || mMYINFO->mCheckSendItemPacket )
                return TRUE;

            tTribeSkillIndex = 0;
            CopyMemory(tData, &tTribeSkillIndex, 4);
            mTRANSFER->T_TRIBE_WORK_SEND(5, tData);
            return TRUE;
        }
    }
    else if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 240, uY + 6, mX, mY) )
            TRIBESKILLUI::Off();
    }
    else
    {
        return FALSE;
    }
    return TRUE;
}

BOOL TRIBESKILLUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL TRIBESKILLUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL TRIBESKILLUI::KEYBOARD( void )
{
    return 0;
}

void TRIBESKILLUI::Draw( int mX, int mY )
{
    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2800]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2800]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2800], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[2800], uX, uY);
        if ( !mTribeSkillSort )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2809], uX + 54, uY + 59);
        if ( mTribeSkillSort == 1 )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2810], uX + 54, uY + 128);
        if ( mTribeSkillSort == 2 )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2811], uX + 54, uY + 197);
        if ( mTribeSkillSort == 3 )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2812], uX + 54, uY + 266);
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2802], uX + 45, uY + 18);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2801], uX + 45, uY + 18, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2801], uX + 45, uY + 18);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2804], uX + 143, uY + 18);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2803], uX + 143, uY + 18, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2803], uX + 143, uY + 18);
        }
        if ( bIsClick[2] )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 240, uY + 6);
    }
}

BOOL TRIBESKILLUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion TRIBESKILLUI
