#include "H01_Platform.h"

void EFFECT_OBJECT::Init( void )
{
    mCheckValidState = FALSE;
    mPObject.Init();
}

void EFFECT_OBJECT::Free( void )
{
    mCheckValidState = FALSE;
    mPObject.Free();
}

void EFFECT_OBJECT::PlayActionSound( void )
{
}

void EFFECT_OBJECT::SetBloodForAvatar( AVATAR_OBJECT *tAVATAR_OBJECT, int tBloodSort )
{
    if ( tBloodSort >= 1 && tBloodSort <= 2 && tAVATAR_OBJECT->mDATA.aVisibleState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 5;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 4;
        mParticleNum = tBloodSort != 1;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetBloodForMonster( MONSTER_OBJECT *tMONSTER_OBJECT, int tBloodSort )
{
    if ( tBloodSort >= 1 && tBloodSort <= 7 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 5;
        mObjSort = 2;
        mServerIndex = tMONSTER_OBJECT->mIndex;
        mUniqueNumber = tMONSTER_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mMONSTER_WEAPON[tMONSTER_OBJECT->mMONSTER_INFO->mDataSortNumber - 1][0];
        switch ( tBloodSort )
        {
            case 1:
                mSkinIndex = 1;
                mParticleNum = 0;
                break;
            case 2:
                mSkinIndex = 2;
                mParticleNum = 0;
                break;
            case 3:
                mSkinIndex = 3;
                mParticleNum = 0;
                break;
            case 4:
                mSkinIndex = 1;
                mParticleNum = 1;
                break;
            case 5:
                mSkinIndex = 2;
                mParticleNum = 1;
                break;
            case 6:
                mSkinIndex = 3;
                mParticleNum = 1;
                break;
            case 7:
                mSkinIndex = 0;
                mParticleNum = 2;
                break;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetFastRunForAvatar( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    int v2;

    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 6;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        v2 = tAVATAR_OBJECT->mDATA.aPreviousTribe;
        if ( v2 )
        {
            if ( v2 == 1 )
            {
                mParticleNum = 4;
            }
            else if ( v2 == 2 )
            {
                mParticleNum = 5;
            }
        }
        else
        {
            mParticleNum = 3;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetJumpRunForAvatar( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    int v2;

    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 7;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        v2 = tAVATAR_OBJECT->mDATA.aPreviousTribe;
        if ( v2 )
        {
            if ( v2 == 1 )
            {
                mParticleNum = 7;
            }
            else if ( v2 == 2 )
            {
                mParticleNum = 8;
            }
        }
        else
        {
            mParticleNum = 6;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetStripForMonster( MONSTER_OBJECT *tMONSTER_OBJECT )
{
    GMOTION *a6;

    Free();
    mCheckValidState = 1;
    mObjType = 8;
    mObjSort = 2;
    mServerIndex = tMONSTER_OBJECT->mIndex;
    mUniqueNumber = tMONSTER_OBJECT->mUniqueNumber;
    mMObjectIdx = 131;
    mFrame = 0.0f;
    mObjCoord = &mGDATA->mMONSTER_WEAPON[tMONSTER_OBJECT->mMONSTER_INFO->mDataSortNumber - 1][0];
    mSkinIndex = 2;
    a6 = mGDATA->ReturnMonsterMotion(tMONSTER_OBJECT->mMONSTER_INFO->mDataSortNumber - 1, tMONSTER_OBJECT->mDATA.mAction.aSort);
    mObjCoord->GetSObjectCoord(mSkinIndex, mDstLocation, tMONSTER_OBJECT->mDATA.mAction.aFrame, tMONSTER_OBJECT->mDATA.mAction.aLocation, tMONSTER_OBJECT->mDATA.mAction.aFront, a6, 1);
    mAngle[0] = 0.0f;
    mAngle[1] = tMONSTER_OBJECT->mDATA.mAction.aFront;
    mAngle[2] = 0.0f;
    GSOUND::Play3(&mGDATA->mSOUND_05[211], tMONSTER_OBJECT->mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
}

void EFFECT_OBJECT::SetCriticalEffectForAvatar( int tDrawSort, AVATAR_OBJECT *tAVATAR_OBJECT, BOOL tLoadSort )
{
    GMOTION *tMOTION;

    Free();
    mCheckValidState = 1;
    mObjType = 9;
    mObjSort = 1;
    mServerIndex = tAVATAR_OBJECT->mServerIndex;
    mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
    if ( tDrawSort == 1 )
        mMObjectIdx = 135;
    else
        mMObjectIdx = 156;
    mFrame = 0.0f;
    mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
    mSkinIndex = 4;
    tMOTION = mGDATA->ReturnCharacterMotion( tAVATAR_OBJECT->mDATA.aPreviousTribe, tAVATAR_OBJECT->mDATA.aGender, tAVATAR_OBJECT->mDATA.aAction.aType, tAVATAR_OBJECT->mDATA.aAction.aSort, tAVATAR_OBJECT->mDATA.aLevel1, tAVATAR_OBJECT->mDATA.aLevel2, tAVATAR_OBJECT->mDATA.aAnimalNumber, tAVATAR_OBJECT->mDATA.aAnimalAbsorbState );
    mObjCoord->GetSObjectCoord(mSkinIndex, mDstLocation, tAVATAR_OBJECT->mDATA.aAction.aFrame, tAVATAR_OBJECT->mDATA.aAction.aLocation, tAVATAR_OBJECT->mDATA.aAction.aFront, tMOTION, tLoadSort);
    mAngle[0] = 0.0f;
    mAngle[1] = tAVATAR_OBJECT->mDATA.aAction.aFront;
    mAngle[2] = 0.0f;
}

void EFFECT_OBJECT::SetCriticalEffectForMonster( MONSTER_OBJECT *tMONSTER_OBJECT )
{
    GMOTION *v2;

    Free();
    mCheckValidState = 1;
    mObjType = 10;
    mObjSort = 2;
    mServerIndex = tMONSTER_OBJECT->mIndex;
    mUniqueNumber = tMONSTER_OBJECT->mUniqueNumber;
    mMObjectIdx = 135;
    mFrame = 0.0f;
    mObjCoord = &mGDATA->mMONSTER_WEAPON[tMONSTER_OBJECT->mMONSTER_INFO->mDataSortNumber - 1][0];
    mSkinIndex = 2;
    v2 = mGDATA->ReturnMonsterMotion(tMONSTER_OBJECT->mMONSTER_INFO->mDataSortNumber - 1, tMONSTER_OBJECT->mDATA.mAction.aSort);
    mObjCoord->GetSObjectCoord(mSkinIndex, mDstLocation, tMONSTER_OBJECT->mDATA.mAction.aFrame, tMONSTER_OBJECT->mDATA.mAction.aLocation, tMONSTER_OBJECT->mDATA.mAction.aFront, v2, 1);
    mAngle[0] = 0.0f;
    mAngle[1] = tMONSTER_OBJECT->mDATA.mAction.aFront;
    mAngle[2] = 0.0f;
}

void EFFECT_OBJECT::SetLevelEffectForLeftEye( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 <= 0 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 1;
        switch ( tAVATAR_OBJECT->mDATA.aLevel1 )
        {
            case 100:
            case 101:
            case 102:
            case 103:
            case 104:
            case 105:
            case 106:
            case 107:
            case 108:
            case 109:
            case 110:
            case 111:
            case 112:
                mParticleNum = 9;
                break;
            case 113:
            case 114:
            case 115:
            case 116:
            case 117:
            case 118:
            case 119:
            case 120:
            case 121:
            case 122:
            case 123:
                mParticleNum = 10;
                break;
            case 124:
            case 125:
            case 126:
            case 127:
            case 128:
            case 129:
            case 130:
            case 131:
            case 132:
            case 133:
            case 134:
                mParticleNum = 12;
                break;
            case 135:
            case 136:
            case 137:
            case 138:
            case 139:
            case 140:
            case 141:
            case 142:
            case 143:
            case 144:
                mParticleNum = 14;
                break;
            case 145:
                mParticleNum = 16;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetLevelEffectForRightEye( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 <= 0 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 0;
        switch ( tAVATAR_OBJECT->mDATA.aLevel1 )
        {
            case 100:
            case 101:
            case 102:
            case 103:
            case 104:
            case 105:
            case 106:
            case 107:
            case 108:
            case 109:
            case 110:
            case 111:
            case 112:
                mParticleNum = 9;
                break;
            case 113:
            case 114:
            case 115:
            case 116:
            case 117:
            case 118:
            case 119:
            case 120:
            case 121:
            case 122:
            case 123:
                mParticleNum = 10;
                break;
            case 124:
            case 125:
            case 126:
            case 127:
            case 128:
            case 129:
            case 130:
            case 131:
            case 132:
            case 133:
            case 134:
                mParticleNum = 12;
                break;
            case 135:
            case 136:
            case 137:
            case 138:
            case 139:
            case 140:
            case 141:
            case 142:
            case 143:
            case 144:
                mParticleNum = 14;
                break;
            case 145:
                mParticleNum = 16;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetLevelEffectForLeftHand( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 <= 0 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 3;
        switch ( tAVATAR_OBJECT->mDATA.aLevel1 )
        {
            case 113:
            case 114:
            case 115:
            case 116:
            case 117:
            case 118:
            case 119:
            case 120:
            case 121:
            case 122:
            case 123:
                mParticleNum = 11;
                break;
            case 124:
            case 125:
            case 126:
            case 127:
            case 128:
            case 129:
            case 130:
            case 131:
            case 132:
            case 133:
            case 134:
                mParticleNum = 13;
                break;
            case 135:
            case 136:
            case 137:
            case 138:
            case 139:
            case 140:
            case 141:
            case 142:
            case 143:
            case 144:
                mParticleNum = 15;
                break;
            case 145:
                mParticleNum = 17;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetLevelEffectForRightHand( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 <= 0 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 2;
        switch ( tAVATAR_OBJECT->mDATA.aLevel1 )
        {
            case 113:
            case 114:
            case 115:
            case 116:
            case 117:
            case 118:
            case 119:
            case 120:
            case 121:
            case 122:
            case 123:
                mParticleNum = 11;
                break;
            case 124:
            case 125:
            case 126:
            case 127:
            case 128:
            case 129:
            case 130:
            case 131:
            case 132:
            case 133:
            case 134:
                mParticleNum = 13;
                break;
            case 135:
            case 136:
            case 137:
            case 138:
            case 139:
            case 140:
            case 141:
            case 142:
            case 143:
            case 144:
                mParticleNum = 15;
                break;
            case 145:
                mParticleNum = 17;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetHighLevelEffect_1( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 >= 1 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 2;
        switch ( tAVATAR_OBJECT->mDATA.aLevel2 )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                mParticleNum = 20;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                mParticleNum = 21;
                break;
            case 9:
            case 10:
            case 11:
                mParticleNum = 22;
                break;
            case 12:
                mParticleNum = 23;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetHighLevelEffect_2( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 >= 1 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        mSkinIndex = 3;
        switch ( tAVATAR_OBJECT->mDATA.aLevel2 )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                mParticleNum = 20;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                mParticleNum = 21;
                break;
            case 9:
            case 10:
            case 11:
                mParticleNum = 22;
                break;
            case 12:
                mParticleNum = 23;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetHighLevelEffect_3( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 >= 1 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 11;
            else
                mSkinIndex = 9;
        }
        else
        {
            mSkinIndex = 7;
        }
        switch ( tAVATAR_OBJECT->mDATA.aLevel2 )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                mParticleNum = 20;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                mParticleNum = 21;
                break;
            case 9:
            case 10:
            case 11:
                mParticleNum = 22;
                break;
            case 12:
                mParticleNum = 23;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetHighLevelEffect_4( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 >= 1 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 12;
            else
                mSkinIndex = 10;
        }
        else
        {
            mSkinIndex = 8;
        }
        switch ( tAVATAR_OBJECT->mDATA.aLevel2 )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                mParticleNum = 20;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                mParticleNum = 21;
                break;
            case 9:
            case 10:
            case 11:
                mParticleNum = 22;
                break;
            case 12:
                mParticleNum = 23;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetHighLevelEffect_5( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 >= 1 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 13;
            else
                mSkinIndex = 11;
        }
        else
        {
            mSkinIndex = 9;
        }
        switch ( tAVATAR_OBJECT->mDATA.aLevel2 )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                mParticleNum = 20;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                mParticleNum = 21;
                break;
            case 9:
            case 10:
            case 11:
                mParticleNum = 22;
                break;
            case 12:
                mParticleNum = 23;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetHighLevelEffect_6( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aLevel2 >= 1 )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 14;
            else
                mSkinIndex = 12;
        }
        else
        {
            mSkinIndex = 10;
        }
        switch ( tAVATAR_OBJECT->mDATA.aLevel2 )
        {
            case 1:
            case 2:
            case 3:
            case 4:
                mParticleNum = 20;
                break;
            case 5:
            case 6:
            case 7:
            case 8:
                mParticleNum = 21;
                break;
            case 9:
            case 10:
            case 11:
                mParticleNum = 22;
                break;
            case 12:
                mParticleNum = 23;
                break;
            default:
                Free();
                return;
        }
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetZone175TypeMonsterEffect( int tEffectSort, MONSTER_OBJECT *tMONSTER_OBJECT )
{
    Free();
    mCheckValidState = 1;
    mObjType = 5;
    mObjSort = 2;
    mServerIndex = tMONSTER_OBJECT->mIndex;
    mUniqueNumber = tMONSTER_OBJECT->mUniqueNumber;
    mObjCoord = &mGDATA->mMONSTER_WEAPON[tMONSTER_OBJECT->mMONSTER_INFO->mDataSortNumber - 1][0];
    if ( tEffectSort == 1 )
    {
        mSkinIndex = 1;
        mParticleNum = 18;
    }
    else
    {
        if ( tEffectSort != 2 )
        {
            Free();
            return;
        }
        mSkinIndex = 1;
        mParticleNum = 19;
    }
    mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
}

void EFFECT_OBJECT::Draw( int tDrawSort, int tObjIndex, float dTime )
{
    if ( !mCheckValidState )
        return;

    switch (mObjType)
    {
    case 1:
    case 2:
        if (tDrawSort >= 1 && tDrawSort <= 2)
            mGDATA->mMOB_001[mEffectPTribe][mEffectGender][mMObjectIdx].DisplayMObject( tDrawSort, mFrame, mDstLocation, mAngle, 0);
        break;
    case 3:
    case 4:
        if (tDrawSort >= 1 && tDrawSort <= 2)
            DisplayMObject4( mMObjectIdx, tDrawSort, mFrame, mDstLocation, mAngle, 0);
        break;
    case 8:
    case 9:
    case 10:
    case 12:
    case 13:
        if (tDrawSort >= 1 && tDrawSort <= 2)
            DisplayMObject5( mMObjectIdx, tDrawSort, mFrame, mDstLocation, mAngle, 0);
        break;
    case 5:
    case 6:
    case 7:
    case 11:
    case 14:
        if (tDrawSort == 3 && mPObject.mCheckValidState)
            mGDATA->mPARTICLE[mParticleNum].DisplayParticles(&mPObject);
        break;
    }
}

void EFFECT_OBJECT::Update( int tObjIndex, float dTime )
{
    float chkPos1, chkPos2, chkPos3;
    float v5;
    float v9;
    float v12;
    float v15;
    float tCoord[3] = { 0 }; 
    float tCoord2[3] = { 0 };
    int i;
    float v20;
    float v21;
    float v22;
    float v23;
    float v24;
    ACTION_INFO *v25;
    int v27;
    GMOTION *tMOTION;
    int tFrameNum;

    if ( !mCheckValidState )
        return;

    switch ( mObjType )
    {

    #pragma region EFFECT_OBJECT_OBJ_TYPE1
    case 1:
        if ( mEffectTargetSort == 1 )
        {
            for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mTargetObjIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mTargetUniqueIndex); ++i )
                ;
            if ( i == mPLAY->MAX_AVATAR_OBJECT )
                goto LABEL_FREE_EFFECT;
            mTargetLocation[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
            mTargetLocation[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1] + 10.0f;
            mTargetLocation[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
            v21 = 4.5f;
        }
        else if ( mEffectTargetSort == 2 )
        {
            for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mIndex != mTargetObjIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mTargetUniqueIndex); ++i )
                ;
            if ( i == mPLAY->MAX_MONSTER_OBJECT )
                goto LABEL_FREE_EFFECT;
            mTargetLocation[0] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[0];
            mTargetLocation[1] = mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSize[1] * 0.5f + mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[1] + mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mSize[3];
            mTargetLocation[2] = mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aLocation[2];
            v21 = mPLAY->mMONSTER_OBJECT[i].mRadiusForSize;
        }
        tFrameNum = mGDATA->mMOB_001[mEffectPTribe][mEffectGender][mMObjectIdx].GetTotalFrameNum(0);
        if ( tFrameNum > 0 )
        {
            mFrame = dTime * 30.0f + mFrame;
            if ( mFrame >= tFrameNum )
                mFrame = 0.0f;
        }
        v22 = mTargetLocation[0] - mDstLocation[0];
        v23 = mTargetLocation[1] - mDstLocation[1];
        v24 = mTargetLocation[2] - mDstLocation[2];
        v15 = v24 * v24 + v23 * v23 + v22 * v22;
        v20 = sqrtf(v15);
        if ( v20 > 500.0f )
            goto LABEL_FREE_EFFECT;
        if ( v20 > 0.0f )
        {
            v22 = v22 / v20;
            v23 = v23 / v20;
            v24 = v24 / v20;
        }
        mDstLocation[0] = mEffectBulletTime * dTime * v22 + mDstLocation[0];
        mDstLocation[1] = mEffectBulletTime * dTime * v23 + mDstLocation[1];
        mDstLocation[2] = mEffectBulletTime * dTime * v24 + mDstLocation[2];
        mAngle[1] = mUTIL->GetYAngle(mDstLocation[0], mDstLocation[2], mTargetLocation[0], mTargetLocation[2]);

        chkPos1 = mUTIL->ReturnLengthXYZ(mDstLocation, mLocation);
        chkPos2 = mUTIL->ReturnLengthXYZ(mTargetLocation, mDstLocation);
        chkPos3 = mUTIL->ReturnLengthXYZ(mTargetLocation, mLocation);
        if ( v21 > chkPos2 || chkPos3 < chkPos1 )
        {
            mDstLocation[0] = mTargetLocation[0];
            mDstLocation[1] = mTargetLocation[1];
            mDstLocation[2] = mTargetLocation[2];
            if ( mPLAY->mAVATAR_OBJECT[0].mServerIndex == mAttackInfo.mServerIndex1 && mPLAY->mAVATAR_OBJECT[0].mUniqueNumber == mAttackInfo.mUniqueNumber1 )
            {
                mAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                mAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                mAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                mTRANSFER->T_PROCESS_ATTACK_SEND(&mAttackInfo);
            }
            mObjType = 2;
            ++mMObjectIdx;
            mFrame = 0.0f;
        }
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE1

    #pragma region EFFECT_OBJECT_OBJ_TYPE2
    case 2:
        tFrameNum = mGDATA->mMOB_001[mEffectPTribe][mEffectGender][mMObjectIdx].GetTotalFrameNum(0);
        if ( tFrameNum < 1 )
            goto LABEL_FREE_EFFECT;
        mFrame = dTime * 30.0f + mFrame;
        if ( mFrame >= tFrameNum )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma region EFFECT_OBJECT_OBJ_TYPE2

    #pragma region EFFECT_OBJECT_OBJ_TYPE3
    case 3:
        if ( mActivebb08 )
        {
            tFrameNum = GetTotalFrameNum4(mMObjectIdx, 0);
            if ( tFrameNum > 0 )
            {
                mFrame = dTime * 30.0f + mFrame;
                if ( mFrame >= tFrameNum )
                    mFrame = 0.0f;
            }
            mFramebb10 += dTime;
            if ( MoveCurve(mLocation, mTargetLocation, mFramebb10, mEffectBulletTime, mDstLocation) )
            {
                chkPos2 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, mDstLocation);
                if ( !mActivebb09 && chkPos2 < 100.0f )
                {
                    mAttackInfo.mServerIndex2 = mPLAY->mAVATAR_OBJECT[0].mServerIndex;
                    mAttackInfo.mUniqueNumber2 = mPLAY->mAVATAR_OBJECT[0].mUniqueNumber;
                    mAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                    mAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                    mAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                    mTRANSFER->T_PROCESS_ATTACK_SEND(&mAttackInfo);
                }
                v27 = mUTIL->ReturnMonsterDamageSound(mDataSortNumber);
                if ( v27 != -1 )
                    GSOUND::Play3(&mGDATA->mSOUND_05[v27], mDstLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                mObjType = 4;
                mMObjectIdx = mUTIL->ReturnMonsterDamageObject(mDataSortNumber);
                if ( mMObjectIdx == -1 )
                    goto LABEL_FREE_EFFECT;
                mFrame = 0.0f;
            }
        }
        else if ( mActivebb11 )
        {
            tFrameNum = GetTotalFrameNum4(mMObjectIdx, 0);
            if ( tFrameNum > 0 )
            {
                mFrame = dTime * 30.0f + mFrame;
                if ( mFrame >= tFrameNum )
                    mFrame = 0.0f;
            }
            v22 = mTargetLocation[0] - mDstLocation[0];
            v23 = mTargetLocation[1] - mDstLocation[1];
            v24 = mTargetLocation[2] - mDstLocation[2];
            v12 = v24 * v24 + v23 * v23 + v22 * v22;
            v20 = sqrtf(v12);
            if ( v20 > 0.0f )
            {
                v22 = v22 / v20;
                v23 = v23 / v20;
                v24 = v24 / v20;
            }
            mDstLocation[0] = mEffectBulletTime * dTime * v22 + mDstLocation[0];
            mDstLocation[1] = mEffectBulletTime * dTime * v23 + mDstLocation[1];
            mDstLocation[2] = mEffectBulletTime * dTime * v24 + mDstLocation[2];
            mAngle[1] = mUTIL->GetYAngle(mDstLocation[0], mDstLocation[2], mTargetLocation[0], mTargetLocation[2]);

            chkPos1 = mUTIL->ReturnLengthXYZ(mDstLocation, mLocation);
            chkPos3 = mUTIL->ReturnLengthXYZ(mTargetLocation, mLocation);

            if ( chkPos3 < chkPos1 )
            {
                mDstLocation[0] = mTargetLocation[0];
                mDstLocation[1] = mTargetLocation[1];
                mDstLocation[2] = mTargetLocation[2];

                chkPos2 = mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, mDstLocation);
                if ( chkPos2 < 100.0f )
                {
                    mAttackInfo.mServerIndex2 = mPLAY->mAVATAR_OBJECT[0].mServerIndex;
                    mAttackInfo.mUniqueNumber2 = mPLAY->mAVATAR_OBJECT[0].mUniqueNumber;
                    mAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                    mAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                    mAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                    mTRANSFER->T_PROCESS_ATTACK_SEND(&mAttackInfo);
                }
                v27 = mUTIL->ReturnMonsterDamageSound(mDataSortNumber);
                if ( v27 != -1 )
                    GSOUND::Play3(&mGDATA->mSOUND_05[v27], mDstLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                mObjType = 4;
                mMObjectIdx = mUTIL->ReturnMonsterDamageObject(mDataSortNumber);
                if ( mMObjectIdx == -1 )
                    goto LABEL_FREE_EFFECT;
                mFrame = 0.0f;
            }
        }
        else
        {
            for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mTargetObjIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mTargetUniqueIndex); ++i )
                ;
            if ( i == mPLAY->MAX_AVATAR_OBJECT )
                goto LABEL_FREE_EFFECT;
            mTargetLocation[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
            mTargetLocation[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1] + 10.0f;
            mTargetLocation[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
            v21 = 4.5f;
            tFrameNum = GetTotalFrameNum4(mMObjectIdx,0);
            if ( tFrameNum > 0 )
            {
                mFrame = dTime * 30.0f + mFrame;
                if ( mFrame >= tFrameNum )
                    mFrame = 0.0f;
            }
            v22 = mTargetLocation[0] - mDstLocation[0];
            v23 = mTargetLocation[1] - mDstLocation[1];
            v24 = mTargetLocation[2] - mDstLocation[2];
            v9 = v24 * v24 + v23 * v23 + v22 * v22;
            v20 = sqrtf(v9);
            if ( v20 > 500.0f )
                goto LABEL_FREE_EFFECT;
            if ( v20 > 0.0f )
            {
                v22 = v22 / v20;
                v23 = v23 / v20;
                v24 = v24 / v20;
            }
            mDstLocation[0] = mEffectBulletTime * dTime * v22 + mDstLocation[0];
            mDstLocation[1] = mEffectBulletTime * dTime * v23 + mDstLocation[1];
            mDstLocation[2] = mEffectBulletTime * dTime * v24 + mDstLocation[2];
            mAngle[1] = mUTIL->GetYAngle(mDstLocation[0], mDstLocation[2], mTargetLocation[0], mTargetLocation[2]);

            chkPos1 = mUTIL->ReturnLengthXYZ(mDstLocation, mLocation);
            chkPos2 = mUTIL->ReturnLengthXYZ(mTargetLocation, mDstLocation);
            chkPos3 = mUTIL->ReturnLengthXYZ(mTargetLocation, mLocation);
            if ( v21 > chkPos2 || chkPos3 < chkPos1 )
            {
                mDstLocation[0] = mTargetLocation[0];
                mDstLocation[1] = mTargetLocation[1];
                mDstLocation[2] = mTargetLocation[2];
                if ( mPLAY->mAVATAR_OBJECT[0].mServerIndex == mAttackInfo.mServerIndex2 && mPLAY->mAVATAR_OBJECT[0].mUniqueNumber == mAttackInfo.mUniqueNumber2 )
                {
                    mAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                    mAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                    mAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
                    mTRANSFER->T_PROCESS_ATTACK_SEND(&mAttackInfo);
                }
                v27 = mUTIL->ReturnMonsterDamageSound(mDataSortNumber);
                if ( v27 != -1 )
                    GSOUND::Play3(&mGDATA->mSOUND_05[v27], mDstLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                mObjType = 4;
                mMObjectIdx = mUTIL->ReturnMonsterDamageObject(mDataSortNumber);
                if ( mMObjectIdx == -1 )
                    goto LABEL_FREE_EFFECT;
                mFrame = 0.0f;
            }
        }
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE3

    #pragma region EFFECT_OBJECT_OBJ_TYPE4
    case 4:
        tFrameNum = GetTotalFrameNum4(mMObjectIdx,0);
        if ( tFrameNum < 1 )
            goto LABEL_FREE_EFFECT;
        mFrame = dTime * 30.0f + mFrame;
        if ( mFrame >= tFrameNum )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma region EFFECT_OBJECT_OBJ_TYPE4
        
    #pragma region EFFECT_OBJECT_OBJ_TYPE5
    case 5:
        if ( mObjSort == 1 )
        {
            for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mServerIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
                ;
            if ( i == mPLAY->MAX_AVATAR_OBJECT )
                goto LABEL_FREE_EFFECT;
            tMOTION = mGDATA->ReturnCharacterMotion( mPLAY->mAVATAR_OBJECT[i].mDATA.aPreviousTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aGender, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aType, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2, mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalNumber, mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalAbsorbState );
            v25 = &mPLAY->mAVATAR_OBJECT[i].mDATA.aAction;
        }
        else if ( mObjSort == 2 )
        {
            for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mIndex != mServerIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
                ;
            if ( i == mPLAY->MAX_MONSTER_OBJECT )
                goto LABEL_FREE_EFFECT;
            tMOTION = mGDATA->ReturnMonsterMotion(mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mDataSortNumber - 1, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort);
            v25 = &mPLAY->mMONSTER_OBJECT[i].mDATA.mAction;
        }
        mObjCoord->GetSObjectCoord(mSkinIndex, tCoord, v25->aFrame, v25->aLocation, v25->aFront, tMOTION, 1);
        tCoord2[0] = 0.0f;
        tCoord2[1] = v25->aFront;
        tCoord2[2] = 0.0f;
        mGDATA->mPARTICLE[mParticleNum].UpdateParticles(&mPObject, dTime, tCoord, tCoord2);
        if ( !mPObject.mCheckValidState )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE5

    #pragma region EFFECT_OBJECT_OBJ_TYPE6
    case 6:
        if ( !mGAMEOPTION->mParticleEffect )
            goto LABEL_FREE_EFFECT;
        for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mServerIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i == mPLAY->MAX_AVATAR_OBJECT || mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 32 )
            goto LABEL_FREE_EFFECT;
        tCoord[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
        tCoord[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
        tCoord[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
        tCoord2[0] = 0.0f;
        tCoord2[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aFront;
        tCoord2[2] = 0.0f;
        mGDATA->mPARTICLE[mParticleNum].UpdateParticles( &mPObject, dTime, tCoord, tCoord2);
        if ( !mPObject.mCheckValidState )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE6
        
    #pragma region EFFECT_OBJECT_OBJ_TYPE7
    case 7:
        if ( !mGAMEOPTION->mParticleEffect )
            goto LABEL_FREE_EFFECT;
        for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mServerIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i == mPLAY->MAX_AVATAR_OBJECT || mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 33 && mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 34 && mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 35 && mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 36 && mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort != 37 )
            goto LABEL_FREE_EFFECT;
        tCoord[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
        tCoord[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1];
        tCoord[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
        tCoord2[0] = 0.0f;
        tCoord2[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aFront;
        tCoord2[2] = 0.0f;
        mGDATA->mPARTICLE[mParticleNum].UpdateParticles( &mPObject, dTime, tCoord, tCoord2);
        if ( !mPObject.mCheckValidState )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE7

    #pragma region EFFECT_OBJECT_OBJ_TYPE8
    case 8:
        for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mIndex != mServerIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i == mPLAY->MAX_MONSTER_OBJECT )
            goto LABEL_FREE_EFFECT;
        tMOTION = mGDATA->ReturnMonsterMotion(mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mDataSortNumber - 1, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort);
        v25 = &mPLAY->mMONSTER_OBJECT[i].mDATA.mAction;
        mObjCoord->GetSObjectCoord(mSkinIndex, mDstLocation, v25->aFrame, v25->aLocation, v25->aFront, tMOTION, 1);
        mAngle[0] = 0.0f;
        mAngle[1] = v25->aFront;
        mAngle[2] = 0.0f;
        tFrameNum = GetTotalFrameNum5(mMObjectIdx,0);
        if ( tFrameNum < 1 )
            goto LABEL_FREE_EFFECT;
        mFrame = dTime * 30.0f + mFrame;
        if ( mFrame >= tFrameNum )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE8

    #pragma region EFFECT_OBJECT_OBJ_TYPE9
    case 9:
        for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mServerIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i == mPLAY->MAX_AVATAR_OBJECT )
            goto LABEL_FREE_EFFECT;
        tMOTION = mGDATA->ReturnCharacterMotion(mPLAY->mAVATAR_OBJECT[i].mDATA.aPreviousTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aGender, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aType, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2, mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalNumber, mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalAbsorbState );
        v25 = &mPLAY->mAVATAR_OBJECT[i].mDATA.aAction;
        mObjCoord->GetSObjectCoord(mSkinIndex, mDstLocation, v25->aFrame, v25->aLocation, v25->aFront, tMOTION, i == 0);
        mAngle[0] = 0.0f;
        mAngle[1] = v25->aFront;
        mAngle[2] = 0.0f;
        tFrameNum = GetTotalFrameNum5(mMObjectIdx,0);
        if ( tFrameNum < 1 )
            goto LABEL_FREE_EFFECT;
        mFrame = dTime * 30.0f + mFrame;
        if ( mFrame >= tFrameNum )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE9

    #pragma region EFFECT_OBJECT_OBJ_TYPE10
    case 10:
        for ( i = 0; i < mPLAY->MAX_MONSTER_OBJECT && (!mPLAY->mMONSTER_OBJECT[i].mCheckValidState || mPLAY->mMONSTER_OBJECT[i].mIndex != mServerIndex || mPLAY->mMONSTER_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i == mPLAY->MAX_MONSTER_OBJECT )
            goto LABEL_FREE_EFFECT;
        tMOTION = mGDATA->ReturnMonsterMotion(mPLAY->mMONSTER_OBJECT[i].mMONSTER_INFO->mDataSortNumber - 1, mPLAY->mMONSTER_OBJECT[i].mDATA.mAction.aSort);
        v25 = &mPLAY->mMONSTER_OBJECT[i].mDATA.mAction;
        mObjCoord->GetSObjectCoord(mSkinIndex, mDstLocation, v25->aFrame, v25->aLocation, v25->aFront, tMOTION, 1);
        mAngle[0] = 0.0f;
        mAngle[1] = v25->aFront;
        mAngle[2] = 0.0f;
        tFrameNum = GetTotalFrameNum5(mMObjectIdx,0);
        if ( tFrameNum < 1 )
            goto LABEL_FREE_EFFECT;
        mFrame = dTime * 30.0f + mFrame;
        if ( mFrame >= tFrameNum )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE10

    #pragma region EFFECT_OBJECT_OBJ_TYPE11
    case 11:
        if ( !mGAMEOPTION->mParticleEffect )
            goto LABEL_FREE_EFFECT;
        for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mServerIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i == mPLAY->MAX_AVATAR_OBJECT )
            goto LABEL_FREE_EFFECT;
        tMOTION = mGDATA->ReturnCharacterMotion(mPLAY->mAVATAR_OBJECT[i].mDATA.aPreviousTribe, mPLAY->mAVATAR_OBJECT[i].mDATA.aGender, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aType, mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aSort, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel1, mPLAY->mAVATAR_OBJECT[i].mDATA.aLevel2, mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalNumber, mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalAbsorbState );
        v25 = &mPLAY->mAVATAR_OBJECT[i].mDATA.aAction;
        mObjCoord->GetSObjectCoord(mSkinIndex, tCoord, v25->aFrame, v25->aLocation, v25->aFront, tMOTION, i == 0);
        tCoord2[0] = 0.0f;
        tCoord2[1] = v25->aFront;
        tCoord2[2] = 0.0f;
        mGDATA->mPARTICLE[mParticleNum].UpdateParticles( &mPObject, dTime, tCoord, tCoord2);
        if ( !mPObject.mCheckValidState )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE11

    #pragma region EFFECT_OBJECT_OBJ_TYPE12
    case 12:
        for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mTargetObjIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mTargetUniqueIndex); ++i )
            ;
        if ( i == mPLAY->MAX_AVATAR_OBJECT )
            goto LABEL_FREE_EFFECT;
        mTargetLocation[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
        mTargetLocation[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1] + 10.0f;
        mTargetLocation[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
        v21 = 4.5f;
        tFrameNum = GetTotalFrameNum5(mMObjectIdx,0);
        if ( tFrameNum > 0 )
        {
            mFrame = dTime * 30.0f + mFrame;
            if ( mFrame >= tFrameNum )
                mFrame = 0.0f;
        }
        v22 = mTargetLocation[0] - mDstLocation[0];
        v23 = mTargetLocation[1] - mDstLocation[1];
        v24 = mTargetLocation[2] - mDstLocation[2];
        v5 = v24 * v24 + v23 * v23 + v22 * v22;
        v20 = sqrtf(v5);
        if ( v20 > 500.0f )
            goto LABEL_FREE_EFFECT;
        if ( v20 > 0.0f )
        {
            v22 = v22 / v20;
            v23 = v23 / v20;
            v24 = v24 / v20;
        }
        mDstLocation[0] = mEffectBulletTime * dTime * v22 + mDstLocation[0];
        mDstLocation[1] = mEffectBulletTime * dTime * v23 + mDstLocation[1];
        mDstLocation[2] = mEffectBulletTime * dTime * v24 + mDstLocation[2];
        mAngle[1] = mUTIL->GetYAngle(mDstLocation[0], mDstLocation[2], mTargetLocation[0], mTargetLocation[2]);

        chkPos1 = mUTIL->ReturnLengthXYZ(mDstLocation, mLocation);
        chkPos2 = mUTIL->ReturnLengthXYZ(mTargetLocation, mDstLocation);
        chkPos3 = mUTIL->ReturnLengthXYZ(mTargetLocation, mLocation);

        if ( v21 > chkPos2 || chkPos3 < chkPos1 )
        {
            if ( mPLAY->mAVATAR_OBJECT[0].mServerIndex == mAttackInfo.mServerIndex1 && mPLAY->mAVATAR_OBJECT[0].mUniqueNumber == mAttackInfo.mUniqueNumber1 )
            {
                mAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
                mAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
                mAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
               mTRANSFER->T_PROCESS_ATTACK_SEND(&mAttackInfo);
            }
            GSOUND::Play3(&mGDATA->mSOUND_05[301], mDstLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
            mObjType = 13;
            mMObjectIdx = 157;
            mFrame = 0.0f;
        }
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE12
        
    #pragma region EFFECT_OBJECT_OBJ_TYPE13
    case 13:
        tFrameNum = GetTotalFrameNum5(mMObjectIdx,0);
        if ( tFrameNum < 1 )
            goto LABEL_FREE_EFFECT;
        mFrame = dTime * 30.0f + mFrame;
        if ( mFrame >= tFrameNum )
            goto LABEL_FREE_EFFECT;
        break;
    #pragma endregion EFFECT_OBJECT_OBJ_TYPE13

    #pragma region EFFECT_OBJECT_OBJ_TYPE14
    case 14:
        if ( !mGAMEOPTION->mParticleEffect )
            goto LABEL_FREE_EFFECT;
        for ( i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || !mPLAY->mAVATAR_OBJECT[i].mDATA.aVisibleState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mServerIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mUniqueNumber); ++i )
            ;
        if ( i != mPLAY->MAX_AVATAR_OBJECT && mPLAY->mAVATAR_OBJECT[i].mDATA.aEquipForView[8][0] == 2160 )
        {
            if ( mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalNumber && !mPLAY->mAVATAR_OBJECT[i].mDATA.aAnimalAbsorbState )
            {
                tCoord[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                tCoord[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1] + 45.0f;
                tCoord[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
            }
            else
            {
                tCoord[0] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[0];
                tCoord[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[1] + 35.0f;
                tCoord[2] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aLocation[2];
            }
            tCoord2[0] = 0.0f;
            tCoord2[1] = mPLAY->mAVATAR_OBJECT[i].mDATA.aAction.aFront;
            tCoord2[2] = 0.0f;
            mGDATA->mPARTICLE[mParticleNum].UpdateParticles( &mPObject, dTime, tCoord, tCoord2);
            if ( !mPObject.mCheckValidState )
                goto LABEL_FREE_EFFECT;
        }
        else
        {
        LABEL_FREE_EFFECT:
            Free();
        }
        return;
        #pragma endregion EFFECT_OBJECT_OBJ_TYPE14
    }
}

BOOL EFFECT_OBJECT::MoveCurve( float fStart[3], float fEnd[3], float fElapsed, float fSpeed, float fPos[3] )
{
    float v6;
    float v7;
    float v8;
    float v9;
    D3DXVECTOR2 pV;
    float v14;
    float v15;
    float v16;
    D3DXVECTOR2 pOut;
    float v18;
    float v19;
    float v20;
    float v21;
    float v24;
    
    v20 = 0.0f;
    v15 = 0.0f;
    v16 = 1.0f;
    pV.x = fEnd[0] - fStart[0];
    pV.y = fEnd[2] - fStart[2];
    D3DXVec2Normalize(&pOut, &pV);
    v9 = pV.y * pV.y + pV.x * pV.x;
    v8 = sqrtf(v9);
    v21 = v8;
    v14 = v8 / fSpeed;
    fPos[0] = pOut.x * fSpeed * fElapsed + fStart[0];
    fPos[2] = pOut.y * fSpeed * fElapsed + fStart[2];
    v24 = fEnd[1] - fStart[1];
    v18 = fElapsed / v14 * 180.0f;
    if ( v18 < 0.0f )
        v18 = 0.0f;
    if ( v18 > 180.0f )
        v18 = 180.0f;
    v7 = v18 * 0.017f;
    v6 = sinf(v7);
    v19 = v6 * v21 * 0.33f;
    v19 = v18 * 0.5f / 90.0f * v24 + v19;
    fPos[1] = fStart[1] + v19;
    if ( v18 < 180.0f )
        return FALSE;
    fPos[0] = fEnd[0];
    fPos[1] = fEnd[1];
    fPos[2] = fEnd[2];
    return TRUE;
}

#include "../Header/Protocol/MyAnimal.h"
void EFFECT_OBJECT::SetAnimalAbsorbEffect_1( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aAnimalAbsorbState )
    {
        Free();
        mCheckValidState = TRUE;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        mSkinIndex = 2;
        
        int idx = mANIMAL_SYSTEM.GetAnimalAbsorbEffect( tAVATAR_OBJECT->mDATA.aAnimalNumber );
        if ( idx == -1 )
        {
            Free();
            return;
        }
        mParticleNum = idx;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);

        //int v2 = tAVATAR_OBJECT->mDATA.aAnimalNumber;
        //if ( v2 > 1301 )
        //{
        //    if ( v2 > 7011 )
        //    {
        //        switch ( v2 )
        //        {
        //            case 17044:
        //                goto LABEL_16;
        //            case 17045:
        //                LABEL_19:
        //                mParticleNum = 28;
        //                goto LABEL_46;
        //            case 17046:
        //                LABEL_22:
        //                mParticleNum = 31;
        //                goto LABEL_46;
        //            case 17047:
        //                LABEL_25:
        //                mParticleNum = 34;
        //                goto LABEL_46;
        //            case 17048:
        //                LABEL_28:
        //                mParticleNum = 37;
        //                goto LABEL_46;
        //            case 17049:
        //                LABEL_34:
        //                mParticleNum = 43;
        //                goto LABEL_46;
        //            case 17050:
        //                LABEL_31:
        //                mParticleNum = 40;
        //                goto LABEL_46;
        //            case 17051:
        //                LABEL_37:
        //                mParticleNum = 46;
        //                goto LABEL_46;
        //            case 17058:
        //                LABEL_35:
        //                mParticleNum = 44;
        //                goto LABEL_46;
        //            case 17059:
        //                mParticleNum = 48;
        //                goto LABEL_46;
        //            case 17060:
        //                mParticleNum = 49;
        //                goto LABEL_46;
        //            case 17061:
        //                mParticleNum = 50;
        //                goto LABEL_46;
        //            default:
        //                goto LABEL_45;
        //        }
        //    }
        //    if ( v2 != 7011 )
        //    {
        //        switch ( v2 )
        //        {
        //            case 1302:
        //                mParticleNum = 27;
        //                goto LABEL_46;
        //            case 1303:
        //                mParticleNum = 30;
        //                goto LABEL_46;
        //            case 1304:
        //                goto LABEL_16;
        //            case 1305:
        //                goto LABEL_19;
        //            case 1306:
        //                goto LABEL_22;
        //            case 1307:
        //                goto LABEL_17;
        //            case 1308:
        //            LABEL_20:
        //                mParticleNum = 29;
        //                goto LABEL_46;
        //            case 1309:
        //            LABEL_23:
        //                mParticleNum = 32;
        //                goto LABEL_46;
        //            case 1313:
        //                mParticleNum = 33;
        //                goto LABEL_46;
        //            case 1314:
        //                goto LABEL_25;
        //            case 1315:
        //            LABEL_26:
        //                mParticleNum = 35;
        //                goto LABEL_46;
        //            case 1317:
        //                mParticleNum = 36;
        //                goto LABEL_46;
        //            case 1318:
        //                goto LABEL_28;
        //            case 1319:
        //            LABEL_29:
        //                mParticleNum = 38;
        //                goto LABEL_46;
        //            case 1320:
        //                mParticleNum = 42;
        //                goto LABEL_46;
        //            case 1321:
        //                goto LABEL_34;
        //            case 1322:
        //                goto LABEL_35;
        //            case 1323:
        //                mParticleNum = 39;
        //                goto LABEL_46;
        //            case 1324:
        //                goto LABEL_31;
        //            case 1325:
        //            LABEL_32:
        //                mParticleNum = 41;
        //                goto LABEL_46;
        //            case 1326:
        //                mParticleNum = 45;
        //                goto LABEL_46;
        //            case 1327:
        //                goto LABEL_37;
        //            case 1328:
        //            LABEL_38:
        //                mParticleNum = 47;
        //                goto LABEL_46;
        //            case 1329:
        //                mParticleNum = 50;
        //                goto LABEL_46;
        //            case 1330:
        //                mParticleNum = 49;
        //                goto LABEL_46;
        //            case 1331:
        //                mParticleNum = 48;
        //                goto LABEL_46;
        //            default:
        //                goto LABEL_45;
        //        }
        //    }
        //}
        //else if ( v2 != 1301 )
        //{
        //    if ( v2 > 814 )
        //    {
        //        switch ( v2 )
        //        {
        //            case 815:
        //                goto LABEL_32;
        //            case 816:
        //                goto LABEL_38;
        //            case 817:
        //                goto LABEL_23;
        //            case 818:
        //                goto LABEL_29;
        //            case 819:
        //                goto LABEL_20;
        //            case 820:
        //                goto LABEL_26;
        //            case 821:
        //                goto LABEL_35;
        //            default:
        //                goto LABEL_45;
        //        }
        //    }
        //    if ( v2 == 814 )
        //    {
        //        LABEL_17:
        //        mParticleNum = 26;
        //    }
        //    else
        //    {
        //        if ( v2 != 559 )
        //        {
        //            LABEL_45:
        //            Free();
        //            return;
        //        }
        //        LABEL_16:
        //        mParticleNum = 25;
        //    }
        //    goto LABEL_46;
        //}
        //mParticleNum = 24;
        //LABEL_46:
        //mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetAnimalAbsorbEffect_2( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aAnimalAbsorbState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        mSkinIndex = 3;

        int idx = mANIMAL_SYSTEM.GetAnimalAbsorbEffect( tAVATAR_OBJECT->mDATA.aAnimalNumber );
        if ( idx == -1 )
        {
            Free();
            return;
        }
        mParticleNum = idx;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);

//        int v2 = tAVATAR_OBJECT->mDATA.aAnimalNumber;
//        if ( v2 > 1301 )
//        {
//            if ( v2 > 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 17044:
//                        goto LABEL_16;
//                    case 17045:
//LABEL_19:
//                        mParticleNum = 28;
//                        goto LABEL_46;
//                    case 17046:
//LABEL_22:
//                        mParticleNum = 31;
//                        goto LABEL_46;
//                    case 17047:
//LABEL_25:
//                        mParticleNum = 34;
//                        goto LABEL_46;
//                    case 17048:
//LABEL_28:
//                        mParticleNum = 37;
//                        goto LABEL_46;
//                    case 17049:
//LABEL_34:
//                        mParticleNum = 43;
//                        goto LABEL_46;
//                    case 17050:
//LABEL_31:
//                        mParticleNum = 40;
//                        goto LABEL_46;
//                    case 17051:
//LABEL_37:
//                        mParticleNum = 46;
//                        goto LABEL_46;
//                    case 17058:
//LABEL_35:
//                        mParticleNum = 44;
//                        goto LABEL_46;
//                    case 17059:
//                        mParticleNum = 48;
//                        goto LABEL_46;
//                    case 17060:
//                        mParticleNum = 49;
//                        goto LABEL_46;
//                    case 17061:
//                        mParticleNum = 50;
//                        goto LABEL_46;
//                    default:
//                        goto LABEL_45;
//                }
//            }
//            if ( v2 != 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 1302:
//                        mParticleNum = 27;
//                        goto LABEL_46;
//                    case 1303:
//                        mParticleNum = 30;
//                        goto LABEL_46;
//                    case 1304:
//                        goto LABEL_16;
//                    case 1305:
//                        goto LABEL_19;
//                    case 1306:
//                        goto LABEL_22;
//                    case 1307:
//                        goto LABEL_17;
//                    case 1308:
//LABEL_20:
//                        mParticleNum = 29;
//                        goto LABEL_46;
//                    case 1309:
//LABEL_23:
//                        mParticleNum = 32;
//                        goto LABEL_46;
//                    case 1313:
//                        mParticleNum = 33;
//                        goto LABEL_46;
//                    case 1314:
//                        goto LABEL_25;
//                    case 1315:
//LABEL_26:
//                        mParticleNum = 35;
//                        goto LABEL_46;
//                    case 1317:
//                        mParticleNum = 36;
//                        goto LABEL_46;
//                    case 1318:
//                        goto LABEL_28;
//                    case 1319:
//LABEL_29:
//                        mParticleNum = 38;
//                        goto LABEL_46;
//                    case 1320:
//                        mParticleNum = 42;
//                        goto LABEL_46;
//                    case 1321:
//                        goto LABEL_34;
//                    case 1322:
//                        goto LABEL_35;
//                    case 1323:
//                        mParticleNum = 39;
//                        goto LABEL_46;
//                    case 1324:
//                        goto LABEL_31;
//                    case 1325:
//LABEL_32:
//                        mParticleNum = 41;
//                        goto LABEL_46;
//                    case 1326:
//                        mParticleNum = 45;
//                        goto LABEL_46;
//                    case 1327:
//                        goto LABEL_37;
//                    case 1328:
//LABEL_38:
//                        mParticleNum = 47;
//                        goto LABEL_46;
//                    case 1329:
//                        mParticleNum = 50;
//                        goto LABEL_46;
//                    case 1330:
//                        mParticleNum = 49;
//                        goto LABEL_46;
//                    case 1331:
//                        mParticleNum = 48;
//                        goto LABEL_46;
//                    default:
//                        goto LABEL_45;
//                }
//            }
//        }
//        else if ( v2 != 1301 )
//        {
//            if ( v2 > 814 )
//            {
//                switch ( v2 )
//                {
//                    case 815:
//                        goto LABEL_32;
//                    case 816:
//                        goto LABEL_38;
//                    case 817:
//                        goto LABEL_23;
//                    case 818:
//                        goto LABEL_29;
//                    case 819:
//                        goto LABEL_20;
//                    case 820:
//                        goto LABEL_26;
//                    case 821:
//                        goto LABEL_35;
//                    default:
//                        goto LABEL_45;
//                }
//            }
//            if ( v2 == 814 )
//            {
//LABEL_17:
//                mParticleNum = 26;
//            }
//            else
//            {
//                if ( v2 != 559 )
//                {
//LABEL_45:
//                    Free();
//                    return;
//                }
//LABEL_16:
//                mParticleNum = 25;
//            }
//            goto LABEL_46;
//        }
//        mParticleNum = 24;
//LABEL_46:
//        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetAnimalAbsorbEffect_3( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aAnimalAbsorbState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 11;
            else
                mSkinIndex = 9;
        }
        else
        {
            mSkinIndex = 7;
        }

        int idx = mANIMAL_SYSTEM.GetAnimalAbsorbEffect(tAVATAR_OBJECT->mDATA.aAnimalNumber);
        if (idx == -1)
        {
            Free();
            return;
        }
        mParticleNum = idx;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);


//        int v2 = tAVATAR_OBJECT->mDATA.aAnimalNumber;
//        if ( v2 > 1301 )
//        {
//            if ( v2 > 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 17044:
//                        goto LABEL_21;
//                    case 17045:
//LABEL_24:
//                        mParticleNum = 28;
//                        goto LABEL_51;
//                    case 17046:
//LABEL_27:
//                        mParticleNum = 31;
//                        goto LABEL_51;
//                    case 17047:
//LABEL_30:
//                        mParticleNum = 34;
//                        goto LABEL_51;
//                    case 17048:
//LABEL_33:
//                        mParticleNum = 37;
//                        goto LABEL_51;
//                    case 17049:
//LABEL_39:
//                        mParticleNum = 43;
//                        goto LABEL_51;
//                    case 17050:
//LABEL_36:
//                        mParticleNum = 40;
//                        goto LABEL_51;
//                    case 17051:
//LABEL_42:
//                        mParticleNum = 46;
//                        goto LABEL_51;
//                    case 17058:
//LABEL_40:
//                        mParticleNum = 44;
//                        goto LABEL_51;
//                    case 17059:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    case 17060:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 17061:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 != 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 1302:
//                        mParticleNum = 27;
//                        goto LABEL_51;
//                    case 1303:
//                        mParticleNum = 30;
//                        goto LABEL_51;
//                    case 1304:
//                        goto LABEL_21;
//                    case 1305:
//                        goto LABEL_24;
//                    case 1306:
//                        goto LABEL_27;
//                    case 1307:
//                        goto LABEL_22;
//                    case 1308:
//LABEL_25:
//                        mParticleNum = 29;
//                        goto LABEL_51;
//                    case 1309:
//LABEL_28:
//                        mParticleNum = 32;
//                        goto LABEL_51;
//                    case 1313:
//                        mParticleNum = 33;
//                        goto LABEL_51;
//                    case 1314:
//                        goto LABEL_30;
//                    case 1315:
//LABEL_31:
//                        mParticleNum = 35;
//                        goto LABEL_51;
//                    case 1317:
//                        mParticleNum = 36;
//                        goto LABEL_51;
//                    case 1318:
//                        goto LABEL_33;
//                    case 1319:
//LABEL_34:
//                        mParticleNum = 38;
//                        goto LABEL_51;
//                    case 1320:
//                        mParticleNum = 42;
//                        goto LABEL_51;
//                    case 1321:
//                        goto LABEL_39;
//                    case 1322:
//                        goto LABEL_40;
//                    case 1323:
//                        mParticleNum = 39;
//                        goto LABEL_51;
//                    case 1324:
//                        goto LABEL_36;
//                    case 1325:
//LABEL_37:
//                        mParticleNum = 41;
//                        goto LABEL_51;
//                    case 1326:
//                        mParticleNum = 45;
//                        goto LABEL_51;
//                    case 1327:
//                        goto LABEL_42;
//                    case 1328:
//LABEL_43:
//                        mParticleNum = 47;
//                        goto LABEL_51;
//                    case 1329:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    case 1330:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 1331:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//        }
//        else if ( v2 != 1301 )
//        {
//            if ( v2 > 814 )
//            {
//                switch ( v2 )
//                {
//                    case 815:
//                        goto LABEL_37;
//                    case 816:
//                        goto LABEL_43;
//                    case 817:
//                        goto LABEL_28;
//                    case 818:
//                        goto LABEL_34;
//                    case 819:
//                        goto LABEL_25;
//                    case 820:
//                        goto LABEL_31;
//                    case 821:
//                        goto LABEL_40;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 == 814 )
//            {
//LABEL_22:
//                mParticleNum = 26;
//            }
//            else
//            {
//                if ( v2 != 559 )
//                {
//LABEL_50:
//                    Free();
//                    return;
//                }
//LABEL_21:
//                mParticleNum = 25;
//            }
//            goto LABEL_51;
//        }
//        mParticleNum = 24;
//LABEL_51:
//        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetAnimalAbsorbEffect_4( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aAnimalAbsorbState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 12;
            else
                mSkinIndex = 10;
        }
        else
        {
            mSkinIndex = 8;
        }

        int idx = mANIMAL_SYSTEM.GetAnimalAbsorbEffect(tAVATAR_OBJECT->mDATA.aAnimalNumber);
        if (idx == -1)
        {
            Free();
            return;
        }
        mParticleNum = idx;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);

//        int v2 = tAVATAR_OBJECT->mDATA.aAnimalNumber;
//        if ( v2 > 1301 )
//        {
//            if ( v2 > 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 17044:
//                        goto LABEL_21;
//                    case 17045:
//LABEL_24:
//                        mParticleNum = 28;
//                        goto LABEL_51;
//                    case 17046:
//LABEL_27:
//                        mParticleNum = 31;
//                        goto LABEL_51;
//                    case 17047:
//LABEL_30:
//                        mParticleNum = 34;
//                        goto LABEL_51;
//                    case 17048:
//LABEL_33:
//                        mParticleNum = 37;
//                        goto LABEL_51;
//                    case 17049:
//LABEL_39:
//                        mParticleNum = 43;
//                        goto LABEL_51;
//                    case 17050:
//LABEL_36:
//                        mParticleNum = 40;
//                        goto LABEL_51;
//                    case 17051:
//LABEL_42:
//                        mParticleNum = 46;
//                        goto LABEL_51;
//                    case 17058:
//LABEL_40:
//                        mParticleNum = 44;
//                        goto LABEL_51;
//                    case 17059:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    case 17060:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 17061:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 != 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 1302:
//                        mParticleNum = 27;
//                        goto LABEL_51;
//                    case 1303:
//                        mParticleNum = 30;
//                        goto LABEL_51;
//                    case 1304:
//                        goto LABEL_21;
//                    case 1305:
//                        goto LABEL_24;
//                    case 1306:
//                        goto LABEL_27;
//                    case 1307:
//                        goto LABEL_22;
//                    case 1308:
//LABEL_25:
//                        mParticleNum = 29;
//                        goto LABEL_51;
//                    case 1309:
//LABEL_28:
//                        mParticleNum = 32;
//                        goto LABEL_51;
//                    case 1313:
//                        mParticleNum = 33;
//                        goto LABEL_51;
//                    case 1314:
//                        goto LABEL_30;
//                    case 1315:
//LABEL_31:
//                        mParticleNum = 35;
//                        goto LABEL_51;
//                    case 1317:
//                        mParticleNum = 36;
//                        goto LABEL_51;
//                    case 1318:
//                        goto LABEL_33;
//                    case 1319:
//LABEL_34:
//                        mParticleNum = 38;
//                        goto LABEL_51;
//                    case 1320:
//                        mParticleNum = 42;
//                        goto LABEL_51;
//                    case 1321:
//                        goto LABEL_39;
//                    case 1322:
//                        goto LABEL_40;
//                    case 1323:
//                        mParticleNum = 39;
//                        goto LABEL_51;
//                    case 1324:
//                        goto LABEL_36;
//                    case 1325:
//LABEL_37:
//                        mParticleNum = 41;
//                        goto LABEL_51;
//                    case 1326:
//                        mParticleNum = 45;
//                        goto LABEL_51;
//                    case 1327:
//                        goto LABEL_42;
//                    case 1328:
//LABEL_43:
//                        mParticleNum = 47;
//                        goto LABEL_51;
//                    case 1329:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    case 1330:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 1331:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//        }
//        else if ( v2 != 1301 )
//        {
//            if ( v2 > 814 )
//            {
//                switch ( v2 )
//                {
//                    case 815:
//                        goto LABEL_37;
//                    case 816:
//                        goto LABEL_43;
//                    case 817:
//                        goto LABEL_28;
//                    case 818:
//                        goto LABEL_34;
//                    case 819:
//                        goto LABEL_25;
//                    case 820:
//                        goto LABEL_31;
//                    case 821:
//                        goto LABEL_40;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 == 814 )
//            {
//LABEL_22:
//                mParticleNum = 26;
//            }
//            else
//            {
//                if ( v2 != 559 )
//                {
//LABEL_50:
//                    Free();
//                    return;
//                }
//LABEL_21:
//                mParticleNum = 25;
//            }
//            goto LABEL_51;
//        }
//        mParticleNum = 24;
//LABEL_51:
//        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetAnimalAbsorbEffect_5( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aAnimalAbsorbState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 13;
            else
                mSkinIndex = 11;
        }
        else
        {
            mSkinIndex = 9;
        }

        int idx = mANIMAL_SYSTEM.GetAnimalAbsorbEffect(tAVATAR_OBJECT->mDATA.aAnimalNumber);
        if (idx == -1)
        {
            Free();
            return;
        }
        mParticleNum = idx;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);

//        int v2 = tAVATAR_OBJECT->mDATA.aAnimalNumber;
//        if ( v2 > 1301 )
//        {
//            if ( v2 > 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 17044:
//                        goto LABEL_21;
//                    case 17045:
//LABEL_24:
//                        mParticleNum = 28;
//                        goto LABEL_51;
//                    case 17046:
//LABEL_27:
//                        mParticleNum = 31;
//                        goto LABEL_51;
//                    case 17047:
//LABEL_30:
//                        mParticleNum = 34;
//                        goto LABEL_51;
//                    case 17048:
//LABEL_33:
//                        mParticleNum = 37;
//                        goto LABEL_51;
//                    case 17049:
//LABEL_39:
//                        mParticleNum = 43;
//                        goto LABEL_51;
//                    case 17050:
//LABEL_36:
//                        mParticleNum = 40;
//                        goto LABEL_51;
//                    case 17051:
//LABEL_42:
//                        mParticleNum = 46;
//                        goto LABEL_51;
//                    case 17058:
//LABEL_40:
//                        mParticleNum = 44;
//                        goto LABEL_51;
//                    case 17059:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    case 17060:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 17061:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 != 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 1302:
//                        mParticleNum = 27;
//                        goto LABEL_51;
//                    case 1303:
//                        mParticleNum = 30;
//                        goto LABEL_51;
//                    case 1304:
//                        goto LABEL_21;
//                    case 1305:
//                        goto LABEL_24;
//                    case 1306:
//                        goto LABEL_27;
//                    case 1307:
//                        goto LABEL_22;
//                    case 1308:
//LABEL_25:
//                        mParticleNum = 29;
//                        goto LABEL_51;
//                    case 1309:
//LABEL_28:
//                        mParticleNum = 32;
//                        goto LABEL_51;
//                    case 1313:
//                        mParticleNum = 33;
//                        goto LABEL_51;
//                    case 1314:
//                        goto LABEL_30;
//                    case 1315:
//LABEL_31:
//                        mParticleNum = 35;
//                        goto LABEL_51;
//                    case 1317:
//                        mParticleNum = 36;
//                        goto LABEL_51;
//                    case 1318:
//                        goto LABEL_33;
//                    case 1319:
//LABEL_34:
//                        mParticleNum = 38;
//                        goto LABEL_51;
//                    case 1320:
//                        mParticleNum = 42;
//                        goto LABEL_51;
//                    case 1321:
//                        goto LABEL_39;
//                    case 1322:
//                        goto LABEL_40;
//                    case 1323:
//                        mParticleNum = 39;
//                        goto LABEL_51;
//                    case 1324:
//                        goto LABEL_36;
//                    case 1325:
//LABEL_37:
//                        mParticleNum = 41;
//                        goto LABEL_51;
//                    case 1326:
//                        mParticleNum = 45;
//                        goto LABEL_51;
//                    case 1327:
//                        goto LABEL_42;
//                    case 1328:
//LABEL_43:
//                        mParticleNum = 47;
//                        goto LABEL_51;
//                    case 1329:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    case 1330:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 1331:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//        }
//        else if ( v2 != 1301 )
//        {
//            if ( v2 > 814 )
//            {
//                switch ( v2 )
//                {
//                    case 815:
//                        goto LABEL_37;
//                    case 816:
//                        goto LABEL_43;
//                    case 817:
//                        goto LABEL_28;
//                    case 818:
//                        goto LABEL_34;
//                    case 819:
//                        goto LABEL_25;
//                    case 820:
//                        goto LABEL_31;
//                    case 821:
//                        goto LABEL_40;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 == 814 )
//            {
//LABEL_22:
//                mParticleNum = 26;
//            }
//            else
//            {
//                if ( v2 != 559 )
//                {
//LABEL_50:
//                    Free();
//                    return;
//                }
//LABEL_21:
//                mParticleNum = 25;
//            }
//            goto LABEL_51;
//        }
//        mParticleNum = 24;
//LABEL_51:
//        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetAnimalAbsorbEffect_6( AVATAR_OBJECT *tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState && tAVATAR_OBJECT->mDATA.aAnimalAbsorbState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 11;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender];
        if ( tAVATAR_OBJECT->mDATA.aPreviousTribe )
        {
            if ( tAVATAR_OBJECT->mDATA.aPreviousTribe == 1 )
                mSkinIndex = 14;
            else
                mSkinIndex = 12;
        }
        else
        {
            mSkinIndex = 10;
        }

        int idx = mANIMAL_SYSTEM.GetAnimalAbsorbEffect(tAVATAR_OBJECT->mDATA.aAnimalNumber);
        if (idx == -1)
        {
            Free();
            return;
        }
        mParticleNum = idx;
        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);

//        int v2 = tAVATAR_OBJECT->mDATA.aAnimalNumber;
//        if ( v2 > 1301 )
//        {
//            if ( v2 > 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 17044:
//                        goto LABEL_21;
//                    case 17045:
//LABEL_24:
//                        mParticleNum = 28;
//                        goto LABEL_51;
//                    case 17046:
//LABEL_27:
//                        mParticleNum = 31;
//                        goto LABEL_51;
//                    case 17047:
//LABEL_30:
//                        mParticleNum = 34;
//                        goto LABEL_51;
//                    case 17048:
//LABEL_33:
//                        mParticleNum = 37;
//                        goto LABEL_51;
//                    case 17049:
//LABEL_39:
//                        mParticleNum = 43;
//                        goto LABEL_51;
//                    case 17050:
//LABEL_36:
//                        mParticleNum = 40;
//                        goto LABEL_51;
//                    case 17051:
//LABEL_42:
//                        mParticleNum = 46;
//                        goto LABEL_51;
//                    case 17058:
//LABEL_40:
//                        mParticleNum = 44;
//                        goto LABEL_51;
//                    case 17059:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    case 17060:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 17061:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 != 7011 )
//            {
//                switch ( v2 )
//                {
//                    case 1302:
//                        mParticleNum = 27;
//                        goto LABEL_51;
//                    case 1303:
//                        mParticleNum = 30;
//                        goto LABEL_51;
//                    case 1304:
//                        goto LABEL_21;
//                    case 1305:
//                        goto LABEL_24;
//                    case 1306:
//                        goto LABEL_27;
//                    case 1307:
//                        goto LABEL_22;
//                    case 1308:
//LABEL_25:
//                        mParticleNum = 29;
//                        goto LABEL_51;
//                    case 1309:
//LABEL_28:
//                        mParticleNum = 32;
//                        goto LABEL_51;
//                    case 1313:
//                        mParticleNum = 33;
//                        goto LABEL_51;
//                    case 1314:
//                        goto LABEL_30;
//                    case 1315:
//LABEL_31:
//                        mParticleNum = 35;
//                        goto LABEL_51;
//                    case 1317:
//                        mParticleNum = 36;
//                        goto LABEL_51;
//                    case 1318:
//                        goto LABEL_33;
//                    case 1319:
//LABEL_34:
//                        mParticleNum = 38;
//                        goto LABEL_51;
//                    case 1320:
//                        mParticleNum = 42;
//                        goto LABEL_51;
//                    case 1321:
//                        goto LABEL_39;
//                    case 1322:
//                        goto LABEL_40;
//                    case 1323:
//                        mParticleNum = 39;
//                        goto LABEL_51;
//                    case 1324:
//                        goto LABEL_36;
//                    case 1325:
//LABEL_37:
//                        mParticleNum = 41;
//                        goto LABEL_51;
//                    case 1326:
//                        mParticleNum = 45;
//                        goto LABEL_51;
//                    case 1327:
//                        goto LABEL_42;
//                    case 1328:
//LABEL_43:
//                        mParticleNum = 47;
//                        goto LABEL_51;
//                    case 1329:
//                        mParticleNum = 50;
//                        goto LABEL_51;
//                    case 1330:
//                        mParticleNum = 49;
//                        goto LABEL_51;
//                    case 1331:
//                        mParticleNum = 48;
//                        goto LABEL_51;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//        }
//        else if ( v2 != 1301 )
//        {
//            if ( v2 > 814 )
//            {
//                switch ( v2 )
//                {
//                    case 815:
//                        goto LABEL_37;
//                    case 816:
//                        goto LABEL_43;
//                    case 817:
//                        goto LABEL_28;
//                    case 818:
//                        goto LABEL_34;
//                    case 819:
//                        goto LABEL_25;
//                    case 820:
//                        goto LABEL_31;
//                    case 821:
//                        goto LABEL_40;
//                    default:
//                        goto LABEL_50;
//                }
//            }
//            if ( v2 == 814 )
//            {
//LABEL_22:
//                mParticleNum = 26;
//            }
//            else
//            {
//                if ( v2 != 559 )
//                {
//LABEL_50:
//                    Free();
//                    return;
//                }
//LABEL_21:
//                mParticleNum = 25;
//            }
//            goto LABEL_51;
//        }
//        mParticleNum = 24;
//LABEL_51:
//        mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
    }
}

void EFFECT_OBJECT::SetSantaEffect( AVATAR_OBJECT* tAVATAR_OBJECT )
{
    if ( mGAMEOPTION->mParticleEffect && tAVATAR_OBJECT->mDATA.aVisibleState )
    {
        Free();
        mCheckValidState = 1;
        mObjType = 14;
        mObjSort = 1;
        mServerIndex = tAVATAR_OBJECT->mServerIndex;
        mUniqueNumber = tAVATAR_OBJECT->mUniqueNumber;
        mObjCoord = &mGDATA->mOBJCOORD[tAVATAR_OBJECT->mDATA.aPreviousTribe][tAVATAR_OBJECT->mDATA.aGender][0];
        mSkinIndex = 10;
        if ( mMYINFO->mUseAvatar.aEquip[8][0] == 2160 )
        {
            mParticleNum = 51;
            mGDATA->mPARTICLE[mParticleNum].InitParticles(&mPObject);
        }
        else
        {
            Free();
        }
    }
}
