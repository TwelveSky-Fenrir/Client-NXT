#include "H01_Platform.h"
#include <Core/Memory.h>

//#define GORET() { TRACEI(); goto RET; }
#define GORET() { goto RET; }

POBJECT_FOR_GXD::POBJECT_FOR_GXD( void )
{
    Init();
}

POBJECT_FOR_GXD::~POBJECT_FOR_GXD( void )
{
    Free();
}

void POBJECT_FOR_GXD::Init( void )
{
    mCheckValidState = 0;
    mPSystem = 0;
    mParticle = 0;
}

void POBJECT_FOR_GXD::Free( void )
{
    mCheckValidState = 0;
    mPSystem = 0;
    mem::release( &mParticle );
}

void POBJECT_FOR_GXD::Set( PSYSTEM_FOR_GXD* tPSystem )
{
    if (mCheckValidState)
        return;

    if (!mGXD->mParticleVertexBuffer)
        return;

    if ( !tPSystem || !tPSystem->mCheckValidState )
        return;

    tPSystem->Adjust();
    mPSystem = tPSystem;
    mTotalLifeTime = 0.0f;
    mEmitParticleNum = 0.0f;
    mMaxParticleNum = int(tPSystem->mOneLifeTime * tPSystem->mEmitRate);
    if ( mMaxParticleNum >= 1 )
    {
        mParticle = mem::alloc<PARTICLE_FOR_GXD*>(sizeof(PARTICLE_FOR_GXD) * mMaxParticleNum);
        if (mParticle)
        {
            for (int i = 0; i < mMaxParticleNum; i++)
            {
                mParticle[i].mCheckValidState = FALSE;
            }
            mCheckValidState = TRUE;
        }
    }
}

