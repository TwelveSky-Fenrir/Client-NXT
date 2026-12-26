#include "H01_Platform.h"
#include "H099_LoaderThread.h"

#ifndef USE_GMOTION_THREAD
#define EnterCriticalSection(...)
#define LeaveCriticalSection(...)
#endif

GMOTION::GMOTION( void )
{
    mCheckValidState = FALSE;
	mFastLoad = FALSE;
    mDATA.Init();
    InitializeCriticalSection( &mLock );
}

GMOTION::~GMOTION( void )
{
    DeleteCriticalSection( &mLock );
}

void GMOTION::Init( int tValue01, int tValue02, int tValue03, int tValue04, int tValue05 )
{
    switch ( tValue01 )
    {
    case 1:
        mCheckFrameNum = TRUE;
        if ( tValue05 == 120 )
            sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\001\\C%03d%03d011.MOTION", tValue02 + 3 * tValue03 + 7, tValue04 + 1 );
        else
            sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\001\\C%03d%03d%03d.MOTION", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        mFrameNum = mPLAY->ReturnCharacterFrameNum(&mFileName[26]);
		mFastLoad = IsFastLoadFile();
        if (mFastLoad)
            Load( 1 );
        break;
    case 2:
        mCheckFrameNum = FALSE;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\002\\N%03d001%03d.MOTION", tValue02 + 1, tValue03 + 1 );
        mFrameNum = 0;
        break;
    case 3:
        mCheckFrameNum = 1;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\003\\M%03d001%03d.MOTION", tValue02 + 1, tValue03 + 1 );
        mFrameNum = mPLAY->ReturnMonsterFrameNum(&mFileName[26]);
        break;
    case 4:
        mCheckFrameNum = FALSE;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\004\\P%03d%03d%03d.MOTION", tValue02 + 1, tValue03 + 1, tValue04 + 1 );
        mFrameNum = 0;
        break;
    case 5:
        mCheckFrameNum = FALSE;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\005\\F%03d001%03d.MOTION", tValue02 + 1, tValue03 + 1 );
        mFrameNum = 0;
        break;
    case 6:
        mCheckFrameNum = FALSE;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\006\\X%03d%03d%03d.MOTION", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        mFrameNum = 0;
        break;
    case 28://2.8 Npc
        mCheckFrameNum = FALSE;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\002_28\\N%03d001%03d.MOTION", tValue02 + 1, tValue03 + 1 );
        mFrameNum = 0;
        break;
    case 4028://2.8 Pet
        mCheckFrameNum = FALSE;
        sprintf( mFileName, "G03_GDATA\\D03_GMOTION\\004_28\\P%03d%03d%03d.MOTION", tValue02 + 1, tValue03 + 1, tValue04 + 1 );
        mFrameNum = 0;
        break;
    default:
        mCheckFrameNum = FALSE;
        strcpy( mFileName, aEmptyChar );
        mFrameNum = 0;
        break;
    }
}

void GMOTION::Free( void )
{
    EnterCriticalSection( &mLock );
    mCheckValidState = FALSE;
    mDATA.Free();
    LeaveCriticalSection( &mLock );
}

