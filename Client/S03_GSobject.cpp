#include "H01_Platform.h"
#include "H099_LoaderThread.h"

#ifndef USE_GSOBJECT_THREAD
#define EnterCriticalSection(...)
#define LeaveCriticalSection(...)
#endif

GSOBJECT::GSOBJECT( void )
{
    mCheckValidState = FALSE;
    mDATA.Init();
    InitializeCriticalSection( &mLock );
}

GSOBJECT::~GSOBJECT( void )
{
    DeleteCriticalSection( &mLock );
}

void GSOBJECT::Init( int tValue01, int tValue02, int tValue03, int tValue04, int tValue05, int tValue06 )
{
    switch ( tValue01 )
    {
    case 1:
        switch ( tValue04 )
        {
        case 14:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d003%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue05 + 1 );
            break;
        case 15:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d004%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue05 + 1 );
            break;
        case 16:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d014%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue05 + 1 );
            break;
        case 17:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d012%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue05 + 1 );
            break;
        case 18:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d013%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue05 + 1 );
            break;
        case 19:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d008%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue05 + 1 );
            break;
        case 20:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d015%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue05 + 1 );
            break;
        case 21:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d016%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue05 + 1 );
            break;
        default:
            sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\C%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
            break;
        }
        break;
    case 2:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\002\\N%03d%03d001.SOBJECT", tValue02 + 1, tValue03 + 1 );
        break;
    case 3:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\003\\M%03d%03d%03d.SOBJECT", tValue02 + 1, tValue03 + 1, tValue04 + 1 );
        break;
    case 4:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\004\\P%03d%03d%03d.SOBJECT", tValue02 + 1, tValue03 + 1, tValue04 + 1 );
        break;
    case 5:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\005\\L%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;
    case 6:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\006\\W%03d%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1, tValue06 + 1 );
        break;
    case 7:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\007\\H%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;
    case 9:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\009\\Y%03d%03d.SOBJECT", tValue02 + 1, tValue03 + 1 );
        break;
    case 10:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\005\\L%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue04 + 1, tValue05 + 1 );
        break;
    case 11:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\010\\A%03d001%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
        break;
    case 12:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\010\\A%03d004%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
        break;
    case 13:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\010\\A%03d001%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue04 + 1 );
        break;
    case 14:
        sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\XC_01\\C%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1);
        break;
    case 15:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\010\\A%03d004%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue04 + 1 );
        break;
    case 28://2.8 Npc
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\002_28\\N%03d%03d001.SOBJECT", tValue02 + 1, tValue03 + 1 );
        break;
    case 928://2.8 Cape
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\001\\XC_01\\C%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;
    case 1027://2.8 costume M
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\010\\XC_10\\A%03d001%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
        break;
    case 1028://2.8 costume F
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\010\\XC_10\\A%03d001%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue04 + 1 );
        break;
    case 2027://2.8 Deco1
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\005\\XC_05\\L%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1 );
        break;//2.8 Deco1 Nangin
    case 2028:
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\005\\XC_05\\L%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 7, tValue04 + 1, tValue05 + 1 );
        break;
    case 4028://2.8 Pet
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\004_28\\P%03d%03d%03d.SOBJECT", tValue02 + 1, tValue03 + 1, tValue04 + 1 );
        break;
    default:
        sprintf( mFileName, "" );
        return;
    }
}

void GSOBJECT::Free( void )
{
	EnterCriticalSection( &mLock );
	mCheckValidState = FALSE;
    mDATA.Free();
	LeaveCriticalSection( &mLock );
}

BOOL GSOBJECT::Load( BOOL tLoadSort )
{
    BOOL result;

    #ifdef USE_GSOBJECT_THREAD
    if ( !tLoadSort )
        return CSobjectLoaderThread__PushJob( this );
    #endif

    EnterCriticalSection( &mLock );
    if ( mCheckValidState )
    {
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //result = 1;
    }
    else if ( mDATA.Load( mFileName, tLoadSort ) )
    {
        mCheckValidState = TRUE;
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //result = 1;
    }
    else
    {
        //LeaveCriticalSection( &mLock );
        //result = 0;
    }
    LeaveCriticalSection( &mLock );
    result = mCheckValidState;
    return result;
}

//PROCESS_FOR_MEMORY
void GSOBJECT::ProcessForMemory( float tPresentTime, float tValidTimeLength )
{
    if ( !mCheckValidState )
        return;
	if( ( tPresentTime - mLastUsedTime ) > tValidTimeLength )
        Free();
}

