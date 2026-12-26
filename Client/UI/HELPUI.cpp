#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region HELPUI

BOOL HELPUI::Init( void )
{
    mActive = 0;
    return 1;
}

void HELPUI::Free( void )
{
}

void HELPUI::InitForEnterZone( void )
{
    Init();
    if ( !mMYINFO->mPreviousZoneNumber )
        mHelpIndex = 0;
}

void HELPUI::Set( void )
{
    int i;

    if ( mMYINFO->mCheckHelpConditionEffect )
    {
        mMYINFO->mCheckHelpConditionEffect = 0;
        mHelpIndex = mMYINFO->mHelpConditionEffectIndex;
    }
    GSOUND::Play(&mGDATA->mSOUND_05[212], 0, 100, 1);
    mActive = 1;
    mSActive = 1;
    f1 = mApp->hPresentElapsedSeconds;
    a2 = 0;
    for ( i = 0; i < 6; ++i )
        bIsClick[i] = 0;
    if ( !mHelpIndex )
        mHelpIndex = mHELP->ReturnFirstHelpIndex(mMYINFO->mUseAvatar.aTribe);
    mEDITBOX->Set(0);
    SetWindowTextA(mEDITBOX->mDATA[5], aEmptyChar);
}

void HELPUI::Off( void )
{
    if ( mActive )
    {
        GSOUND::Play(&mGDATA->mSOUND_05[212], 0, 100, 1);
        mSActive = 0;
        a2 = 1;
        f3 = mApp->hPresentElapsedSeconds;
        if ( mEDITBOX->mDataIndex == 6 )
            mEDITBOX->Set(0);
    }
}

BOOL HELPUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    if ( mSActive )
        return 1;
    if ( a2 )
        return 1;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2028]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2028]);
    if ( mX <= mEDITBOX->mEditBoxInfo[5][0] || mX >= mEDITBOX->mEditBoxInfo[5][2] || mY <= mEDITBOX->mEditBoxInfo[5][1] || mY >= mEDITBOX->mEditBoxInfo[5][3] )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2008], uX + 122, uY + 141, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[0] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 142, uY + 141, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[1] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 240, uY + 141, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[2] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2009], uX + 260, uY + 141, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[3] = 1;
            result = 1;
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2029], uX + 853, uY + 141, mX, mY) )
        {
            GSOUND::PlayClick();
            bIsClick[4] = 1;
            result = 1;
        }
        else
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2004], uX + 394, uY + 627, mX, mY) )
            {
                GSOUND::PlayClick();
                bIsClick[5] = 1;
            }
            result = 1;
        }
    }
    else
    {
        mEDITBOX->Set(6);
        SetWindowTextA(mEDITBOX->mDATA[5], aEmptyChar);
        result = 1;
    }
    return result;

}

BOOL HELPUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;
    int i;
    int j;
    HELP_INFO *v9;

    if ( !mActive )
        return 0;
    if ( mSActive )
        return 1;
    if ( a2 )
        return 1;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2028]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2028]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2008], uX + 122, uY + 141, mX, mY) )
        {
            v9 = mHELP->Search(mHelpIndex);
            if ( v9 )
                GIMAGE2D::Free(&mGDATA->mUI_HELP[v9->h2DImage - 1]);
            for ( i = 0; i < 5; ++i )
                mHelpIndex = mHELP->ReturnPreviousHelpIndex( mMYINFO->mUseAvatar.aTribe, mHelpIndex );
            result = 1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2006], uX + 142, uY + 141, mX, mY) )
        {
            v9 = mHELP->Search(mHelpIndex);
            if ( v9 )
                GIMAGE2D::Free(&mGDATA->mUI_HELP[v9->h2DImage - 1]);
            mHelpIndex = mHELP->ReturnPreviousHelpIndex(mMYINFO->mUseAvatar.aTribe, mHelpIndex);
            result = 1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[2] )
    {
        bIsClick[2] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2007], uX + 240, uY + 141, mX, mY) )
        {
            v9 = mHELP->Search(mHelpIndex);
            if ( v9 )
                GIMAGE2D::Free(&mGDATA->mUI_HELP[v9->h2DImage - 1]);
            mHelpIndex = mHELP->ReturnNextHelpIndex(mMYINFO->mUseAvatar.aTribe, mHelpIndex);
            result = 1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[3] )
    {
        bIsClick[3] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2009], uX + 260, uY + 141, mX, mY) )
        {
            v9 = mHELP->Search(mHelpIndex);
            if ( v9 )
                GIMAGE2D::Free(&mGDATA->mUI_HELP[v9->h2DImage - 1]);
            for ( j = 0; j < 5; ++j )
                mHelpIndex = mHELP->ReturnNextHelpIndex(mMYINFO->mUseAvatar.aTribe, mHelpIndex);
            result = 1;
        }
        else
        {
            result = 1;
        }
    }
    else if ( bIsClick[4] )
    {
        bIsClick[4] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2029], uX + 853, uY + 141, mX, mY) )
            ProcessForSearchHelp();
        result = 1;
    }
    else if ( bIsClick[5] )
    {
        bIsClick[5] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2004], uX + 394, uY + 627, mX, mY) )
            Off();
        result = 1;
    }
    else
    {
        result = 1;
    }
    return result;
}

