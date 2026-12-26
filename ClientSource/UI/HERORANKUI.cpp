#include "H01_Platform.h"
#include "H07_GUI.h"


#pragma region HERORANKUI

BOOL HERORANKUI::Init( void )
{
    mActive = FALSE;
	return TRUE;
}

void HERORANKUI::Free( void )
{
}

void HERORANKUI::InitForEnterZone( void )
{
    HERORANKUI::Init();
}

void HERORANKUI::Set( void )
{
    int i;

    mActive = 1;
    for (i = 0; i < 2; ++i)
        bIsClick[i] = 0;
    if ( mPLAY->mAVATAR_OBJECT[0].mUpdateTime3 <= 0.0f )
    {
        mPLAY->mAVATAR_OBJECT[0].mUpdateTime3 = 10.0f;
       mTRANSFER->T_HERORANK_INFO_SEND();
    }
}

void HERORANKUI::Off()
{
    if ( mActive )
        mActive = 0;
}

BOOL HERORANKUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result = 1;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3709]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3709]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 724, uY + 6, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3710], uX + 312, uY + 441, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL HERORANKUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3709]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3709]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[298], uX + 724, uY + 6, mX, mY) )
            HERORANKUI::Off();
        result = 1;
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3710], uX + 312, uY + 441, mX, mY) )
           mTRANSFER->T_HEROREWARD_SEND();
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL HERORANKUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL HERORANKUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL HERORANKUI::KEYBOARD( void )
{
    return 0;
}

void HERORANKUI::Draw( int mX, int mY )
{
    char tString[1000];
    int i;
    int tPosX, tPosY;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[3709]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[3709]);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[3709], uX, uY);

        //pre
        for (i = 0; i < MAX_HERO_RANK_AVATAR_NUM; i++)
        {
            sprintf( tString, "%s", mPLAY->mHeroPre.hName[mMYINFO[0].mUseAvatar.aTribe][i] );
            tPosY = uY + 33 * i + 112;
            tPosX = uX + 123;
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        }
        for (i = 0; i < MAX_HERO_RANK_AVATAR_NUM; i++)
        {
            sprintf(tString, "%d", mPLAY->mHeroPre.hPoint[mMYINFO[0].mUseAvatar.aTribe][i] );
            tPosY = uY + 33 * i + 112;
            tPosX = uX + 282;
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        }

        //cur
        for (i = 0; i < MAX_HERO_RANK_AVATAR_NUM; i++)
        {
            sprintf( tString, "%s", mPLAY->mHeroCur.hName[mMYINFO[0].mUseAvatar.aTribe][i] );
            tPosY = uY + 33 * i + 112;
            tPosX = uX + 495;
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        }
        for (i = 0; i < MAX_HERO_RANK_AVATAR_NUM; i++)
        {
            sprintf(tString, "%d", mPLAY->mHeroCur.hPoint[mMYINFO[0].mUseAvatar.aTribe][i] );
            tPosY = uY + 33 * i + 112;
            tPosX = uX + 654;
            mUTIL->DrawFont2D(tString, tPosX - mUTIL->ReturnStringLength(tString) / 2, tPosY, 1);
        }

        if (bIsClick[0])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[298], uX + 724, uY + 6);
        if (bIsClick[1])
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[3710], uX + 312, uY + 441);
    }
}

BOOL HERORANKUI::DrawForRollover( int mX, int mY )
{
    if ( !mActive )
        return 0;
    if ( bIsClick[1] || !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[3711], uX + 312, uY + 441, mX, mY) )
        return 0;
    GIMAGE2D::Display(&mGDATA->mUI_MAIN[3711], uX + 312, uY + 441);
    return 1;
}

#pragma endregion HERORANKUI
