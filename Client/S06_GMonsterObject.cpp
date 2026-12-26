#include "H01_Platform.h"
#include "H07_GUI.h"

void MONSTER_OBJECT::Init( void )
{
    mCheckValidState = FALSE;
}

void MONSTER_OBJECT::Free( void )
{
    mCheckValidState = FALSE;
}

void MONSTER_OBJECT::Draw( int tDrawSort, int tObjIndex, float dTime )
{
    float tLength;
    int tTowerType;
    int tTowerIndex;
    int tZoneIndex;
    float tA[3] = {0};
    int v15 = 0;
    int mobjIndex;
    GMOTION *tMOTION;

    if ( !mCheckValidState || tDrawSort < 1 || tDrawSort > 2 || !mMONSTER_INFO )
        return;
    tLength = (float)mMONSTER_INFO->mSize[1];
    if ( !mUTIL->CheckPossibleDrawMeWithCamera(mDATA.mAction.aLocation, tLength) )
        return;

    //float tScale[3];
    //if (mMONSTER_INFO->mIndex == 726)
    //{
    //    tScale[0] = tScale[1] = tScale[2] = 0.1f;
    //}
    //else
    //{
    //    tScale[0] = tScale[1] = tScale[2] = 1.0f;
    //}
    float *tScale = NULL;
    //if ((mGXD->mKeyboardImmediateData[DIK_LCONTROL] & 0x80) != 0)
    //    tScale[0] = tScale[1] = tScale[2] = 0.1f;
    //else
    //    tScale[0] = tScale[1] = tScale[2] = 1.0f;

    tA[0] = 0.0f;
    tA[1] = mDATA.mAction.aFront;
    tA[2] = 0.0f;
    if ( mMONSTER_INFO->mIndex >= 589 && mMONSTER_INFO->mIndex <= 600 )
    {
        tZoneIndex = mCHUGSOUNG_WAR_UI->ZoneIndex(mMYINFO->mPresentZoneNumber);
        if ( tZoneIndex != -1 )
        {
            tTowerType = mCHUGSOUNG_WAR_UI->mState1Tower[tZoneIndex] % 100;
            tTowerIndex = mCHUGSOUNG_WAR_UI->mState1Tower[tZoneIndex] / 100;
            if ( tTowerIndex == 1 || tTowerIndex == 3 || tTowerIndex == 5 || tTowerIndex == 7 )
            {
                mobjIndex = mUTIL->ReturnChugSoungWarObject(tTowerType, tTowerIndex);
                if ( mobjIndex != -1 )
                {
                    DisplayMObject4( mobjIndex, tDrawSort, mDATA.mAction.aFrame, mDATA.mAction.aLocation, tA, 1);
                    if ( mDATA.mAction.aFrame >= 41.0f )
                        mDATA.mAction.aFrame = 0.0f;
                }
                return;
            }
            if ( tTowerType == 3 )
                DisplayMObject5( tTowerIndex / 2 + 235,tDrawSort, 0.0f, mDATA.mAction.aLocation, tA, 1);
        }
    }
    tMOTION = mGDATA->ReturnMonsterMotion(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);

    float aFrame = 0.0f;
    float aLocation[3] = {0};
    float aFront = cFront;
    if ( c26 )
    {
        aLocation[0] = c33Location[0];
        aLocation[1] = c33Location[1];
        aLocation[2] = c33Location[2];
    }
    else
    {
        aLocation[0] = mDATA.mAction.aLocation[0];
        aLocation[1] = mDATA.mAction.aLocation[1];
        aLocation[2] = mDATA.mAction.aLocation[2];
        aFrame = mDATA.mAction.aFrame;
        aFront = mDATA.mAction.aFront;
    }
    mGDATA->mMONSTER_HEAD[mMONSTER_INFO->mDataSortNumber - 1][0].DisplaySObject(tDrawSort, aFrame, aLocation, aFront, tLength, tMOTION, 1, tScale);
    if ( mMONSTER_INFO->mType == 2 )
    {
        if ( mGAMEOPTION->mMetureMode == 1 )
        {
            v15 = 3 - int((float)mDATA.mLifeValue * 100.0f / (float)mMONSTER_INFO->mLife) / 30;
        }
    }
    else if ( mMONSTER_INFO->mIndex == 1141 || mMONSTER_INFO->mIndex == 1142 || mMONSTER_INFO->mIndex == 1143 || mMONSTER_INFO->mIndex == 1144 )
    {
        if ( mDATA.mLifeValue <= 0 )
            v15 = 1;
    }
    mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][v15].DisplaySObject(tDrawSort, mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, tLength, tMOTION, 1, tScale);

    tA[0] = 0.0f;
    tA[1] = mDATA.mAction.aFront;
    tA[2] = 0.0f;
    mobjIndex = -1;
    switch ( mDATA.mAction.aSort )
    {
    case 0:
        mobjIndex = mUTIL->ReturnMonsterCreateObject(mMONSTER_INFO->mDataSortNumber);
        break;
    case 5:
        mobjIndex = mUTIL->ReturnMonsterAttackObject(mMONSTER_INFO->mDataSortNumber);
        break;
    case 7:
        mobjIndex = mUTIL->ReturnMonsterSkillObject(mMONSTER_INFO->mDataSortNumber);
        break;
    case 12:
        mobjIndex = mUTIL->ReturnMonsterDeathObject(mMONSTER_INFO->mDataSortNumber);
        break;
    }
    if (mobjIndex != -1)
        DisplayMObject4( mobjIndex, tDrawSort, mDATA.mAction.aFrame, mDATA.mAction.aLocation, tA, 0, tScale);
    if ( c36Active )//light cloud effect
        DisplayMObject5( 67, tDrawSort, c37Frame, mDATA.mAction.aLocation, tA, 0, tScale);
    if ( c38Active )//fire effect
        DisplayMObject5( 68, tDrawSort, c39Frame, mDATA.mAction.aLocation, tA, 0, tScale);
    if ( c40Active )//light area effect
        DisplayMObject4( 138, tDrawSort, c41Frame, mDATA.mAction.aLocation, tA, 0, tScale);
}