BOOL HELPUI::RBUTTONDOWN( int mX, int mY )
{
    return mActive;
}

BOOL HELPUI::RBUTTONUP( int mX, int mY )
{
    return mActive;
}

BOOL HELPUI::KEYBOARD( void )
{
    DWORD i;

    if ( mActive )
        return 0;
    if ( mMAIN->mMainMode != 6 || mMAIN->mSubMode != 4 )
        return 0;
    for ( i = 0; i < mGXD->mKeyboardBufferedDataNum && (mGXD->mKeyboardBufferedData[i].dwData & 0x80) == 0; ++i )
        ;
    if ( i == mGXD->mKeyboardBufferedDataNum )
        return 0;
    if ( mGXD->mKeyboardBufferedData[i].dwOfs != DIK_H )
        return 0;
    mUI->OffAllSubUI(1);
    Set();
    return 1;
}

void HELPUI::Draw( int mX, int mY )
{
    char tString[1000];
    HELP_INFO *v15;
    int v16;

    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[2028]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[2028]);
        mPOINTER->Set(0);
        if ( mSActive )
        {
            v16 = int((mApp->hPresentElapsedSeconds - f1) * 30.0f) + 2019;
            if ( v16 > 2028 )
            {
                mSActive = 0;
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2019]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2020]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2021]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2022]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2023]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2024]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2025]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2026]);
                GIMAGE2D::Free(&mGDATA->mUI_MAIN[2027]);
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2028], uX, uY);
                return;
            }
            goto LABEL_5;
        }
        if ( a2 )
        {
            v16 = 2028 - int((mApp->hPresentElapsedSeconds - f3) * 30.0f);
            if ( v16 >= 2019 )
            {
LABEL_5:
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[v16], uX, uY);
                return;
            }
            a2 = 0;
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2019]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2020]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2021]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2022]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2023]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2024]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2025]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2026]);
            GIMAGE2D::Free(&mGDATA->mUI_MAIN[2027]);
            mActive = 0;
        }
        else
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2028], uX, uY);
            v15 = mHELP->Search(mHelpIndex);
            if ( v15 )
            {
                GIMAGE2D::Display(&mGDATA->mUI_SKILLINFO[v15->h2DImage + 149], uX + 122, uY + 125);
                sprintf(tString, "%d / %d", mHELP->ReturnPresentHelpNum(mMYINFO->mUseAvatar.aTribe, mHelpIndex), mHELP->ReturnMaxHelpNum(mMYINFO->mUseAvatar.aTribe));
                mUTIL->DrawFont2D(tString, (uX + 200) - mUTIL->ReturnStringLength(tString) / 2, (uY + 143), 1);
            }
            GetWindowTextA(mEDITBOX->mDATA[5], tString, 1000);
            mUTIL->DrawFont2D(tString, uX + 691, uY + 145, 1);
            if ( mEDITBOX->mDataIndex == 6 )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[43], uX + mUTIL->ReturnStringLength(tString) + 692, (uY + 145));
            }
            if ( bIsClick[0] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2008], uX + 122, uY + 141);
            if ( bIsClick[1] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2006], uX + 142, uY + 141);
            if ( bIsClick[2] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2007], uX + 240, uY + 141);
            if ( bIsClick[3] )
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2009], uX + 260, uY + 141);
            if ( bIsClick[4] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2030], uX + 853, uY + 141);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2029], uX + 853, uY + 141, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2029], uX + 853, uY + 141);
            }
            if ( bIsClick[5] )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2005], uX + 394, uY + 627);
            }
            else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2004], uX + 394, uY + 627, mX, mY) )
            {
                GIMAGE2D::Display(&mGDATA->mUI_MAIN[2004], uX + 394, uY + 627);
            }
        }
    }
}

BOOL HELPUI::DrawForRollover( int mX, int mY )
{
    return mActive;
}

void HELPUI::ProcessForSearchHelp( void )
{
    HELP_INFO *v2;
    char tString[1000];
    HELP_INFO *v4;

    if ( GetWindowTextA(mEDITBOX->mDATA[5], tString, sizeof(tString)) )
    {
        v2 = mHELP->Search2(mMYINFO->mUseAvatar.aTribe, tString);
        if ( v2 )
        {
            mEDITBOX->Set(0);
            v4 = mHELP->Search(mHelpIndex);
            if ( v4 )
                GIMAGE2D::Free(&mGDATA->mUI_HELP[v4->h2DImage - 1]);
            mHelpIndex = v2->hIndex;
        }
        else
        {
            SetWindowTextA(mEDITBOX->mDATA[5], aEmptyChar);
        }
    }
}

#pragma endregion HELPUI
