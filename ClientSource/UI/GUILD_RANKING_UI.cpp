#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region GUILD_RANKING_UI

BOOL GUILD_RANKING_UI::Init( void )
{
    mActive = 0;
    memset(mGuildName, 0, sizeof(mGuildName));
    return 1;
}

void GUILD_RANKING_UI::Free( void )
{
}

void GUILD_RANKING_UI::InitForEnterZone( void )
{
    Init();
}

void GUILD_RANKING_UI::Set( void )
{
}

void GUILD_RANKING_UI::Off( void )
{
    if ( mActive )
        mActive = FALSE;
}

BOOL GUILD_RANKING_UI::LBUTTONDOWN( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3501]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3501]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 385, uY + 6, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick = 1;
    }
    return 1;
}

BOOL GUILD_RANKING_UI::LBUTTONUP( int mX, int mY )
{
    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3501]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3501]);
    if ( !bIsClick )
        return 0;
    bIsClick = 0;
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 385, uY + 6, mX, mY) )
        Off();
    return 1;
}

BOOL GUILD_RANKING_UI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL GUILD_RANKING_UI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL GUILD_RANKING_UI::KEYBOARD( void )
{
    return 0;
}

void GUILD_RANKING_UI::Draw( int mX, int mY )
{
    char tString[1000];
    int tPosX, tPosY = 80;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3501]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3501]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3501], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3501], uX, uY);
        strcpy(tString, mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][0]);
        tPosX = uX + 122;
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (uY + 80), 1);

        strcpy(tString, mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][1]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (uY + 113), 1);

        strcpy(tString, mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][2]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (uY + 146), 1);

        strcpy(tString, mPLAY->mWorldInfo.mFourGuildName[mMYINFO->mUseAvatar.aTribe][3]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (uY + 179), 1);

        tPosX = uX + 313;
        strcpy(tString, mGuildName[0]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        strcpy(tString, mGuildName[1]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        strcpy(tString, mGuildName[2]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        strcpy(tString, mGuildName[3]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        strcpy(tString, mGuildName[4]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        strcpy(tString, mGuildName[5]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        strcpy(tString, mGuildName[6]);
        mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, (tPosY + uY), 1);

        tPosY += 33;
        if ( bIsClick )
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 385, uY + 6);
    }
}

BOOL GUILD_RANKING_UI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

BOOL GUILD_RANKING_UI::IsChallengeGuildName( int tChallengeIndex, char tGuildName[MAX_GUILD_NAME_LENGTH] )
{
    int index01;

    if ( tChallengeIndex < 1 || tChallengeIndex > 7 )
        return 0;
    for ( index01 = 0; index01 < tChallengeIndex; index01++ )
    {
        if ( !strcmp(mGuildName[index01], tGuildName) )
            return 1;
    }
    return 0;
}

void GUILD_RANKING_UI::SetChallengeGuildName( int tChallengeIndex, char tGuildName[MAX_GUILD_NAME_LENGTH] )
{
    if ( tChallengeIndex >= 0 && tChallengeIndex <= 6 )
        strcpy(mGuildName[tChallengeIndex], tGuildName);
}

#pragma endregion GUILD_RANKING_UI
