#include "H01_Platform.h"
#include "H07_GUI.h"
#include "H090_Img.h"


#pragma region AUTOCHECKUI

BOOL AUTOCHECKUI::Init( void )
{
    mActive = 0;
    mDATA.Init();
    return 1;
}

void AUTOCHECKUI::Free( void )
{
    mDATA.Free();
}

void AUTOCHECKUI::InitForEnterZone( void )
{
    mActive = 0;
    mDATA.Free();
}

void AUTOCHECKUI::Set( DWORD nWriteSize, LPCVOID lpBuffer )
{
    DWORD nWriteBytes;
    HANDLE hFile;

    hFile = CreateFileA( "TEMP.IMG", GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
    if ( hFile != INVALID_HANDLE_VALUE )
    {
        if ( WriteFile(hFile, lpBuffer, nWriteSize, &nWriteBytes, 0) && nWriteBytes == nWriteSize )
        {
            if ( CloseHandle(hFile) && mDATA.Load( "TEMP.IMG") )
            {
                mActive = 1;
                mLastUsedTime = mApp->hPresentElapsedSeconds;
            }
        }
        else
        {
            CloseHandle(hFile);
        }
        DeleteFileA("TEMP.IMG");
    }
}

void AUTOCHECKUI::Off( void )
{
    if ( mActive )
    {
        mActive = 0;
        mDATA.Free();
    }
}

BOOL AUTOCHECKUI::LBUTTONDOWN( int mX, int mY )
{
    int i;

    if ( !mActive )
        return 0;
    for ( i = 0; i < 10; ++i )
    {
        if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[i + 2131], 35 * i + 38, 126, mX, mY) )
        {
            GSOUND::PlayClick();
            mTRANSFER->T_AUTO_CHECK_ASK_RECV(i);
            Off();
            return 1;
        }
    }
    return GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2130], 0, 0, mX, mY);
}

BOOL AUTOCHECKUI::LBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL AUTOCHECKUI::RBUTTONDOWN( int mX, int mY )
{
    return 0;
}

BOOL AUTOCHECKUI::RBUTTONUP( int mX, int mY )
{
    return 0;
}

BOOL AUTOCHECKUI::KEYBOARD( void )
{
    return 0;
}

void AUTOCHECKUI::Draw( int mX, int mY )
{
    char tString[1000];
    int i;

    if ( mActive )
    {
        if ( mApp->hPresentElapsedSeconds - mLastUsedTime <= 60.0f )
        {
            if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[2130], 0, 0, mX, mY) )
                mPOINTER->Set(0);
            GIMAGE2D::Display(&mGDATA->mUI_MAIN[2130], 0, 0);
            mDATA.Draw( 28, 79, 0, 0, 0, 0, 0);
            sprintf(tString, "%.0f", 60.0f - (mApp->hPresentElapsedSeconds - mLastUsedTime));
            mUTIL->DrawFont2D(tString, 111 - mUTIL->ReturnStringLength(tString), 60, 3);
            for ( i = 0; i < 10; ++i )
            {
                if ( GIMAGE2D::CheckIn(&mGDATA->mUI_MAIN[i + 2131], 35 * i + 38, 126, mX, mY) )
                    GIMAGE2D::Display(&mGDATA->mUI_MAIN[i + 2131], 35 * i + 38, 126);
            }
        }
        else
        {
            Off();
        }
    }
}

BOOL AUTOCHECKUI::DrawForRollover( int mX, int mY )
{
    return 0;
}

#pragma endregion AUTOCHECKUI
