#include "H01_Platform.h"
#include "H099_LoaderThread.h"

#ifdef _USRDLL
#define THISS GSOUND *This
#define THISC GSOUND *This,
#else
#define THISS
#define THISC
#define This
#endif

#ifndef USE_GSOUND_THREAD
#define EnterCriticalSection(...)
#define LeaveCriticalSection(...)
#endif

GSOUND::GSOUND( void )
{
    mCheckValidState = FALSE;
    mDATA.Init();
    InitializeCriticalSection( &mLock );
}

GSOUND::~GSOUND( void )
{
    DeleteCriticalSection( &mLock );
}

void GSOUND::Init( int tValue01, int tValue02, int tValue03, int tValue04, int tValue05 )
{
    switch ( tValue01 )
    {
    case 1:
        sprintf( mFileName, "G03_GDATA\\D06_GSOUND\\001\\C%03d%03d%03d.ISN", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;
    case 2:
        sprintf( mFileName, "G03_GDATA\\D06_GSOUND\\002\\N%03d001%03d.ISN", tValue02 + 1, tValue03 + 1 );
        break;
    case 3:
        sprintf( mFileName, "G03_GDATA\\D06_GSOUND\\003\\M%03d001%03d.ISN", tValue02 + 1, tValue03 + 1 );
        break;
    case 4:
        sprintf( mFileName, "G03_GDATA\\D06_GSOUND\\004\\E%03d001001.ISN", tValue02 + 1 );
        break;
    case 5:
        sprintf( mFileName, "G03_GDATA\\D06_GSOUND\\005\\H%03d%03d%03d.ISN", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;
    case 6:
        sprintf( mFileName, "G03_GDATA\\D06_GSOUND\\006\\X%03d%03d%03d.ISN", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;
    default:
        strcpy( mFileName, aEmptyChar );
        break;
    }
}

void GSOUND::Free()
{
    EnterCriticalSection( &mLock );
    mCheckValidState = 0;
    mDATA.Free();
    LeaveCriticalSection( &mLock );
}

BOOL GSOUND::Load( BOOL tLoadSort )
{
    BOOL result;

    #ifdef USE_GSOUND_THREAD
    if ( !tLoadSort )
        return CSoundLoaderThread__PushJob( this );
    #endif

    EnterCriticalSection( &mLock );
    if ( mCheckValidState )
    {
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //LeaveCriticalSection(&This->mLock);
        //result = 1;
    }
    else if ( mDATA.LoadFromOGG( mFileName, 3, 4, 1 ) )
    {
        mCheckValidState = 1;
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //LeaveCriticalSection(&mLock);
        //result = 1;
    }
    else
    {
        //LeaveCriticalSection(&This->mLock);
        //result = 0;
    }
    LeaveCriticalSection( &mLock );
    result = mCheckValidState;
    return result;
}

void GSOUND::ProcessForMemory( float tPresentTime, float tValidTimeLength )
{
    if ( !mCheckValidState )
        return;
	if( ( tPresentTime - mLastUsedTime ) > tValidTimeLength )
        Free();
}

void GSOUND::Play( THISC BOOL tCheckLoop, int tVolumeSize, int tPan )
{
	if ( !This->mCheckValidState )
	{
		if( !This->Load( 0 ) )
		{
			return;
		}
		This->mCheckValidState = TRUE;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;
    This->mDATA.Play( tCheckLoop, (int) ( (float) ( tVolumeSize * mGAMEOPTION->mSoundOption[1] ) * 0.01f ), 0 );
    //	int tVolume = (int)( (float)tVolumeSize * mGAMEOPTION->mSoundOption[1] );
    //	mDATA.Play( tCheckLoop, (int) ( (float) ( tVolume * 100 ) * 0.01f ), 0 );
}

void GSOUND::Play2()
{
    if( mGAMEOPTION->mSoundOption[1] == 0 )
    {
    	return;
    }
	if( !mCheckValidState )
	{
		if( !Load( 0 ) )
		{
			return;
		}
        mCheckValidState = TRUE;
	}
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    mDATA.Play( FALSE, mGAMEOPTION->mSoundOption[1], 0 );
//	mDATA.Play( FALSE, 100, 0 );
}

void GSOUND::Play3( THISC float tSourceLocation[3], float tPostCoord[3] )
{
    if( mGAMEOPTION->mSoundOption[1] == 0 )
    {
    	return;
    }
	if( !This->mCheckValidState )
	{
		if( !This->Load(0 ) )
		{
			return;
		}
		This->mCheckValidState = TRUE;
	}
	This->mLastUsedTime = mApp->hPresentElapsedSeconds;

	float tLength;
	int tSoundVolumeSize;

	tLength = sqrtf( ( tSourceLocation[0] - tPostCoord[0] ) * ( tSourceLocation[0] - tPostCoord[0] ) + ( tSourceLocation[1] - tPostCoord[1] ) * ( tSourceLocation[1] - tPostCoord[1] ) + ( tSourceLocation[2] - tPostCoord[2] ) * ( tSourceLocation[2] - tPostCoord[2] ) );
	if( tLength > 300.0f )
	{
		return;
	}
    //	tSoundVolumeSize = (int) ( ( ( 300.0f - tLength ) / 300.0f ) * (float) 100 );
	tSoundVolumeSize = (int) ( ( ( 300.0f - tLength ) / 300.0f ) * (float) mGAMEOPTION->mSoundOption[1] );
	This->mDATA.Play( FALSE, tSoundVolumeSize, 0 );
}

void GSOUND::Stop()
{
    if ( !mCheckValidState )
        return;
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    mDATA.Stop();
}

void GSOUND::SetUsedTime( float tPresentTime )
{
    mCheckValidState = TRUE;
    mLastUsedTime = tPresentTime;
}

void GSOUND::PlayClick()
{
    GSOUND::Play(&mGDATA->mSOUND_05[2], 0, 100, 1);
}

#undef THISC
#undef THISS
#undef This