void MONSTER_OBJECT::DrawShadow( int tObjIndex, float dTime )
{
    #ifdef USE_SHADOW
    GMOTION *a7;

    if ( mCheckValidState )
    {
        if ( mUTIL->ReturnLengthXYZ(mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
        {
            if ( mUTIL->CheckPossibleDrawMeWithCamera(mDATA.mAction.aLocation, (float)mMONSTER_INFO->mSize[1]) )
            {
                a7 = mGDATA->ReturnMonsterMotion(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
                if (!a7)
                    return;
                if ( c26 )
                    GSOBJECT::DisplaySObjectShadow(&mGDATA->mMONSTER_HEAD[mMONSTER_INFO->mDataSortNumber - 1][0], 0.0f, c33, cFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, a7, 1);
                else
                    GSOBJECT::DisplaySObjectShadow(&mGDATA->mMONSTER_HEAD[mMONSTER_INFO->mDataSortNumber - 1][0], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, a5, &mGDATA->mZONE, a7, 1);
                if ( mMONSTER_INFO->mType == 2 )
                {
                    if ( mGAMEOPTION->mMetureMode == 1 )
                    {
                        GSOBJECT::DisplaySObjectShadow(&& mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][(3 - int((float)mDATA.mLifeValue * 100.0f / (float)mMONSTER_INFO->mLife) / 30)], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, a7, 1);
                        return;
                    }
                    goto LABEL_10;
                }
                if ( mMONSTER_INFO->mIndex == 1141 || mMONSTER_INFO->mIndex == 1142 || mMONSTER_INFO->mIndex == 1143 || mMONSTER_INFO->mIndex == 1144 )
                {
                    if ( mDATA.mLifeValue > 0 )
                    {
                        LABEL_10:
                        GSOBJECT::DisplaySObjectShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][0], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, a7, 1);
                        return;
                    }
                    GSOBJECT::DisplaySObjectShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][1], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, a5a, &mGDATA->mZONE, a7, 1);
                }
                else
                {
                    GSOBJECT::DisplaySObjectShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][0], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, a7, 1);
                }
            }
        }
    }
    #endif
}

void MONSTER_OBJECT::DrawLowShadow( int tObjIndex, float dTime )
{
    #ifdef USE_SHADOW
    GMOTION *tMOTION;

    if ( mCheckValidState )
    {
        if ( mUTIL->ReturnLengthXYZ(mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation) <= 300.0f )
        {
            if ( mUTIL->CheckPossibleDrawMeWithCamera(mDATA.mAction.aLocation, (float)mMONSTER_INFO->mSize[1]) )
            {
                tMOTION = mGDATA->ReturnMonsterMotion(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
                if ( c26 )
                    GSOBJECT::DisplaySObjectLowShadow(mGDATA->mMONSTER_HEAD[mMONSTER_INFO->mDataSortNumber - 1], 0.0f, c33, cFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, tMOTION, 1);
                else
                    GSOBJECT::DisplaySObjectLowShadow(mGDATA->mMONSTER_HEAD[mMONSTER_INFO->mDataSortNumber - 1], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, tMOTION, 1);
                if ( mMONSTER_INFO->mType == 2 )
                {
                    if ( mGAMEOPTION->mMetureMode == 1 )
                    {
                        GSOBJECT::DisplaySObjectLowShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][(3 - int((float)mDATA.mLifeValue * 100.0f / (float)mMONSTER_INFO->mLife) / 30)], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, tMOTION, 1);
                        return;
                    }
                    goto LABEL_10;
                }
                if ( mMONSTER_INFO->mIndex == 1141 || mMONSTER_INFO->mIndex == 1142 || mMONSTER_INFO->mIndex == 1143 || mMONSTER_INFO->mIndex == 1144 )
                {
                    if ( mDATA.mLifeValue > 0 )
                    {
                        LABEL_10:
                        GSOBJECT::DisplaySObjectLowShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][0], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, tMOTION, 1);
                        return;
                    }
                    GSOBJECT::DisplaySObjectLowShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][1], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, tMOTION, 1);
                }
                else
                {
                    GSOBJECT::DisplaySObjectLowShadow(&mGDATA->mMONSTER_BODY[mMONSTER_INFO->mDataSortNumber - 1][0], mDATA.mAction.aFrame, mDATA.mAction.aLocation, mDATA.mAction.aFront, (float)mMONSTER_INFO->mSize[1], &mGDATA->mZONE, tMOTION, 1);
                }
            }
        }
    }
    #endif
}