void POBJECT_FOR_GXD::Update( float tTime, float tCoord[3], float tAngle[3] )
{
    D3DXVECTOR3 pV;
    D3DXVECTOR3 v45;
    D3DXVECTOR3 tForce;
    float v47;
    D3DXVECTOR2 v48;
    D3DXVECTOR2 v49;
    int i;
    int tLifeTime;
    D3DXMATRIX matT;
    D3DXMATRIX matS;
    D3DXMATRIX matRX;
    D3DXMATRIX matRY;
    D3DXMATRIX matRZ;
    D3DXMATRIX matIn;

    if (!mCheckValidState)
        return;
    if (!mGXD->mParticleVertexBuffer)
        return;

    mTotalLifeTime += tTime;
    memcpy(mCoord, tCoord, sizeof(mCoord));
    memcpy(mAngle, tAngle, sizeof(mAngle));

    if (!mGXD->CheckPointInFrustum(mCoord))
        return;

    tLifeTime = 0;
    tForce.x = mGXD->GetRandomNumber(mPSystem->mMinRandomForce[0], mPSystem->mMaxRandomForce[0]) + mPSystem->mMainForce[0];
    tForce.y = mGXD->GetRandomNumber(mPSystem->mMinRandomForce[1], mPSystem->mMaxRandomForce[1]) + mPSystem->mMainForce[1];
    tForce.z = mGXD->GetRandomNumber(mPSystem->mMinRandomForce[2], mPSystem->mMaxRandomForce[2]) + mPSystem->mMainForce[2];
    for (i = 0; i < mMaxParticleNum; i++)
    {
        if (!mParticle[i].mCheckValidState)
            continue;
        mParticle[i].mOneLifeTime = mParticle[i].mOneLifeTime + tTime;
        if (mPSystem->mOneLifeTime >= mParticle[i].mOneLifeTime)
        {
            mParticle[i].mLocation[0] = mParticle[i].mVelocity[0] * tTime + mParticle[i].mLocation[0];
            mParticle[i].mLocation[1] = mParticle[i].mVelocity[1] * tTime + mParticle[i].mLocation[1];
            mParticle[i].mLocation[2] = mParticle[i].mVelocity[2] * tTime + mParticle[i].mLocation[2];
            if (mParticle[i].mWeight > 0.0f)
            {
                v47 = 1.0f / mParticle[i].mWeight;
                mParticle[i].mVelocity[0] = v47 * tForce.x * tTime + mParticle[i].mVelocity[0];
                mParticle[i].mVelocity[1] = v47 * tForce.y * tTime + mParticle[i].mVelocity[1];
                mParticle[i].mVelocity[2] = v47 * tForce.z * tTime + mParticle[i].mVelocity[2];
            }
            mParticle[i].mWeight = mPSystem->mWeightDelta * tTime + mParticle[i].mWeight;
            if (mParticle[i].mWeight < 0.0f)
                mParticle[i].mWeight = 0.0f;
            mParticle[i].mSize = mPSystem->mSizeDelta * tTime + mParticle[i].mSize;
            if (mParticle[i].mSize < 0.0f)
                mParticle[i].mSize = 0.0f;
            mParticle[i].mColor[0] = mPSystem->mColorDelta[0] * tTime + mParticle[i].mColor[0];
            mParticle[i].mColor[1] = mPSystem->mColorDelta[1] * tTime + mParticle[i].mColor[1];
            mParticle[i].mColor[2] = mPSystem->mColorDelta[2] * tTime + mParticle[i].mColor[2];
            mParticle[i].mColor[3] = mPSystem->mColorDelta[3] * tTime + mParticle[i].mColor[3];
            tLifeTime++;
        }
        else
        {
            mParticle[i].mCheckValidState = 0;
        }
    }

    //if (mPSystem->mTotalLifeTime <= 0.0f || mPSystem->mTotalLifeTime <= mTotalLifeTime)
    if ( mPSystem->mTotalLifeTime <= 0.0f || mPSystem->mTotalLifeTime >= mTotalLifeTime )
    {
        mEmitParticleNum = mPSystem->mEmitRate * tTime + mEmitParticleNum;
        if (mEmitParticleNum >= 1.0f)
        {
            if (mPSystem->mMotion.mCheckValidState)
                memcpy(&matS, &mPSystem->mMotion.mKeyMatrix[int(mPSystem->mFrameRatio * mTotalLifeTime) % mPSystem->mMotion.mFrameNum], sizeof(matS));
            else
                D3DXMatrixIdentity(&matS);
            D3DXMatrixTranslation(&matT, mCoord[0], mCoord[1], mCoord[2]);
            D3DXMatrixRotationX(&matRX, mAngle[0] * D3DXToRadian(1.0f));
            D3DXMatrixRotationY(&matRY, mAngle[1] * D3DXToRadian(1.0f));
            D3DXMatrixRotationZ(&matRZ, mAngle[2] * D3DXToRadian(1.0f));
            matIn = matRZ * matRY * matRX * matS * matT;
            for (i = 0; i < mMaxParticleNum; i++)
            {
                if (!mParticle[i].mCheckValidState)
                {
                    //std::map<DWORD, std::string>::iterator it = pobj.find((DWORD)mPSystem);
                    //if (it != pobj.end())
                    //{
                    //    //if((int)mPSystem->mEmitSort==3)
                    //    if ( itt == plog.end() )
                    //    {
                    //        plog.insert( std::make_pair( (*it).second.c_str(), true ) );
                    //        printf("%s Updating sort: %d\n", (*it).second.c_str(), (int)mPSystem->mEmitSort);
                    //    }
                    //}
                    switch ((int)mPSystem->mEmitSort)
                    {
                    case 1:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        pV.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.z = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec3Normalize(&pV, &pV);
                        pV *= mPSystem->mEmitRadius;
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45.x = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.y = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[2], mPSystem->mMaxRandomVelocity[2]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 2:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        pV.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.z = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec3Normalize(&pV, &pV);
                        v45 = pV;
                        pV *= mPSystem->mEmitRadius;
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45 *= mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 3:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        pV.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.z = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec3Normalize(&pV, &pV);
                        pV *= mGXD->GetRandomNumber(0.0f, mPSystem->mEmitRadius);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45.x = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.y = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[2], mPSystem->mMaxRandomVelocity[2]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 4:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        pV.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        pV.z = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec3Normalize(&pV, &pV);
                        v45 = pV;
                        pV *= mGXD->GetRandomNumber(0.0f, mPSystem->mEmitRadius);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45 *= mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 5:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        pV.x = mGXD->GetRandomNumber(mPSystem->mEmitRange[0] * -0.5f, mPSystem->mEmitRange[0] * 0.5f);
                        pV.y = mGXD->GetRandomNumber(mPSystem->mEmitRange[1] * -0.5f, mPSystem->mEmitRange[1] * 0.5f);
                        pV.z = mGXD->GetRandomNumber(mPSystem->mEmitRange[2] * -0.5f, mPSystem->mEmitRange[2] * 0.5f);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45.x = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.y = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[2], mPSystem->mMaxRandomVelocity[2]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 6:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        pV.x = mGXD->GetRandomNumber(mPSystem->mEmitRange[0] * -0.5f, mPSystem->mEmitRange[0] * 0.5f);
                        pV.y = mGXD->GetRandomNumber(mPSystem->mEmitRange[1] * -0.5f, mPSystem->mEmitRange[1] * 0.5f);
                        pV.z = mGXD->GetRandomNumber(mPSystem->mEmitRange[2] * -0.5f, mPSystem->mEmitRange[2] * 0.5f);
                        D3DXVec3Normalize(&v45, &pV);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45 *= mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 7:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        v48.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        v48.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec2Normalize(&v48, &v48);
                        v48 *= mPSystem->mEmitRadius;
                        pV.x = v48.x;
                        pV.y = v48.y;
                        pV.z = mGXD->GetRandomNumber(mPSystem->mEmitRange[1] * -0.5f, mPSystem->mEmitRange[1] * 0.5f);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45.x = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.y = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[2], mPSystem->mMaxRandomVelocity[2]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 8:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        v48.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        v48.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec2Normalize(&v48, &v48);
                        v48 *= mGXD->GetRandomNumber(0.0f, mPSystem->mEmitRadius);
                        pV.x = v48.x;
                        pV.y = v48.y;
                        pV.z = mGXD->GetRandomNumber(mPSystem->mEmitRange[1] * -0.5f, mPSystem->mEmitRange[1] * 0.5f);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v45.x = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.y = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[2], mPSystem->mMaxRandomVelocity[2]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 9:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        v48.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        v48.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec2Normalize(&v48, &v48);
                        v49 = v48;
                        v48 *= mPSystem->mEmitRadius;
                        pV.x = v48.x;
                        pV.z = v48.y;
                        pV.y = mGXD->GetRandomNumber(mPSystem->mEmitRange[1] * -0.5f, mPSystem->mEmitRange[1] * 0.5f);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v49 *= mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.x = v49.x;
                        v45.y = v49.y;
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    case 10:
                        mParticle[i].mCheckValidState = 1;
                        mParticle[i].mOneLifeTime = 0.0f;
                        v48.x = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        v48.y = mGXD->GetRandomNumber(-100.0f, 100.0f);
                        D3DXVec2Normalize(&v48, &v48);
                        v49 = v48;
                        v48 *= mGXD->GetRandomNumber(0.0f, mPSystem->mEmitRadius);
                        pV.x = v48.x;
                        pV.y = v48.y;
                        pV.z = mGXD->GetRandomNumber(mPSystem->mEmitRange[1] * -0.5f, mPSystem->mEmitRange[1] * 0.5f);
                        D3DXVec3TransformCoord((D3DXVECTOR3*)mParticle[i].mLocation, &pV, &matIn);
                        v49 *= mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[0], mPSystem->mMaxRandomVelocity[0]);
                        v45.x = v49.x;
                        v45.y = v49.y;
                        v45.z = mGXD->GetRandomNumber(mPSystem->mMinRandomVelocity[1], mPSystem->mMaxRandomVelocity[1]);
                        D3DXVec3TransformNormal((D3DXVECTOR3*)mParticle[i].mVelocity, &v45, &matIn);
                        mParticle[i].mWeight = mPSystem->mWeight;
                        mParticle[i].mSize = mPSystem->mSize;
                        memcpy(mParticle[i].mColor, mPSystem->mMinColor, sizeof(mParticle[i].mColor));
                        mEmitParticleNum -= 1.0f;
                        break;
                    }
                    if (mEmitParticleNum < 1.0f)
                        break;
                }
            }
            //if (mEmitParticleNum > 1.0f)
            {
                while (mEmitParticleNum > 1.0f)
                    mEmitParticleNum -= 1.0f;
            }
        }
    }
    else if (!tLifeTime)
    {
        Free();
    }
}

