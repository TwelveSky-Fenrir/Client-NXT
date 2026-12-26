#include "H01_Platform.h"
#include "H099_LoaderThread.h"

#ifndef USE_GSOBJECT_OLD_THREAD
#define EnterCriticalSection(...)
#define LeaveCriticalSection(...)
#endif

GSOBJECT_OLD::GSOBJECT_OLD( void )
{
    mCheckValidState = FALSE;
    InitializeCriticalSection( &mLock );
}

GSOBJECT_OLD::~GSOBJECT_OLD( void )
{
    DeleteCriticalSection( &mLock );
}

void GSOBJECT_OLD::Init( int tValue01, int tValue02, int tValue03, int tValue04, int tValue05, int tValue06 )
{
    if ( tValue01 == 6 )
    {
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\006\\W%03d%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1, tValue06 + 1 );
    }
    else if ( tValue01 == 8 )
    {
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\008\\K%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1 );
    }
    else if (tValue01 == 9)
    {
        sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\009\\Y049001.SOBJECT");
    }
    else if ( tValue01 == 10 )
    {
        if (tValue02 < 3)
        {
            sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\005\\SK_05\\L%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1);
        }
        else
        {
            sprintf(mFileName, "G03_GDATA\\D04_GSOBJECT\\005\\SK_05\\L%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 4, tValue04 + 1, tValue05 + 1);
        }
    }
    else if ( tValue01 == 628 )
    {
        sprintf( mFileName, "G03_GDATA\\D04_GSOBJECT\\006\\XC_06\\W%03d%03d%03d%03d.SOBJECT", tValue02 + 3 * tValue03 + 1, tValue04 + 1, tValue05 + 1, tValue06 + 1 );
    }
    else
    {
        sprintf( mFileName, aEmptyChar );
    }
}

void GSOBJECT_OLD::Free( void )
{
    EnterCriticalSection( &mLock );
    mCheckValidState = FALSE;
    mDATA.Free();
    LeaveCriticalSection( &mLock );
}