void MONSTER_OBJECT::DrawInfo( int tObjIndex, float dTime )
{
    float tCoord[3] = { 0 };
    float fSize;

    if ( !mCheckValidState )
        return;
    if ( mUTIL->CheckPossibleDrawMeWithCamera(mDATA.mAction.aLocation, (float)mMONSTER_INFO->mSize[1]) )
    {
        fSize = (float)mMONSTER_INFO->mSize[1];
        if (fSize >= 150.0f)
            fSize = 50.0f;

        tCoord[0] = mDATA.mAction.aLocation[0];
        tCoord[1] = float(fSize + mMONSTER_INFO->mSize[3] + 1) + mDATA.mAction.aLocation[1];
        tCoord[2] = mDATA.mAction.aLocation[2];
        mUTIL->DrawFont3D( mMONSTER_INFO->mName, tCoord, mUTIL->ReturnMonsterNameColor(this) );
    }
}

void MONSTER_OBJECT::PlayActionSound( int tObjIndex )
{
    GSOUND *v2;

    if ( !mCheckValidState )
        return;

    v2 = mGDATA->ReturnMonsterSound(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    GSOUND::Play3(v2, mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
}

//void MONSTER_OBJECT__DrawHPBar(void)
//{
//    float tCoord[3];
//
//    if (!mCheckValidState || mDATA.mLifeValue < 1)
//        return;
//    if (mGAMEOPTION->mDisplayStat == 1)
//    {
//        if ( !mUTIL->CheckPossibleDrawMeWithCamera(mDATA.mAction.aLocation, (float)mMONSTER_INFO->mSize[1]+50) )
//            return;
//
//        int sX, sY, tHPImg;
//        tCoord[0] = mDATA.mAction.aLocation[0];
//        tCoord[1] = mDATA.mAction.aLocation[1] - 2.0f;
//        tCoord[2] = mDATA.mAction.aLocation[2];
//        if (GXD::WorldCoordToScreenCoord(tCoord, &sX, &sY))
//        {
//            if (mDATA.mLifeValue <= 0)
//            {
//                tHPImg = 1375;
//            }
//            else
//            {
//                tHPImg = int((float)mDATA.mLifeValue * 48.0f / (float)mMONSTER_INFO->mLife) + 1376;
//                if (tHPImg > 1424)
//                    tHPImg = 1424;
//            }
//            GIMAGE2D::Display(&mGDATA->mUI_MAIN[tHPImg], sX - 44, sY);
//        }
//    }
//}

void MONSTER_OBJECT::InitForCreate( int tObjIndex )
{
    int index01;

    if (!mCheckValidState)
        return;


    c02 = 0;
    c26 = 0;
    c36Active = 0;
    c38Active = 0;
    c40Active = 0;
    switch (mMONSTER_INFO->mDataSortNumber)
    {
    case 42:
    case 44:
    case 46:
    case 59:
    case 61:
    case 64:
    case 65:
    case 67:
    case 74:
    case 75:
    case 76:
    case 85:
    case 89:
        if (mMONSTER_INFO->mSpecialType >= 2 && mMONSTER_INFO->mSpecialType <= 6)
        {
            for (index01 = 0; index01 < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[index01].mCheckValidState; index01++)
                ;
            if (index01 < mPLAY->MAX_EFFECT_OBJECT)
                mPLAY->mEFFECT_OBJECT[index01].SetZone175TypeMonsterEffect( 1, this);
        }
        break;
    case 48:
    case 53:
    case 62:
    case 66:
    case 72:
    case 81:
        if (mMONSTER_INFO->mSpecialType >= 2 && mMONSTER_INFO->mSpecialType <= 6)
        {
            for (index01 = 0; index01 < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[index01].mCheckValidState; index01++)
                ;
            if (index01 < mPLAY->MAX_EFFECT_OBJECT)
                mPLAY->mEFFECT_OBJECT[index01].SetZone175TypeMonsterEffect(2, this);
        }
        break;
    }
}

void MONSTER_OBJECT::InitForAction( int tObjIndex )
{
    GMOTION *v3;
    float v6;
    float v7;
    float v8;
    float v9;
    float v13;
    float v14;
    float v15;
    float v16;
    float tCoord[3];
    int i;
    float v19;

    if ( !mCheckValidState )
        return;

    PlayActionSound(tObjIndex);
    c02 = 0;
    c23 = 0;
    switch (mDATA.mAction.aSort)
    {
    case 0:
        if (mMONSTER_INFO->mType == 4)
        {
            if ((mMYINFO->mUseAvatar.aQuestInfo[2] == 1 || mMYINFO->mUseAvatar.aQuestInfo[2] == 5) && mMYINFO->mUseAvatar.aQuestInfo[3] == mMONSTER_INFO->mIndex)
            {
                if (strcmp(mMONSTER_INFO->mChatInfo[0], aEmptyChar))
                {
                    c36Active = 1;
                    c37Frame = 0.0f;
                    mBOARDUI->Set(6, 1, mMONSTER_INFO->mChatInfo[0], aEmptyChar);
                }
            }
        }
        else
        {
            if (strcmp(mMONSTER_INFO->mChatInfo[0], aEmptyChar))
                mBOARDUI->Set(8, 1, mMONSTER_INFO->mChatInfo[0], aEmptyChar);
            if (mMONSTER_INFO->mIndex >= 589 && mMONSTER_INFO->mIndex <= 600)
                GSOUND::Play3(&mGDATA->mSOUND_05[398], mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        }
        return;
    case 5:
        switch (mMONSTER_INFO->mAttackType)
        {
        case 1:
        case 2:
            c02 = 1;
            c03 = 1;
            c04 = 1;
            c05 = 0;
            break;
        case 3:
        case 4:
            if (mUTIL->ReturnMonsterBulletObject(mMONSTER_INFO->mDataSortNumber) == -1)
            {
                c02 = 1;
                c03 = 1;
            }
            else
            {
                c02 = 1;
                c03 = 2;
            }
            c04 = 1;
            c05 = 0;
            break;
        case 5:
        case 6:
            c02 = 1;
            c03 = 1;
            c04 = 2;
            c05 = 0;
            break;
        default:
            return;
        }
        return;
    case 7:
        c02 = 1;
        c03 = 0;
        c04 = 0;
        c05 = 0;
        return;
    case 12:
        c23 = 1;
        if (c19)
            mDeathSpeedFrame = float(2 * mMONSTER_INFO->mDeathSpeed);
        else
            mDeathSpeedFrame = (float)mMONSTER_INFO->mDeathSpeed;
        if (mDATA.mAction.aSkillNumber == 1)
        {
            if (mGAMEOPTION->mMetureMode == 1)
            {
                c26 = 1;
                v9 = sinf(mDATA.mAction.aFront * D3DXToRadian(1.0f) );
                v13 = v9;
                v8 = cosf(mDATA.mAction.aFront * D3DXToRadian(1.0f) );
                v15 = v8;
                v7 = v8 * v8 + 0.0f * 0.0f + v13 * v13;
                v6 = sqrtf(v7);
                v19 = v6;
                if (v6 > 0.0f)
                {
                    v13 = v9 / v19;
                    v15 = v8 / v19;
                }
                v14 = v13 * 50.0f;
                v16 = v15 * 50.0f;
                c27Location[0] = v14;
                c27Location[1] = float(rand() % 51 + 50);
                c27Location[2] = v16;
                c30 = rand() % 6 + 5;
                c31 = 0;
                v3 = mGDATA->ReturnMonsterMotion(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
                mGDATA->mMONSTER_WEAPON[mMONSTER_INFO->mDataSortNumber - 1][0].GetSObjectCoord(1, tCoord, 0.0f, mDATA.mAction.aLocation, mDATA.mAction.aFront, v3, 1);
                c32 = tCoord[1] - mDATA.mAction.aLocation[1];
                CopyMemory(c33Location, mDATA.mAction.aLocation, 12);
                cFront = mDATA.mAction.aFront;
            }
        }
        else if (mMONSTER_INFO->mIndex < 589 || mMONSTER_INFO->mIndex > 600)
        {
            GSOUND::Play3(&mGDATA->mSOUND_05[289], mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        }
        else
        {
            GSOUND::Play3(&mGDATA->mSOUND_05[399], mDATA.mAction.aLocation, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
        }
        if (mMONSTER_INFO->mDamageType == 2)
        {
            for (i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i)
                ;
            if (i != mPLAY->MAX_EFFECT_OBJECT)
            {
                if (mDATA.mAction.aSkillNumber == 1)
                {
                    mPLAY->mEFFECT_OBJECT[i].SetBloodForMonster(this, 7);
                }
                else
                {
                    if (c14Sort == 1)
                    {
                        switch (c15Sort)
                        {
                        case 1:
                        case 2:
                        case 3:
                            mPLAY->mEFFECT_OBJECT[i].SetBloodForMonster(this, 3 + c15Sort);
                            break;
                        }
                    }
                    else if (c14Sort == 2)
                    {
                        mPLAY->mEFFECT_OBJECT[i].SetBloodForMonster(this, 5);
                    }
                }
            }
        }
        if (mMONSTER_INFO->mType == 4)
        {
            if ((mMYINFO->mUseAvatar.aQuestInfo[2] == 1 || mMYINFO->mUseAvatar.aQuestInfo[2] == 5) && mMYINFO->mUseAvatar.aQuestInfo[3] == mMONSTER_INFO->mIndex && strcmp(mMONSTER_INFO->mChatInfo[1], aEmptyChar))
            {
                c38Active = 1;
                c39Frame = 0.0f;
                mBOARDUI->Set(7, 1, mMONSTER_INFO->mChatInfo[1], aEmptyChar);
            }
        }
        else if (strcmp(mMONSTER_INFO->mChatInfo[1], aEmptyChar))
        {
            mBOARDUI->Set(9, 1, mMONSTER_INFO->mChatInfo[1], aEmptyChar);
        }
        break;
    }
}

void MONSTER_OBJECT::Update( int tObjIndex, float dTime )
{
    float v3;
    float v8[3];
    int i;
    int v10;
    float v11[3];

    if ( !mCheckValidState )
        return;

    if (c36Active)
    {
        c37Frame = dTime * 30.0f + c37Frame;
        if (c37Frame >= GetTotalFrameNum5(67,0))
            c36Active = 0;
    }
    if (c38Active)
    {
        c39Frame = dTime * 30.0f + c39Frame;
        if (c39Frame >= GetTotalFrameNum5(68,0))
            c38Active = 0;
    }
    if (c40Active)
    {
        c41Frame = dTime * 30.0f + c41Frame;
        if (c41Frame >= GetTotalFrameNum4(138,0))
            c40Active = 0;
    }
    if (mDATA.mAction.aSort == 5)
    {
        if (c02 == 1)
        {
            v10 = 0;
            if (c05)
            {
                if (!mPLAY->CheckMAttackFrame(mMONSTER_INFO, mDATA.mAction.aFrame))
                    c05 = 0;
            }
            else if (mPLAY->CheckMAttackFrame(mMONSTER_INFO, mDATA.mAction.aFrame))
            {
                c05 = 1;
                v10 = 1;
            }
            if (v10 == 1)
            {
                if (mMONSTER_INFO->mDataSortNumber == 113 || mMONSTER_INFO->mSpecialType == 18)
                    goto LABEL_32;
                for (i = 0; i < mPLAY->MAX_AVATAR_OBJECT && (!mPLAY->mAVATAR_OBJECT[i].mCheckValidState || mPLAY->mAVATAR_OBJECT[i].mServerIndex != mDATA.mAction.aTargetObjectIndex || mPLAY->mAVATAR_OBJECT[i].mUniqueNumber != mDATA.mAction.aTargetObjectUniqueNumber); ++i)
                    ;
                if (i != mPLAY->MAX_AVATAR_OBJECT)
                {
                LABEL_32:
                    if (c03 == 1)
                    {
                        if (c04 == 1)
                        {
                            ProcessGAttackPacket();
                        }
                        else if (c04 == 2)
                        {
                            ProcessRAttackPacket();
                        }
                    }
                    else if (c03 == 2)
                    {
                        ProcessBAttackPacket();
                    }
                }
            }
        }
    }
    else if (mDATA.mAction.aSort == 7 && c02 == 1)
    {
        v10 = 0;
        if (c05)
        {
            if (!mPLAY->CheckMSkillFrame(mMONSTER_INFO, mDATA.mAction.aFrame))
                c05 = 0;
        }
        else if (mPLAY->CheckMSkillFrame(mMONSTER_INFO, mDATA.mAction.aFrame))
        {
            c05 = 1;
            v10 = 1;
        }
        if (v10 == 1)
            ProcessSAttackPacket();
    }
    if (c26)
    {
        if (c31 < c30)
        {
            CopyMemory(v8, c33Location, 12);
            c27Location[1] = dTime * -300.0f + c27Location[1];
            c33Location[0] = c27Location[0] * dTime + c33Location[0];
            c33Location[1] = c27Location[1] * dTime + c33Location[1];
            c33Location[2] = c27Location[2] * dTime + c33Location[2];
            CopyMemory(v11, c33Location, 12);
            v3 = v8[1] + 20.0f;
            if (mGDATA->mZONE.mWORLD.GetYCoord(v11[0], v11[2], &v11[1], 1, v3, 0, 0))
            {
                if (c33Location[1] < v11[1] - c32)
                {
                    ++c31;
                    c33Location[1] = v11[1] - c32;
                    if (c31 == 1)
                        GSOUND::Play3(&mGDATA->mSOUND_05[26], c33Location, mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation);
                }
            }
        }
    }
    switch (mDATA.mAction.aSort)
    {
    case 0:
        A001( tObjIndex, dTime);
        break;
    case 1:
        A002( tObjIndex, dTime);
        break;
    case 3:
        A004( tObjIndex, dTime);
        break;
    case 4:
        A005( tObjIndex, dTime);
        break;
    case 5:
        A006( tObjIndex, dTime);
        break;
    case 7:
        A008( tObjIndex, dTime);
        break;
    case 8:
        A009( tObjIndex, dTime);
        break;
    case 12:
        A013( tObjIndex, dTime);
        break;
    case 19:
        A020( tObjIndex, dTime);
        break;
    }
}

void  MONSTER_OBJECT::ProcessGAttackPacket( void )
{
    ATTACK_FOR_PROTOCOL tAttackInfo = { 0 };

    if ( mPLAY->mAVATAR_OBJECT[0].mServerIndex == mDATA.mAction.aTargetObjectIndex && mPLAY->mAVATAR_OBJECT[0].mUniqueNumber == mDATA.mAction.aTargetObjectUniqueNumber )
    {
        tAttackInfo.mCase = 4;
        tAttackInfo.mServerIndex1 = mIndex;
        tAttackInfo.mUniqueNumber1 = mUniqueNumber;
        tAttackInfo.mServerIndex2 = mPLAY->mAVATAR_OBJECT[0].mServerIndex;
        tAttackInfo.mUniqueNumber2 = mPLAY->mAVATAR_OBJECT[0].mUniqueNumber;
        tAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
        tAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
        tAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
        tAttackInfo.mAttackActionValue1 = 1;
        tAttackInfo.mAttackActionValue2 = 0;
        tAttackInfo.mAttackActionValue3 = 0;
        tAttackInfo.mAttackActionValue4 = 0;
        mTRANSFER->T_PROCESS_ATTACK_SEND(&tAttackInfo);
    }
}

void  MONSTER_OBJECT::ProcessRAttackPacket( void )
{
    ATTACK_FOR_PROTOCOL tAttackInfo = {0};

    if ( mMONSTER_INFO->mRadiusInfo[0] >= mUTIL->ReturnLengthXYZ(mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation, mDATA.mAction.aLocation) )
    {
        tAttackInfo.mCase = 4;
        tAttackInfo.mServerIndex1 = mIndex;
        tAttackInfo.mUniqueNumber1 = mUniqueNumber;
        tAttackInfo.mServerIndex2 = mPLAY->mAVATAR_OBJECT[0].mServerIndex;
        tAttackInfo.mUniqueNumber2 = mPLAY->mAVATAR_OBJECT[0].mUniqueNumber;
        tAttackInfo.mSenderLocation[0] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[0];
        tAttackInfo.mSenderLocation[1] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[1];
        tAttackInfo.mSenderLocation[2] = mPLAY->mAVATAR_OBJECT[0].mDATA.aAction.aLocation[2];
        tAttackInfo.mAttackActionValue1 = 1;
        tAttackInfo.mAttackActionValue2 = 0;
        tAttackInfo.mAttackActionValue3 = 0;
        tAttackInfo.mAttackActionValue4 = 0;
        mTRANSFER->T_PROCESS_ATTACK_SEND(&tAttackInfo);
    }
}

void  MONSTER_OBJECT::ProcessBAttackPacket( void )
{
    int i;

    for ( i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i )
        ;
    if ( i != mPLAY->MAX_EFFECT_OBJECT )
    {
        mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 1;
        mPLAY->mEFFECT_OBJECT[i].mObjType = 3;
        mPLAY->mEFFECT_OBJECT[i].mObjSort = 2;
        mPLAY->mEFFECT_OBJECT[i].mServerIndex = mIndex;
        mPLAY->mEFFECT_OBJECT[i].mUniqueNumber = mUniqueNumber;
        mPLAY->mEFFECT_OBJECT[i].mDataSortNumber = mMONSTER_INFO->mDataSortNumber;
        mPLAY->mEFFECT_OBJECT[i].mEffectTargetSort = 1;
        mPLAY->mEFFECT_OBJECT[i].mTargetObjIndex = mDATA.mAction.aTargetObjectIndex;
        mPLAY->mEFFECT_OBJECT[i].mTargetUniqueIndex = mDATA.mAction.aTargetObjectUniqueNumber;
        mPLAY->mEFFECT_OBJECT[i].mActivebb08 = 0;
        mPLAY->mEFFECT_OBJECT[i].mActivebb11 = 0;
        if ( mMONSTER_INFO->mDataSortNumber == 113 )
        {
            mPLAY->mEFFECT_OBJECT[i].mActivebb08 = 1;
            switch ( mMONSTER_INFO->mSpecialType )
            {
                case 18:
                    mPLAY->mEFFECT_OBJECT[i].mActivebb09 = 0;
                    break;
                case 35:
                    mPLAY->mEFFECT_OBJECT[i].mActivebb09 = mMYINFO->mUseAvatar.aTribe == 0 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(0);
                    break;
                case 36:
                    mPLAY->mEFFECT_OBJECT[i].mActivebb09 = mMYINFO->mUseAvatar.aTribe == 1 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(1);
                    break;
                case 37:
                    mPLAY->mEFFECT_OBJECT[i].mActivebb09 = mMYINFO->mUseAvatar.aTribe == 2 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(2);
                    break;
                case 38:
                    mPLAY->mEFFECT_OBJECT[i].mActivebb09 = mMYINFO->mUseAvatar.aTribe == 3 || mMYINFO->mUseAvatar.aTribe == mPLAY->ReturnAllianceTribe(3);
                    break;
            }
            mPLAY->mEFFECT_OBJECT[i].mFramebb10 = 0.0f;
        }
        mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = mUTIL->ReturnMonsterBulletObject(mMONSTER_INFO->mDataSortNumber);
        if ( mPLAY->mEFFECT_OBJECT[i].mMObjectIdx == -1 )
        {
            mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 0;
        }
        else
        {
            mPLAY->mEFFECT_OBJECT[i].mFrame = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mDstLocation[0] = mDATA.mAction.aLocation[0];
            mPLAY->mEFFECT_OBJECT[i].mDstLocation[1] = mMONSTER_INFO->mBulletInfo[0] + mDATA.mAction.aLocation[1];
            mPLAY->mEFFECT_OBJECT[i].mDstLocation[2] = mDATA.mAction.aLocation[2];
            mPLAY->mEFFECT_OBJECT[i].mAngle[0] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAngle[1] = mDATA.mAction.aFront;
            mPLAY->mEFFECT_OBJECT[i].mAngle[2] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mLocation[0] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[0];
            mPLAY->mEFFECT_OBJECT[i].mLocation[1] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[1];
            mPLAY->mEFFECT_OBJECT[i].mLocation[2] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[2];
            mPLAY->mEFFECT_OBJECT[i].mTargetLocation[0] = mDATA.mAction.aTargetLocation[0];
            mPLAY->mEFFECT_OBJECT[i].mTargetLocation[1] = mDATA.mAction.aTargetLocation[1];
            mPLAY->mEFFECT_OBJECT[i].mTargetLocation[2] = mDATA.mAction.aTargetLocation[2];
            mPLAY->mEFFECT_OBJECT[i].mEffectBulletTime = (float)mMONSTER_INFO->mBulletInfo[1];
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mCase = 4;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mServerIndex1 = mIndex;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mUniqueNumber1 = mUniqueNumber;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mServerIndex2 = mDATA.mAction.aTargetObjectIndex;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mUniqueNumber2 = mDATA.mAction.aTargetObjectUniqueNumber;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[0] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[1] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[2] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue1 = 1;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue2 = 0;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue3 = 0;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue4 = 0;
        }
    }
}

void  MONSTER_OBJECT::ProcessSAttackPacket( void )
{
    int i;

    for ( i = 0; i < mPLAY->MAX_EFFECT_OBJECT && mPLAY->mEFFECT_OBJECT[i].mCheckValidState; ++i )
        ;
    if ( i != mPLAY->MAX_EFFECT_OBJECT )
    {
        mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 1;
        mPLAY->mEFFECT_OBJECT[i].mObjType = 3;
        mPLAY->mEFFECT_OBJECT[i].mObjSort = 2;
        mPLAY->mEFFECT_OBJECT[i].mServerIndex = mIndex;
        mPLAY->mEFFECT_OBJECT[i].mUniqueNumber = mUniqueNumber;
        mPLAY->mEFFECT_OBJECT[i].mDataSortNumber = mMONSTER_INFO->mDataSortNumber;
        mPLAY->mEFFECT_OBJECT[i].mEffectTargetSort = 1;
        mPLAY->mEFFECT_OBJECT[i].mTargetObjIndex = mDATA.mAction.aTargetObjectIndex;
        mPLAY->mEFFECT_OBJECT[i].mTargetUniqueIndex = mDATA.mAction.aTargetObjectUniqueNumber;
        mPLAY->mEFFECT_OBJECT[i].mActivebb08 = 0;
        mPLAY->mEFFECT_OBJECT[i].mActivebb11 = 1;
        mPLAY->mEFFECT_OBJECT[i].mMObjectIdx = mUTIL->ReturnMonsterBulletObject(mMONSTER_INFO->mDataSortNumber);
        if ( mPLAY->mEFFECT_OBJECT[i].mMObjectIdx == -1 )
        {
            mPLAY->mEFFECT_OBJECT[i].mCheckValidState = 0;
        }
        else
        {
            mPLAY->mEFFECT_OBJECT[i].mFrame = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mDstLocation[0] = mDATA.mAction.aLocation[0];
            mPLAY->mEFFECT_OBJECT[i].mDstLocation[1] = mMONSTER_INFO->mBulletInfo[0] + mDATA.mAction.aLocation[1];
            mPLAY->mEFFECT_OBJECT[i].mDstLocation[2] = mDATA.mAction.aLocation[2];
            mPLAY->mEFFECT_OBJECT[i].mAngle[0] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAngle[1] = mDATA.mAction.aFront;
            mPLAY->mEFFECT_OBJECT[i].mAngle[2] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mLocation[0] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[0];
            mPLAY->mEFFECT_OBJECT[i].mLocation[1] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[1];
            mPLAY->mEFFECT_OBJECT[i].mLocation[2] = mPLAY->mEFFECT_OBJECT[i].mDstLocation[2];
            mPLAY->mEFFECT_OBJECT[i].mTargetLocation[0] = mDATA.mAction.aTargetLocation[0];
            mPLAY->mEFFECT_OBJECT[i].mTargetLocation[1] = mDATA.mAction.aTargetLocation[1];
            mPLAY->mEFFECT_OBJECT[i].mTargetLocation[2] = mDATA.mAction.aTargetLocation[2];
            mPLAY->mEFFECT_OBJECT[i].mEffectBulletTime = (float)mMONSTER_INFO->mBulletInfo[1];
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mCase = 4;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mServerIndex1 = mIndex;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mUniqueNumber1 = mUniqueNumber;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mServerIndex2 = mDATA.mAction.aTargetObjectIndex;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mUniqueNumber2 = mDATA.mAction.aTargetObjectUniqueNumber;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[0] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[1] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mSenderLocation[2] = 0.0f;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue1 = 1;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue2 = 0;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue3 = 0;
            mPLAY->mEFFECT_OBJECT[i].mAttackInfo.mAttackActionValue4 = 1;
        }
    }
}

void MONSTER_OBJECT::A001( int tObjIndex, float dTime )
{
    float v4;

    v4 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v4 )
    {
        mDATA.mAction.aSort = 1;
        mDATA.mAction.aFrame = 0.0f;
    }
}

void MONSTER_OBJECT::A002( int tObjIndex, float dTime )
{
    float v4;

    v4 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v4 )
        mDATA.mAction.aFrame = mDATA.mAction.aFrame - v4;
}

void MONSTER_OBJECT::A004( int tObjIndex, float dTime )
{
    float a4;
    BOOL tCheckArrival;
    float v6;

    v6 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v6 )
        mDATA.mAction.aFrame = mDATA.mAction.aFrame - v6;
    a4 = (float)mMONSTER_INFO->mWalkSpeed;
    if ( !mGDATA->mZONE.mRANGE1.Move( mDATA.mAction.aLocation, mDATA.mAction.aTargetLocation, a4, dTime, &tCheckArrival ) )
    {
        tCheckArrival = TRUE;
    }
    if ( tCheckArrival )
    {
        mDATA.mAction.aSort = 1;
        mDATA.mAction.aFrame = 0.0f;
    }
}

void MONSTER_OBJECT::A005( int tObjIndex, float dTime )
{
    float a4;
    BOOL tCheckArrival;
    float v6;

    v6 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v6 )
        mDATA.mAction.aFrame = mDATA.mAction.aFrame - v6;
    a4 = (float)mMONSTER_INFO->mRunSpeed;
    if ( !mGDATA->mZONE.mRANGE1.Move( mDATA.mAction.aLocation, mDATA.mAction.aTargetLocation, a4, dTime, &tCheckArrival ) )
    {
        tCheckArrival = TRUE;
    }
    if ( tCheckArrival )
    {
        mDATA.mAction.aSort = 1;
        mDATA.mAction.aFrame = 0.0f;
    }
}

void MONSTER_OBJECT::A006( int tObjIndex, float dTime )
{
    float v4;

    v4 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v4 )
    {
        mDATA.mAction.aSort = 1;
        mDATA.mAction.aFrame = 0.0f;
        c02 = 0;
    }
}

void MONSTER_OBJECT::A008( int tObjIndex, float dTime )
{
    float v4;

    v4 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v4 )
    {
        mDATA.mAction.aSort = 1;
        mDATA.mAction.aFrame = 0.0f;
        c02 = 0;
    }
}

