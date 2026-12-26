#include "H01_Platform.h"
#include <Core/FileScope.h>

//std::map<DWORD, std::string> pobj;

PSYSTEM_FOR_GXD::PSYSTEM_FOR_GXD( void )
{
    Init();
}

PSYSTEM_FOR_GXD::~PSYSTEM_FOR_GXD( void )
{
    Free();
}

void PSYSTEM_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mTexture.Init();
    mMotion.Init();
}

void PSYSTEM_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mTexture.Free();
    mMotion.Free();
}

//capi BOOL Save(char* tFileName);
//capi BOOL Save(HANDLE hFile);

BOOL PSYSTEM_FOR_GXD::Load( char* tFileName, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    //CRET_ARG3( BOOL, PSYSTEM_FOR_GXD, Load, 0x0068A930, This, char*, tFileName, BOOL, tCheckCreateTexture, BOOL, tCheckRemoveFileData);
    //if ( result )
    //{
    //    //if (strstr(tFileName, "024"))
    //    //{
    //    //    mMinColor[0] = 0.0f;
    //    //    mMinColor[1] = 0.0f;
    //    //    mMinColor[2] = 0.0f;
    //    //    mMinColor[3] = 35.0f;
    //    //    mMaxColor[0] = 50.0f;
    //    //    mMaxColor[1] = 50.0f;
    //    //    mMaxColor[2] = 50.0f;
    //    //    mMaxColor[3] = 10.0f;
    //    //
    //    //    //MinColor: 150.000000, 10.000000, 30.000000, 35.000000
    //    //    //MaxColor: 255.000000, 255.000000, 10.000000, 10.000000
    //    //    //printf("%s\t", tFileName);
    //    //    //printf("MinColor: %f, %f, %f, %f\t", mMinColor[0], mMinColor[1], mMinColor[2], mMinColor[3]);
    //    //    //printf("MaxColor: %f, %f, %f, %f\n", mMaxColor[0], mMaxColor[1], mMaxColor[2], mMaxColor[3]);
    //    //}
    //    //pobj.insert( std::make_pair( (DWORD)This, std::string(tFileName) ) );
    //}

    BOOL result = FALSE;;

    if (mCheckValidState)
        return 0;

    FileScope f(tFileName);
    if ( !f.opened )
        return FALSE;

    if ( mTexture.Load( f.hfile, tCheckCreateTexture, tCheckRemoveFileData) && mMotion.Load(f.hfile) )
    {
        struct ParticleData {
            float mTotalLifeTime;
            float mFrameRatio;
            float mEmitRate;
            float mEmitSort;
            float mEmitRadius;
            float mEmitRange[3];
            float mOneLifeTime;
            float mMinRandomVelocity[3];
            float mMaxRandomVelocity[3];
            float mWeight;
            float mSize;
            float mMinColor[4];
            float mMaxColor[4];
            float mMainForce[3];
            float mMinRandomForce[3];
            float mMaxRandomForce[3];
            float mWeightDelta;
            float mSizeDelta;
        };
        ParticleData p;
        if ( f.Read( &p, sizeof(p) ) )
        {
            result = TRUE;
            CopyMemory( &mTotalLifeTime, &p, sizeof(p) );
        }
        //if (ReadFile(hFile, &mTotalLifeTime, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, &mFrameRatio, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, &mEmitRate, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, &mEmitSort, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, &mEmitRadius, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, mEmitRange, 12, &tReadBytes, 0)
        //    && tReadBytes == 12
        //    && ReadFile(hFile, &mOneLifeTime, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, mMinRandomVelocity, 12, &tReadBytes, 0)
        //    && tReadBytes == 12
        //    && ReadFile(hFile, mMaxRandomVelocity, 12, &tReadBytes, 0)
        //    && tReadBytes == 12
        //    && ReadFile(hFile, &mWeight, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, &mSize, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, mMinColor, 16, &tReadBytes, 0)
        //    && tReadBytes == 16
        //    && ReadFile(hFile, mMaxColor, 16, &tReadBytes, 0)
        //    && tReadBytes == 16
        //    && ReadFile(hFile, mMainForce, 12, &tReadBytes, 0)
        //    && tReadBytes == 12
        //    && ReadFile(hFile, mMinRandomForce, 12, &tReadBytes, 0)
        //    && tReadBytes == 12
        //    && ReadFile(hFile, mMaxRandomForce, 12, &tReadBytes, 0)
        //    && tReadBytes == 12
        //    && ReadFile(hFile, &mWeightDelta, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4
        //    && ReadFile(hFile, &mSizeDelta, 4u, &tReadBytes, 0)
        //    && tReadBytes == 4)
        //{
        //    result = TRUE;
        //}
    }

    if ( result )
        result = f.Close();

    if ( !result )
        Free();

    mCheckValidState = result;

    return result;
}