//GET_SOBJECT_COORD
void GSOBJECT::GetSObjectCoord( int tSkinIndex, float tCoord[3], float pFrame, float tL[3], float tYAngle, GMOTION *tMOTION, BOOL tLoadSort, float *tScale )
{
    TW2AddIn::MOTION2_FOR_GXD* pMOTION = NULL;
    float tAngle[3] = {0}, fScale[3] = {0};
    
	if( !mCheckValidState && !Load( tLoadSort ) )
        return;

	tAngle[0] = 0.0f;
	tAngle[1] = tYAngle;
	tAngle[2] = 0.0f;
    if (!tScale)
    {
        fScale[0] = 1.0f;
        fScale[1] = 1.0f;
        fScale[2] = 1.0f;
    }
    else
    {
        fScale[0] = tScale[0];
        fScale[1] = tScale[1];
        fScale[2] = tScale[2];
    }


    if ( tMOTION->UseForSObject( tLoadSort ) )
    {
        pMOTION = tMOTION->GetMotionPointer( tLoadSort );
        if ( pMOTION )
        {
            mLastUsedTime = mApp->hPresentElapsedSeconds;
            mDATA.GetSkinCoord( tSkinIndex, fScale, tL, tAngle, pMOTION, pFrame, tCoord );
        }
    }
}

#ifdef USE_SHADOW
void GSOBJECT::DisplaySObjectShadow( THISC float pFrame, float tL[3], float tYAngle, float tHeightForCulling, void* tWorld, GMOTION* tMOTION, BOOL tLoadSort )
{
    TW2AddIn::MOTION2_FOR_GXD* v8; // [esp+10h] [ebp-38h]
    float v9; // [esp+20h] [ebp-28h]
    float v10; // [esp+24h] [ebp-24h]
    float tValidShadowLength; // [esp+28h] [ebp-20h]
    float tAngle[3]; // [esp+30h] [ebp-18h] BYREF
    float tScale[3]; // [esp+3Ch] [ebp-Ch] BYREF

    if (mCheckValidState || Load(tLoadSort))
    {
        tAngle[0] = 0.0;
        tAngle[1] = tYAngle;
        tAngle[2] = 0.0;
        tScale[0] = 1.0;
        tScale[1] = 1.0;
        tScale[2] = 1.0;
        mPOINTER->bIsRenderSOjbect25 = 1;
        if (GMOTION::UseForSObject(tMOTION, tLoadSort))
        {
            if (GMOTION::GetMotionPointer(tMOTION, tLoadSort))
            {
                mLastUsedTime = mApp->hPresentElapsedSeconds;
                v9 = tHeightForCulling * 2.5;
                v8 = GMOTION::GetMotionPointer(tMOTION, tLoadSort);
                TW2AddIn::SOBJECT2_FOR_GXD::DrawForHighShadow(&mDATA, tHeightForCulling, tScale, tL, tAngle, v8, tFrame, tWorld, v9);
            }
            else
            {
                mLastUsedTime = mApp->hPresentElapsedSeconds;
                v10 = tHeightForCulling * 2.5;
                TW2AddIn::SOBJECT2_FOR_GXD::DrawForHighShadow(&mDATA, tHeightForCulling, tScale, tL, tAngle, &mGDATA->mBlankMotion2, tFrame, tWorld, v10);
            }
        }
        else
        {
            mLastUsedTime = mApp->hPresentElapsedSeconds;
            tValidShadowLength = tHeightForCulling * 2.5;
            TW2AddIn::SOBJECT2_FOR_GXD::DrawForHighShadow(&mDATA, tHeightForCulling, tScale, tL, tAngle, &mGDATA->mBlankMotion2, tFrame, tWorld, tValidShadowLength);
        }
    }
}