void MONSTER_OBJECT::A009( int tObjIndex, float dTime )
{
    float v4;

    v4 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v4 )
    {
        mDATA.mAction.aSort = 1;
        mDATA.mAction.aFrame = 0.0f;
    }
}

void MONSTER_OBJECT::A013( int tObjIndex, float dTime )
{
    float tPostYCoord;
    float tCoord[3] = { 0 };
    float v6;

    v6 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aSkillNumber != 1 && c23 == 1 )
    {
        mDeathSpeedFrame = mDeathSpeedFrame - dTime * 100.0f;
        if ( mDeathSpeedFrame < 0.0f )
            mDeathSpeedFrame = 0.0f;
        tCoord[0] = mDATA.mAction.aTargetLocation[0] * mDeathSpeedFrame * dTime + mDATA.mAction.aLocation[0];
        tCoord[1] = mDATA.mAction.aLocation[1];
        tCoord[2] = mDATA.mAction.aTargetLocation[2] * mDeathSpeedFrame * dTime + mDATA.mAction.aLocation[2];
        tPostYCoord = mDATA.mAction.aLocation[1] + 20.0f;
        if ( mGDATA->mZONE.mRANGE1.GetYCoord(tCoord[0], tCoord[2], &tCoord[1], 1, tPostYCoord, 0, 1) )
        {
            mDATA.mAction.aLocation[0] = tCoord[0];
            mDATA.mAction.aLocation[1] = tCoord[1];
            mDATA.mAction.aLocation[2] = tCoord[2];
        }
    }
    if ( mDATA.mAction.aFrame >= v6 )
    {
        mDATA.mAction.aFrame = v6 - 1.0f;
        if ( c23 == 1 )
        {
            c23 = 0;
            mLastDeathUpdate = mApp->hPresentElapsedSeconds;
        }
        else if ( mApp->hPresentElapsedSeconds - mLastDeathUpdate > 3.0f )
        {
            Free();
        }
    }
}

void MONSTER_OBJECT::A020( int tObjIndex, float dTime )
{
    float v4;

    v4 = (float)mGDATA->ReturnMonsterMotionFrameNum(mMONSTER_INFO->mDataSortNumber - 1, mDATA.mAction.aSort);
    mDATA.mAction.aFrame = dTime * 30.0f + mDATA.mAction.aFrame;
    if ( mDATA.mAction.aFrame >= v4 )
        mDATA.mAction.aFrame = float(v4 - 1);
}
