#include "H01_Platform.h"
#include "H07_GUI.h"

#pragma region PARTYUI

BOOL PARTYUI::Init( void )
{
    mActive = 0;
    return 1;
}

void PARTYUI::Free( void )
{
}

void PARTYUI::InitForEnterZone( void )
{
    Init();
}

void PARTYUI::Set( void )
{
    int i;

    if ( mUTIL->CheckInfiniteBattleZone() )
    {
        mBASICUI->Insert1(1352);
    }
    else if ( !strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
    {
        mBASICUI->Insert1(355);
    }
    else
    {
        mActive = 1;
        for ( i = 0; i < 3; ++i )
            bIsClick[i] = 0;
    }
}

void PARTYUI::Off( void )
{
    if ( mActive )
    {
        mActive = 0;
    }
}

BOOL PARTYUI::LBUTTONDOWN( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[397]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[397]);
    if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[398], uX + 87, uY + 56, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[0] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[400], uX + 87, uY + 110, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[1] = 1;
        result = 1;
    }
    else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[402], uX + 87, uY + 164, mX, mY) )
    {
        GSOUND::PlayClick();
        bIsClick[2] = 1;
        result = 1;
    }
    else
    {
        result = GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[397], uX, uY, mX, mY);
    }
    return result;
}

BOOL PARTYUI::LBUTTONUP( int mX, int mY )
{
    BOOL result;

    if ( !mActive )
        return 0;
    uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[397]);
    uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[397]);
    if ( bIsClick[0] )
    {
        bIsClick[0] = 0;
        if ( !GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[398], uX + 87, uY + 56, mX, mY) )
            return 1;
        if ( !strcmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
            goto LABEL_7;
        if ( !strcmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName))
        {
            mBASICUI->Insert1(362);
        }
        else
        {
            mCBOXUI->Set(11, mMESSAGE->Return(364), aEmptyChar);
            Off();
        }
        result = 1;
    }
    else if ( bIsClick[1] )
    {
        bIsClick[1] = 0;
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[400], uX + 87, uY + 100, mX, mY) )
        {
            if ( !_stricmp(mMYINFO->mUseAvatar.aPartyName[0], aEmptyChar))
            {
LABEL_7:
                mBASICUI->Insert1(355);
                return 1;
            }
            if ( !_stricmp(mMYINFO->mUseAvatar.aPartyName[0], mMYINFO->mUseAvatar.aName))
            {
                mCBOXUI->Set(12, mMESSAGE->Return(365), aEmptyChar);
                Off();
            }
            else
            {
                mBASICUI->Insert1(363);
            }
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
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[402], uX + 87, uY + 164, mX, mY) )
            Off();
        result = 1;
    }
    else
    {
        result = 0;
    }
    return result;
}

BOOL PARTYUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL PARTYUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL PARTYUI::KEYBOARD( void )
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
        else if ( mGXD->mKeyboardBufferedData[i].dwOfs == DIK_P )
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
        else if ( mGXD->mKeyboardBufferedData[j].dwOfs == DIK_P )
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

void PARTYUI::Draw( int mX, int mY )
{
    if ( mActive )
    {
        uX = GIMAGE2D::GetXScreen(&mGDATA->mUI_MAIN[397]);
        uY = GIMAGE2D::GetYScreen(&mGDATA->mUI_MAIN[397]);
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[397], uX, uY, mX, mY) )
            mPOINTER->Set(0);
        GIMAGE2D::Display(&mGDATA->mUI_MAIN[397], uX, uY);
        if ( bIsClick[0] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[399], uX + 87, uY + 56);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[398], uX + 87, uY + 56, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[398], uX + 87, uY + 56);
        }
        if ( bIsClick[1] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[401], uX + 87, uY + 110);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[400], uX + 87, uY + 110, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[400], uX + 87, uY + 110);
        }
        if ( bIsClick[2] )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[403], uX + 87, uY + 164);
        }
        else if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[402], uX + 87, uY + 164, mX, mY) )
        {
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[402], uX + 87, uY + 164);
        }
    }
}

BOOL PARTYUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion PARTYUI