BOOL GSOBJECT_OLD::Load( BOOL tLoadSort )
{
    BOOL result;

    #ifdef USE_GSOBJECT_OLD_THREAD
    if ( !tLoadSort )
        return CSobjectOldLoaderThread__PushJob( this );
    #endif

    EnterCriticalSection( &mLock );
    if ( mCheckValidState )
    {
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //LeaveCriticalSection(&This->mLock);
        //result = 1;
    }
    else if ( mDATA.Load( mFileName, TRUE, TRUE ) )
    {
        mCheckValidState = TRUE;
        mLastUsedTime = mApp->hPostSecondsForLogic;
        //LeaveCriticalSection(&This->mLock);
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

void GSOBJECT_OLD::ProcessForMemory( float tPresentTime, float tValidTimeLength )
{
    if ( !mCheckValidState )
        return;
	if( ( tPresentTime - mLastUsedTime ) > tValidTimeLength )
        Free();
}

#if 0
void GSOBJECT_OLD::GetSObjectCoord( THISC int tSkinIndex, float tCoord[3], float pFrame, float* tL, float tYAngle, GMOTION* tMOTION, BOOL tLoadSort, float* tScale )
{
    float tAngle[3], fScale[3] = {1,1,1};
    
    if ( !This->mCheckValidState && !Load( This, tLoadSort ) )
        return;

    if( !GMOTION::UseForSObject(tMOTION, tLoadSort) )
        return;

    if ( !GMOTION::GetMotionPointer( tMOTION, tLoadSort ) )
        return;

    tAngle[0] = 0.0f;
    tAngle[1] = tYAngle;
    tAngle[2] = 0.0f;
    if (tScale)
    {
        memcpy(fScale, tScale, sizeof(fScale));
    }

    This->mLastUsedTime = mApp->hPresentElapsedSeconds;

    TW2AddIn::MOTION2_FOR_GXD::GetMotion1VoidPtr( &tMOTION->mDATA, &mGDATA->mBlankMotion1 );
    SOBJECT_FOR_GXD::GetSkinCoord( &This->mDATA, tSkinIndex, pFrame, tL, tAngle, &mGDATA->mBlankMotion1, tCoord, fScale );
}
#endif

#ifdef USE_SHADOW
void GSOBJECT_OLD::DisplaySObjectShadow( float pFrame, float tL[3], float tYAngle, float tHeightForCulling, void* tWorld, GMOTION* tMOTION, BOOL tLoadSort)
{
    float tAngle[3]; // [esp+64h] [ebp-18h] BYREF
    float tScale[3]; // [esp+70h] [ebp-Ch]

    if (mCheckValidState || Load(tLoadSort))
    {
        tAngle[0] = 0.0;
        tAngle[1] = tYAngle;
        tAngle[2] = 0.0;
        if (mPOINTER->bIsRenderSOjbect25 == 1)
        {
            ((*mGXD->mGraphicDevice)->SetRenderState)(mGXD->mGraphicDevice, mGXD->mGraphicDevice, 25, 5);
            (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_SRCBLEND, 5);
            (*mGXD->mGraphicDevice)->SetRenderState(mGXD->mGraphicDevice, D3DRS_DESTBLEND, 6);
            if (TW2AddIn::mGXD->mPresentShaderProgramNumber)
            {
                TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
                ((*TW2AddIn::mGXD->mGraphicDevice)->SetVertexShader)(TW2AddIn::mGXD->mGraphicDevice, TW2AddIn::mGXD->mGraphicDevice, 0);
                ((*TW2AddIn::mGXD->mGraphicDevice)->SetPixelShader)(TW2AddIn::mGXD->mGraphicDevice, 0);
            }
            mPOINTER->bIsRenderSOjbect25 = 0;
        }
        tScale[0] = 1.0;
        tScale[1] = 1.0;
        tScale[2] = 1.0;
        if (GMOTION::UseForSObject(tMOTION, tLoadSort))
        {
            if (GMOTION::GetMotionPointer(tMOTION, tLoadSort))
            {
                v1->mLastUsedTime = mApp->hPresentElapsedSeconds;
                TW2AddIn::MOTION2_FOR_GXD::GetMotion1VoidPtr(&tMOTION->mDATA, mGDATA);
                SOBJECT_FOR_GXD::Draw(&v1->mDATA, 1, pFrame, tL, tAngle, 0.0, 0, 0, mGDATA, tHeightForCulling, 1, tWorld, 1);
            }
            else
            {
                v1->mLastUsedTime = mApp->hPresentElapsedSeconds;
            }
        }
        else
        {
            v1->mLastUsedTime = mApp->hPresentElapsedSeconds;
        }
    }
}
#endif

void GSOBJECT_OLD::DisplaySObject( int tDrawSort, float pFrame, float tCoord[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort, float* tScale, int tEffectSort )
{
    float tAngle[3] = {0,0,0}, fScale[3] = { 1,1,1 };

    if ( !mCheckValidState && !Load( tLoadSort ) )
        return;

    if( !tMOTION->UseForSObject( tLoadSort ) )
        return;

    if ( !tMOTION->GetMotionPointer( tLoadSort ) )
        return;

    if ( mPOINTER->bIsRenderSOjbect25 == 1 )
    {
        mGXD->mGraphicDevice->SetRenderState( D3DRS_ALPHAFUNC, D3DCMP_GREATER );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_SRCBLEND, D3DBLEND_SRCALPHA );
        mGXD->mGraphicDevice->SetRenderState( D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA );
        if ( TW2AddIn::mGXD->mPresentShaderProgramNumber )
        {
            TW2AddIn::mGXD->mPresentShaderProgramNumber = 0;
            TW2AddIn::mGXD->mGraphicDevice->SetVertexShader( 0 );
            TW2AddIn::mGXD->mGraphicDevice->SetPixelShader( 0 );
        }
        mPOINTER->bIsRenderSOjbect25 = 0;
    }
    
    tAngle[0] = 0.0f;
    tAngle[1] = tYAngle;
    tAngle[2] = 0.0f;
    if (tScale)
    {
        memcpy(fScale, tScale, sizeof(fScale));
    }

    mLastUsedTime = mApp->hPresentElapsedSeconds;

    tMOTION->mDATA.GetMotion1VoidPtr( &mGDATA->mBlankMotion1 );
    mDATA.Draw( tDrawSort, pFrame, tCoord, tAngle, mLastUsedTime, NULL, TRUE, &mGDATA->mBlankMotion1, tHeightForCulling, FALSE, NULL, TRUE, fScale, tEffectSort );
}

void GSOBJECT_OLD::DisplaySObjectForEffect( int tDrawSort, TEXTURE_FOR_GXD* tTEXTURE, float pFrame, float tL[3], float tYAngle, float tHeightForCulling, GMOTION* tMOTION, BOOL tLoadSort )
{
    ;
}

void GSOBJECT_OLD::SetUsedTime( float tPresentTime )
{
    mCheckValidState = TRUE;
    mLastUsedTime = tPresentTime;
}
