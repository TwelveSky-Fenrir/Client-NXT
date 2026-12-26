#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region RANK_BUFF_UI

BOOL RANK_BUFF_UI::Init( void )
{
    mActive = FALSE;
    return TRUE;
}

void RANK_BUFF_UI::Free( void )
{
}

void RANK_BUFF_UI::InitForEnterZone( void )
{
    Init();
}

void RANK_BUFF_UI::Set( void )
{
    int i;

    mActive = 1;
    for ( i = 0; i < 9; i++ )
        bIsClick[i] = 0;
    mRankBuffType = mMYINFO->mUseAvatar.aRankBuffType;
    if ( mRankBuffType )
        bIsClick[mRankBuffType + 1] = 1;
}

void RANK_BUFF_UI::Off( void )
{
    if ( mActive )
        mActive = FALSE;
}

BOOL RANK_BUFF_UI::LBUTTONDOWN( int mX, int mY )
{
    int i;
    int j;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3542]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3542]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 47, uY + 257, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 149, uY + 257, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
    else
    {
        for ( i = 0; i < 7; i++ )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[713], uX + 183, uY + 24 * i + 79, mX, mY) )
                break;
        }
        if ( i == 7 )
            return 1;
        for ( j = 2; j < 9; j++ )
            bIsClick[j] = 0;
        GSOUND::PlayClick();
        bIsClick[i + 2] = 1;
        mRankBuffType = i + 1;
    }
    return TRUE;
}

BOOL RANK_BUFF_UI::LBUTTONUP( int mX, int mY )
{
    BOOL result = FALSE;
    BOOL okRank = FALSE;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3542]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3542]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if (!GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 47, uY + 257, mX, mY))
            return TRUE;

        if (!mMYINFO->mMoveZoneState && !mMYINFO->mCheckSendItemPacket)
        {
#ifdef USE_RANK_POINT
            switch (mRankBuffType)
            {
            case 0:
                mBASICUI->Insert1(2106);
                return 1;
            case 1:
                if (mMYINFO->mUseAvatar.aRankPoint >= 100)
                    okRank = TRUE;
                break;
            case 2:
                if (mMYINFO->mUseAvatar.aRankPoint >= 300)
                    okRank = TRUE;
                break;
            case 3:
                if (mMYINFO->mUseAvatar.aRankPoint >= 600)
                    okRank = TRUE;
                break;
            case 4:
                if (mMYINFO->mUseAvatar.aRankPoint >= 1000)
                    okRank = TRUE;
                break;
            case 5:
                if (mMYINFO->mUseAvatar.aRankPoint >= 1500)
                    okRank = TRUE;
                break;
            case 6:
                if (mMYINFO->mUseAvatar.aRankPoint >= 2100)
                    okRank = TRUE;
                break;
            case 7:
                if (mMYINFO->mUseAvatar.aRankPoint >= 3000)
                    okRank = TRUE;
                break;
            default:
                return result;
            }
#else
            int stoneCount = mPLAY->ReturnSymbolNumNoMon(mMYINFO->mUseAvatar.aTribe);
            switch (mRankBuffType)
            {
            case 0:
                mBASICUI->Insert1(2106);
                return 1;
            case 1:
                if (stoneCount >= 1)
                    okRank = TRUE;
                break;
            case 2:
            case 3:
                if (stoneCount >= 2)
                    okRank = TRUE;
            case 4:
            case 5:
                if (stoneCount >= 3)
                    okRank = TRUE;
                break;
            case 6:
            case 7:
                if (stoneCount >= 4)
                    okRank = TRUE;
                break;
            default:
                return result;
            }
#endif // USE_RANK_POINT
            if (!okRank)
                mBASICUI->Insert1(2085);
            else
            {
                mTRANSFER->T_RANK_BUFF_SEND(mRankBuffType);
                Off();
            }
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 149, uY + 257, mX, mY) )
            Off();
        result = TRUE;
    }
    return result;
}

BOOL RANK_BUFF_UI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL RANK_BUFF_UI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL RANK_BUFF_UI::KEYBOARD( void )
{
    return 0;
}

void RANK_BUFF_UI::Draw( int mX, int mY )
{
    int i;

    if (!mActive)
        return;

    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3542]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3542]);
    if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3542], uX, uY, mX, mY))
        mPOINTER->Set(0);
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3542], uX, uY);
    if (bIsClick[0])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[10], uX + 47, uY + 257);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[9], uX + 47, uY + 257, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[9], uX + 47, uY + 257);
    }
    if (bIsClick[1])
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[13], uX + 149, uY + 257);
    }
    else if (GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[12], uX + 149, uY + 257, mX, mY))
    {
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[12], uX + 149, uY + 257);
    }
    for (i = 0; i < 7; i++)
    {
        if (bIsClick[i + 2])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[713], uX + 183, uY + 24 * i + 79);
    }
}

BOOL RANK_BUFF_UI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

#pragma endregion RANK_BUFF_UI
