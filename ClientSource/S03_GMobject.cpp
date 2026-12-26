#include "H01_Platform.h"
#include "H099_LoaderThread.h"

#ifndef USE_GMOBJECT_THREAD
#define EnterCriticalSection(...)
#define LeaveCriticalSection(...)
#endif

GMOBJECT::GMOBJECT( void )
{
    mCheckValidState = 0;
    mDATA.Init();
    InitializeCriticalSection( &mLock );
}

GMOBJECT::~GMOBJECT( void )
{
    DeleteCriticalSection( &mLock );
}

void GMOBJECT::Init( int tValue01, int tValue02, int tValue03, int tValue04 )
{
    switch ( tValue01 )
    {
    case 1:
        sprintf( mFileName, "G03_GDATA\\D02_GMOBJECT\\001\\C%03d%03d.MOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
        break;
    case 2:
        sprintf( mFileName, "G03_GDATA\\D02_GMOBJECT\\004\\B%03d%03d.MOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
        break;
    case 3:
        sprintf( mFileName, "G03_GDATA\\D02_GMOBJECT\\002\\M%03d001.MOBJECT", tValue02 + 1 );
        break;
    case 4:
        sprintf( mFileName, "G03_GDATA\\D02_GMOBJECT\\003\\E%03d001.MOBJECT", tValue02 + 1 );
        break;
    case 428://2.8 MOBJECT
        sprintf( mFileName, "G03_GDATA\\D02_GMOBJECT\\003\\XC_03\\E%03d001.MOBJECT", tValue02 + 1 );
        break;
    case 5:
        sprintf( mFileName, "G03_GDATA\\D02_GMOBJECT\\005\\X%03d%03d.MOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
        break;
    case 6:
        sprintf(mFileName, "G03_GDATA\\D02_GMOBJECT\\001\\XC_01\\C%03d%03d.MOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1);
        break;
    case 7:
        sprintf(mFileName, "G03_GDATA\\D02_GMOBJECT\\003\\ST_03\\E%03d001.MOBJECT", tValue02 + 1);
        break;
    default:
        strcpy(mFileName, aEmptyChar);
        break;
    }
}

void GMOBJECT::Free( void )
{
    EnterCriticalSection( &mLock );
    mCheckValidState = 0;
    mDATA.Free();
    LeaveCriticalSection( &mLock );
}

BOOL GMOBJECT::Load( BOOL tLoadSort )
{
    BOOL result;
    
    #ifdef USE_GMOBJECT_THREAD
    if ( !tLoadSort )
        return CMobjectLoaderThread__PushJob( this );
    #endif

    EnterCriticalSection( &mLock );
    if ( mCheckValidState )
    {
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //LeaveCriticalSection(&mLock);
        //result = 1;
    }
    else if ( mDATA.Load( mFileName, TRUE, TRUE ) )
    {
        mCheckValidState = TRUE;
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //LeaveCriticalSection(&mLock);
        //result = 1;
    }
    else
    {
        //LeaveCriticalSection(&mLock);
        //result = 0;
    }
    LeaveCriticalSection( &mLock );
    result = mCheckValidState;
    return result;
}

void GMOBJECT::ProcessForMemory( float tPresentTime, float tValidTimeLength )
{
    if ( !mCheckValidState )
        return;
	if( ( tPresentTime - mLastUsedTime ) > tValidTimeLength )
        Free();
}

MESHSIZE_FOR_GXD * GMOBJECT::GetMI( int tMeshIndex, float pFrame, BOOL tLoadSort )
{
    if ( !mCheckValidState && !Load( 0 ) )
        return 0;
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    return &mDATA.mMesh[tMeshIndex].mSize[(int)pFrame];
}

int GMOBJECT::GetTotalFrameNum( BOOL tLoadSort )
{
    if ( !mCheckValidState && !Load( 0 ) )
        return 0;
    mLastUsedTime = mApp->hPresentElapsedSeconds;
    return mDATA.mMesh->mFrameNum;
}

BOOL GMOBJECT::GetBoundingInfo( float pFrame, float tL[3], float tA[3], MESHSIZE_FOR_GXD tMI[1], BOOL tLoadSort, float* tScale )
{
    float fScale[3] = { 1,1,1 };

    if ( !mCheckValidState && !Load( 0 ) )
        return 0;
    mLastUsedTime = mApp->hPresentElapsedSeconds;

    if (tScale)
        memcpy(fScale, tScale, sizeof(fScale));

    if ( !mDATA.GetMeshSize( pFrame, tL, tA, fScale ) )
        return 0;
    CopyMemory( tMI, mDATA.mSize, sizeof(MESHSIZE_FOR_GXD) );
    return 1;
}

void GMOBJECT::DisplayMObject( int tDrawSort, float pFrame, float tL[3], float tA[3], BOOL tLoadSort, float *tScale )
{
    float fScale[3] = { 1,1,1 };

    if ( !mCheckValidState && !Load( tLoadSort ) )
        return;

    mLastUsedTime = mApp->hPresentElapsedSeconds;
    if ( mPOINTER->bIsRenderSOjbect25 == 1 )
    {
        mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, 5 );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, 5 );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, 6 );
        if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
        {
            TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
            TW2AddIn::mGXD->mGraphicDevice->SetVertexShader( 0);
            TW2AddIn::mGXD->mGraphicDevice->SetPixelShader( 0 );
        }
        mPOINTER->bIsRenderSOjbect25 = 0;
    }

    if (tScale)
        memcpy(fScale, tScale, sizeof(fScale));

    mDATA.Draw( tDrawSort, pFrame, tL, tA, 0.0f, NULL, TRUE, tDrawSort==1 ? 0 : 255, fScale );
}

void GMOBJECT::SetUsedTime( float tPresentTime )
{
    mCheckValidState = TRUE;
    mLastUsedTime = tPresentTime;
}
