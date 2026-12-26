#include "H01_Platform.h"

#pragma region GAMEOPTION
void GAMEOPTION::InitValue( void )
{
    mParticleEffect = 1;
    mVisualArea = 2;
    mShadow = 1;
    bb = 1;
    mDisplayName = 1;
    mDisplayStat = 1;
    mSkillEffect = 1;
    mWarMode = 0;
    c = 1;
    mBrightness = 7;
    mSoundOption[0] = 100;
    mSoundOption[1] = 100;
    mSoundOption[2] = 1;
    mQSlotStyle = 2;
    mMetureMode = 1;
    mWhisperAccept = 1;
    mDuelAccept = 1;
    mTradeAccept = 1;
    mFriendAccept = 1;
    mTSAccept = 1;
    mPartyAccpet = 1;
    mGuildAccept = 1;
    mWarAccept = 1;
    mStellarEffect = 1;
}

BOOL GAMEOPTION::Init( void )
{
    Load();
    Save();
    return 1;
}

void GAMEOPTION::Free( void )
{
}

BOOL GAMEOPTION::Load( void )
{
    BOOL result;
    DWORD nReadBytes;
    HANDLE hFile;

    hFile = CreateFileA( "G02_GINFO\\001.BIN", 2147483648, 1u, 0, 3u, 128u, 0 );
    if ( hFile == INVALID_HANDLE_VALUE )
    {
        InitValue();
    }
    else if ( ReadFile(hFile, &mParticleEffect, 40u, &nReadBytes, 0) && nReadBytes == 40 && ReadFile(hFile, mSoundOption, 12u, &nReadBytes, 0) && nReadBytes == 12 && ReadFile(hFile, &mQSlotStyle, 40u, &nReadBytes, 0) && nReadBytes == 40 )
    {
        result = CloseHandle(hFile);
        if ( !result )
            InitValue();
    }
    else
    {
        CloseHandle(hFile);
        InitValue();
    }
    return result;
}

void GAMEOPTION::Save( void )
{
    DWORD nWriteBytes;
    HANDLE hFile;

    hFile = CreateFileA( "G02_GINFO\\001.BIN", GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL );
    if (hFile != INVALID_HANDLE_VALUE)
    {
        if (WriteFile(hFile, &mParticleEffect, 40u, &nWriteBytes, 0) && nWriteBytes == 40 && WriteFile(hFile, mSoundOption, 12u, &nWriteBytes, 0) && nWriteBytes == 12)
            WriteFile(hFile, &mQSlotStyle, 40u, &nWriteBytes, 0);
        CloseHandle(hFile);
    }
}