void GSOBJECT::DisplaySObjectLowShadow( float pFrame, float tL[3], float tYAngle, float tHeightForCulling, void* tWorld, GMOTION* tMOTION, BOOL tLoadSort )
{
    TW2AddIn::MOTION2_FOR_GXD* v8; // eax
    float v9; // [esp+20h] [ebp-28h]
    float v10; // [esp+24h] [ebp-24h]
    float tValidShadowLength; // [esp+28h] [ebp-20h]
    float tAngle[3]; // [esp+30h] [ebp-18h] BYREF
    float tScale[3]; // [esp+3Ch] [ebp-Ch] BYREF

    if (mCheckValidState || Load(tLoadSort))
    {
        tAngle[0] = 0.0;
        tAngle[1] = tYAngle;
        tAngle[2] = 0.0;
        tScale[0] = 1.0;
        tScale[1] = 1.0;
        tScale[2] = 1.0;
        mPOINTER->bIsRenderSOjbect25 = 1;
        if (GMOTION::UseForSObject(tMOTION, tLoadSort))
        {
            if (GMOTION::GetMotionPointer(tMOTION, tLoadSort))
            {
                mLastUsedTime = mApp->hPresentElapsedSeconds;
                v9 = tHeightForCulling * 2.5;
                v8 = GMOTION::GetMotionPointer(tMOTION, tLoadSort);
                TW2AddIn::SOBJECT2_FOR_GXD::DrawForLowShadow(&mDATA, tHeightForCulling, tScale, tL, tAngle, v8, pFrame, tWorld, v9);
            }
            else
            {
                mLastUsedTime = mApp->hPresentElapsedSeconds;
                v10 = tHeightForCulling * 2.5;
                TW2AddIn::SOBJECT2_FOR_GXD::DrawForLowShadow(&mDATA, tHeightForCulling, tScale, tL, tAngle, &mGDATA->mBlankMotion2, pFrame, tWorld, v10);
            }
        }
        else
        {
            mLastUsedTime = mApp->hPresentElapsedSeconds;
            tValidShadowLength = tHeightForCulling * 2.5;
            TW2AddIn::SOBJECT2_FOR_GXD::DrawForLowShadow(&mDATA, tHeightForCulling, tScale, tL, tAngle, &mGDATA->mBlankMotion2, pFrame, tWorld, tValidShadowLength);
        }
    }
}
#endif

//DISPLAY_SOBJECT
void GSOBJECT::DisplaySObject( int tDrawSort, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION *tMOTION, BOOL tLoadSort, float *tScale )
{
    TW2AddIn::MOTION2_FOR_GXD* pMOTION = NULL;
    float tA[3] = {0}, fScale[3] = {0};
    
	if( !mCheckValidState && !Load( tLoadSort ) )
        return;

    tA[0] = 0.0f;
    tA[1] = tYAngle;
    tA[2] = 0.0f;
    if (!tScale)
    {
        fScale[0] = 1.0f;
        fScale[1] = 1.0f;
        fScale[2] = 1.0f;
    }
    else
    {
        fScale[0] = tScale[0];
        fScale[1] = tScale[1];
        fScale[2] = tScale[2];
    }
    

    if ( tMOTION->UseForSObject( tLoadSort ) )
    {
        pMOTION = tMOTION->GetMotionPointer( tLoadSort );
	    if( !pMOTION )
            pMOTION = &mGDATA->mBlankMotion2;

        mPOINTER->bIsRenderSOjbect25 = 1;
        mLastUsedTime = mApp->hPresentElapsedSeconds;
        mDATA.Draw( tHeightForCulling, fScale, tL, tA, tDrawSort, pMOTION, pFrame, NULL, NULL, NULL );
    }
}

void GSOBJECT::DisplaySObjectForEffect( int tDrawSort, TW2AddIn::TEXTURE_FOR_GXD *tTEXTURE, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION *tMOTION, BOOL tLoadSort, float *tScale )
{
    TW2AddIn::MOTION2_FOR_GXD* pMOTION = NULL;
    float tA[3] = {0}, fScale[3] = {0};

	if( !mCheckValidState && !Load( tLoadSort ) )
        return;

    tA[0] = 0.0f;
    tA[1] = tYAngle;
    tA[2] = 0.0f;
    if (!tScale)
    {
        fScale[0] = 1.0f;
        fScale[1] = 1.0f;
        fScale[2] = 1.0f;
    }
    else
    {
        fScale[0] = tScale[0];
        fScale[1] = tScale[1];
        fScale[2] = tScale[2];
    }

    mPOINTER->bIsRenderSOjbect25 = 1;
    mLastUsedTime = mApp->hPresentElapsedSeconds;

    if( tMOTION->UseForSObject( tLoadSort ) )
        pMOTION = tMOTION->GetMotionPointer( tLoadSort );
    
	if( !pMOTION )
        pMOTION = &mGDATA->mBlankMotion2;

    mDATA.Draw( tHeightForCulling, fScale, tL, tA, tDrawSort, pMOTION, pFrame, tTEXTURE, NULL, NULL );
}

void GSOBJECT::SetUsedTime( float dTime )
{
	mCheckValidState = TRUE;
	mLastUsedTime = dTime;
}