BOOL GMOTION::Load( BOOL tLoadSort )
{
    if ( mCheckFrameNum )
    {
        if ( mFrameNum < 1 )
            return 0;
        if ( tLoadSort )
        {
            EnterCriticalSection(&mLock);
            if ( mCheckValidState )
            {
                mLastUsedTime = mApp->hPostSecondsForLogic;
                LeaveCriticalSection( &mLock );
                return 1;
            }
            if ( !mDATA.Load( mFileName, 0 ) )
            {
                mApp->hAbortProgram = 1;
                LeaveCriticalSection( &mLock );
                return 0;
            }
            if ( mDATA.mFrameNum != mFrameNum )
            {
                mApp->hAbortProgram = 1;
                LeaveCriticalSection( &mLock );
                return 0;
            }
            mCheckValidState = TRUE;
            mLastUsedTime = mApp->hPostSecondsForLogic;
            LeaveCriticalSection( &mLock );
            return 1;
        }
        #ifdef USE_GMOTION_THREAD
        else
        {
            return CMotionLoaderThread__PushJob( this );
        }
        #endif
    }

    #ifdef USE_GMOTION_THREAD
    if ( !tLoadSort )
        return CMotionLoaderThread__PushJob( this );
    #endif

    EnterCriticalSection( &mLock );
    if ( mCheckValidState )
    {
        mLastUsedTime = mApp->hPostSecondsForLogic;
        LeaveCriticalSection( &mLock );
        return 1;
    }
    if ( !mDATA.Load( mFileName, 0 ) )
    {
        LeaveCriticalSection( &mLock );
        return 0;
    }
    mCheckValidState = TRUE;
    mLastUsedTime = mApp->hPostSecondsForLogic;
    LeaveCriticalSection( &mLock );
    return 1;
}

void GMOTION::ProcessForMemory( float tPresentTime, float tValidTimeLength )
{
    if ( !mCheckValidState )
        return;
    if (mFastLoad)
        return;
	if( ( tPresentTime - mLastUsedTime ) > tValidTimeLength )
        Free();
}

int GMOTION::GetTotalFrameNum( BOOL tLoadSort )
{
    if ( !mCheckValidState && !Load( tLoadSort ) )
        return 0;
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    return mDATA.mFrameNum;
}

BOOL GMOTION::UseForSObject( BOOL tLoadSort )
{
    if ( !mCheckValidState && !Load( tLoadSort ) )
        return FALSE;
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    return TRUE;
}

TW2AddIn::MOTION2_FOR_GXD* GMOTION::GetMotionPointer( BOOL tLoadSort )
{
    if ( !mCheckValidState && !Load( tLoadSort ) )
        return 0;
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    return &mDATA;
}

void GMOTION::SetUsedTime( float tPresentTime )
{
    mCheckValidState = TRUE;
    mLastUsedTime = tPresentTime;
}