BOOL PSYSTEM_FOR_GXD::Load( HANDLE hFile, BOOL tCheckCreateTexture, BOOL tCheckRemoveFileData )
{
    BOOL result = FALSE;;

    if (mCheckValidState)
        return 0;

    FileScope f(hFile);
    if (!f.opened)
        return FALSE;

    if (!f.Read(&mCheckValidState, 4))
        return FALSE;

    if( !mCheckValidState )
        return TRUE;

    mCheckValidState = 0;

    if (mTexture.Load( f.hfile, tCheckCreateTexture, tCheckRemoveFileData) && mMotion.Load(f.hfile) )
    {
        struct ParticleData {
            float mTotalLifeTime;
            float mFrameRatio;
            float mEmitRate;
            float mEmitSort;
            float mEmitRadius;
            float mEmitRange[3];
            float mOneLifeTime;
            float mMinRandomVelocity[3];
            float mMaxRandomVelocity[3];
            float mWeight;
            float mSize;
            float mMinColor[4];
            float mMaxColor[4];
            float mMainForce[3];
            float mMinRandomForce[3];
            float mMaxRandomForce[3];
            float mWeightDelta;
            float mSizeDelta;
        };
        ParticleData p;
        if (f.Read(&p, sizeof(p)))
        {
            result = TRUE;
            CopyMemory( &mTotalLifeTime, &p, sizeof(p) );
        }
    }

    if (!result)
        Free();

    mCheckValidState = result;

    return result;
}

void PSYSTEM_FOR_GXD::Adjust( void )
{
    float v1;

    if (mCheckValidState)
    {
        if (mFrameRatio < 0.0f)
            mFrameRatio = 0.0f;
        if (mEmitRate < 0.0f)
            mEmitRate = 0.0f;
        if (mEmitRadius < 0.0f)
            mEmitRadius = 0.0f;
        if (mEmitRange[0] < 0.0f)
            mEmitRange[0] = 0.0f;
        if (mEmitRange[1] < 0.0f)
            mEmitRange[1] = 0.0f;
        if (mEmitRange[2] < 0.0f)
            mEmitRange[2] = 0.0f;
        if (mOneLifeTime < 0.01f)
            mOneLifeTime = 0.01f;
        if (mWeight < 0.0f)
            mWeight = 0.0f;
        if (mSize < 0.0f)
            mSize = 0.0f;
        if (mMinColor[0] < 0.0f)
            mMinColor[0] = 0.0f;
        if (mMinColor[0] > 255.0f)
            mMinColor[0] = 255.0f;
        if (mMinColor[1] < 0.0f)
            mMinColor[1] = 0.0f;
        if (mMinColor[1] > 255.0f)
            mMinColor[1] = 255.0f;
        if (mMinColor[2] < 0.0f)
            mMinColor[2] = 0.0f;
        if (mMinColor[2] > 255.0f)
            mMinColor[2] = 255.0f;
        if (mMinColor[3] < 0.0f)
            mMinColor[3] = 0.0f;
        if (mMinColor[3] > 255.0f)
            mMinColor[3] = 255.0f;
        if (mMaxColor[0] < 0.0f)
            mMaxColor[0] = 0.0f;
        if (mMaxColor[0] > 255.0f)
            mMaxColor[0] = 255.0f;
        if (mMaxColor[1] < 0.0f)
            mMaxColor[1] = 0.0f;
        if (mMaxColor[1] > 255.0f)
            mMaxColor[1] = 255.0f;
        if (mMaxColor[2] < 0.0f)
            mMaxColor[2] = 0.0f;
        if (mMaxColor[2] > 255.0f)
            mMaxColor[2] = 255.0f;
        if (mMaxColor[3] < 0.0f)
            mMaxColor[3] = 0.0f;
        if (mMaxColor[3] > 255.0f)
            mMaxColor[3] = 255.0f;
        v1 = 1.0f / mOneLifeTime;
        mColorDelta[0] = (mMaxColor[0] - mMinColor[0]) * v1;
        mColorDelta[1] = (mMaxColor[1] - mMinColor[1]) * v1;
        mColorDelta[2] = (mMaxColor[2] - mMinColor[2]) * v1;
        mColorDelta[3] = (mMaxColor[3] - mMinColor[3]) * v1;
    }
}