void POBJECT_FOR_GXD::Draw( void )
{
    D3DXVECTOR3 v3;
    D3DXVECTOR3 v4;
    D3DXVECTOR3 v5;
    D3DXVECTOR3 v6;
    //int i;
    int j;
    int pVtxBuffIdx;
    float tSize;
    //float tLODLength;
    //int tViewNum;
    //int tTotalViewNum;
    int tColor;
    //float v15;

    if (!mCheckValidState)
        return;

    if (!mGXD->mParticleVertexBuffer)
        return;

    if (!mGXD->CheckPointInFrustum(mCoord))
        return;
    //v2 = (mCoord[0] - mGXD->mCameraEye.x) * (mCoord[0] - mGXD->mCameraEye.x)
    //    + (mCoord[1] - mGXD->mCameraEye.y) * (mCoord[1] - mGXD->mCameraEye.y)
    //    + (mCoord[2] - mGXD->mCameraEye.z) * (mCoord[2] - mGXD->mCameraEye.z);
    //v15 = sqrtf(v2);
    //tLODLength = 1.0f - (v15 - mGXD->mLODLengthInfo[0]) / (mGXD->mLODLengthInfo[1] - mGXD->mLODLengthInfo[0]);
    //if (tLODLength < 0.0f)
    //    tLODLength = 0.0f;
    //if (tLODLength > 1.0f)
    //    tLODLength = 1.0f;
    //tViewNum = 0;
    //for (i = 0; i < mMaxParticleNum; ++i)
    //{
    //    if (mParticle[i].mCheckValidState)
    //        ++tViewNum;
    //}
    //tTotalViewNum = (tViewNum * tLODLength);
    pVtxBuffIdx = 0;
    for (j = 0; j < mMaxParticleNum; j++)
    {
        if (mParticle[j].mCheckValidState)
        {
            //if (pVtxBuffIdx <= tTotalViewNum - 1)
            {
                tSize = mParticle[j].mSize;
                tColor = (int)mParticle[j].mColor[2] | ((int)mParticle[j].mColor[1] << 8) | ((int)mParticle[j].mColor[0] << 16) | ((int)mParticle[j].mColor[3] << 24);
                v3.x = (-mGXD->mBillboardVertexInfoForAll[0].x + mGXD->mBillboardVertexInfoForAll[1].x) * tSize;
                v3.y = (-mGXD->mBillboardVertexInfoForAll[0].y + mGXD->mBillboardVertexInfoForAll[1].y) * tSize;
                v3.z = (-mGXD->mBillboardVertexInfoForAll[0].z + mGXD->mBillboardVertexInfoForAll[1].z) * tSize;
                v4.x = (mGXD->mBillboardVertexInfoForAll[0].x + mGXD->mBillboardVertexInfoForAll[1].x) * tSize;
                v4.y = (mGXD->mBillboardVertexInfoForAll[0].y + mGXD->mBillboardVertexInfoForAll[1].y) * tSize;
                v4.z = (mGXD->mBillboardVertexInfoForAll[0].z + mGXD->mBillboardVertexInfoForAll[1].z) * tSize;
                v5.x = (mGXD->mBillboardVertexInfoForAll[0].x - mGXD->mBillboardVertexInfoForAll[1].x) * tSize;
                v5.y = (mGXD->mBillboardVertexInfoForAll[0].y - mGXD->mBillboardVertexInfoForAll[1].y) * tSize;
                v5.z = (mGXD->mBillboardVertexInfoForAll[0].z - mGXD->mBillboardVertexInfoForAll[1].z) * tSize;
                v6.x = (-mGXD->mBillboardVertexInfoForAll[0].x - mGXD->mBillboardVertexInfoForAll[1].x) * tSize;
                v6.y = (-mGXD->mBillboardVertexInfoForAll[0].y - mGXD->mBillboardVertexInfoForAll[1].y) * tSize;
                v6.z = (-mGXD->mBillboardVertexInfoForAll[0].z - mGXD->mBillboardVertexInfoForAll[1].z) * tSize;

                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 0].mV[0] = mParticle[j].mLocation[0] + v3.x;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 0].mV[1] = mParticle[j].mLocation[1] + v3.y;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 0].mV[2] = mParticle[j].mLocation[2] + v3.z;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 0].mC = tColor;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 1].mV[0] = mParticle[j].mLocation[0] + v4.x;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 1].mV[1] = mParticle[j].mLocation[1] + v4.y;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 1].mV[2] = mParticle[j].mLocation[2] + v4.z;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 1].mC = tColor;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 2].mV[0] = mParticle[j].mLocation[0] + v6.x;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 2].mV[1] = mParticle[j].mLocation[1] + v6.y;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 2].mV[2] = mParticle[j].mLocation[2] + v6.z;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 2].mC = tColor;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 3].mV[0] = mParticle[j].mLocation[0] + v6.x;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 3].mV[1] = mParticle[j].mLocation[1] + v6.y;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 3].mV[2] = mParticle[j].mLocation[2] + v6.z;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 3].mC = tColor;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 4].mV[0] = mParticle[j].mLocation[0] + v4.x;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 4].mV[1] = mParticle[j].mLocation[1] + v4.y;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 4].mV[2] = mParticle[j].mLocation[2] + v4.z;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 4].mC = tColor;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 5].mV[0] = mParticle[j].mLocation[0] + v5.x;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 5].mV[1] = mParticle[j].mLocation[1] + v5.y;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 5].mV[2] = mParticle[j].mLocation[2] + v5.z;
                mGXD->mParticleVertexBuffer[6 * pVtxBuffIdx + 5].mC = tColor;
                if (pVtxBuffIdx++ == mGXD->mMaxParticleNum)
                    break;
            }
        }
    }
    if (pVtxBuffIdx)
    {
        mGXD->mGraphicDevice->SetTexture(0, mPSystem->mTexture.mTexture);
        mGXD->mGraphicDevice->DrawPrimitiveUP(D3DPT_TRIANGLELIST, 2 * pVtxBuffIdx, mGXD->mParticleVertexBuffer, sizeof(PARTICLEVERTEX_FOR_GXD));
    }
}