BOOL GMOTION::IsFastLoadFile( void )
{
	char tNewFileName[100];
	ZeroMemory(tNewFileName, 100);
	memcpy(tNewFileName, &mFileName[27], 9);

	int tFileNameInt = atoi(tNewFileName);
	switch (tFileNameInt)
	{
	case 1004047: return TRUE;
	case 1004048: return TRUE;
	case 1004070: return TRUE;
	case 1004071: return TRUE;
	case 1004086: return TRUE;
	case 1004087: return TRUE;
	case 1006049: return TRUE;
	case 1006050: return TRUE;
	case 1006051: return TRUE;
	case 1006052: return TRUE;
	case 1006053: return TRUE;
	case 1006054: return TRUE;
	case 1006072: return TRUE;
	case 1006073: return TRUE;
	case 1006088: return TRUE;
	case 1006089: return TRUE;
	case 1008055: return TRUE;
	case 1008056: return TRUE;
	case 1008057: return TRUE;
	case 1008058: return TRUE;
	case 1008059: return TRUE;
	case 1008060: return TRUE;
	case 1008074: return TRUE;
	case 1008075: return TRUE;
	case 1008090: return TRUE;
	case 1008091: return TRUE;
	case 2004047: return TRUE;
	case 2004048: return TRUE;
	case 2004070: return TRUE;
	case 2004071: return TRUE;
	case 2004086: return TRUE;
	case 2004087: return TRUE;
	case 2006049: return TRUE;
	case 2006050: return TRUE;
	case 2006051: return TRUE;
	case 2006052: return TRUE;
	case 2006053: return TRUE;
	case 2006054: return TRUE;
	case 2006072: return TRUE;
	case 2006073: return TRUE;
	case 2006088: return TRUE;
	case 2006089: return TRUE;
	case 2008055: return TRUE;
	case 2008056: return TRUE;
	case 2008057: return TRUE;
	case 2008058: return TRUE;
	case 2008059: return TRUE;
	case 2008060: return TRUE;
	case 2008074: return TRUE;
	case 2008075: return TRUE;
	case 2008090: return TRUE;
	case 2008091: return TRUE;
	case 3004047: return TRUE;
	case 3004048: return TRUE;
	case 3004070: return TRUE;
	case 3004071: return TRUE;
	case 3004086: return TRUE;
	case 3004087: return TRUE;
	case 3006049: return TRUE;
	case 3006050: return TRUE;
	case 3006051: return TRUE;
	case 3006052: return TRUE;
	case 3006053: return TRUE;
	case 3006054: return TRUE;
	case 3006072: return TRUE;
	case 3006073: return TRUE;
	case 3006088: return TRUE;
	case 3006089: return TRUE;
	case 3008055: return TRUE;
	case 3008056: return TRUE;
	case 3008057: return TRUE;
	case 3008058: return TRUE;
	case 3008059: return TRUE;
	case 3008060: return TRUE;
	case 3008074: return TRUE;
	case 3008075: return TRUE;
	case 3008090: return TRUE;
	case 3008091: return TRUE;
	case 4004047: return TRUE;
	case 4004048: return TRUE;
	case 4004070: return TRUE;
	case 4004071: return TRUE;
	case 4004086: return TRUE;
	case 4004087: return TRUE;
	case 4006049: return TRUE;
	case 4006050: return TRUE;
	case 4006051: return TRUE;
	case 4006052: return TRUE;
	case 4006053: return TRUE;
	case 4006054: return TRUE;
	case 4006072: return TRUE;
	case 4006073: return TRUE;
	case 4006088: return TRUE;
	case 4006089: return TRUE;
	case 4008055: return TRUE;
	case 4008056: return TRUE;
	case 4008057: return TRUE;
	case 4008058: return TRUE;
	case 4008059: return TRUE;
	case 4008060: return TRUE;
	case 4008074: return TRUE;
	case 4008075: return TRUE;
	case 4008090: return TRUE;
	case 4008091: return TRUE;
	case 5004047: return TRUE;
	case 5004048: return TRUE;
	case 5004070: return TRUE;
	case 5004071: return TRUE;
	case 5004086: return TRUE;
	case 5004087: return TRUE;
	case 5006049: return TRUE;
	case 5006050: return TRUE;
	case 5006051: return TRUE;
	case 5006052: return TRUE;
	case 5006053: return TRUE;
	case 5006054: return TRUE;
	case 5006072: return TRUE;
	case 5006073: return TRUE;
	case 5006088: return TRUE;
	case 5006089: return TRUE;
	case 5008055: return TRUE;
	case 5008056: return TRUE;
	case 5008057: return TRUE;
	case 5008058: return TRUE;
	case 5008059: return TRUE;
	case 5008060: return TRUE;
	case 5008074: return TRUE;
	case 5008075: return TRUE;
	case 5008090: return TRUE;
	case 5008091: return TRUE;
	case 6004047: return TRUE;
	case 6004048: return TRUE;
	case 6004070: return TRUE;
	case 6004071: return TRUE;
	case 6004086: return TRUE;
	case 6004087: return TRUE;
	case 6006049: return TRUE;
	case 6006050: return TRUE;
	case 6006051: return TRUE;
	case 6006052: return TRUE;
	case 6006053: return TRUE;
	case 6006054: return TRUE;
	case 6006072: return TRUE;
	case 6006073: return TRUE;
	case 6006088: return TRUE;
	case 6006089: return TRUE;
	case 6008055: return TRUE;
	case 6008056: return TRUE;
	case 6008057: return TRUE;
	case 6008058: return TRUE;
	case 6008059: return TRUE;
	case 6008060: return TRUE;
	case 6008074: return TRUE;
	case 6008075: return TRUE;
	case 6008090: return TRUE;
	case 6008091: return TRUE;
	}
	return FALSE;
}
