#include "H01_Platform.h"

#include <Core/ZlibScope.h>
ZlibScope zMONSTER;

BOOL MONSTER::CheckValidElement( int tArrayIndex )
{
    int  i;
    int  j;
    int  l;
    int  m;
    int  n;
    int ii;
    int jj;
    int kk;
    int ll;
    int  k;

    if (!mDATA[tArrayIndex].mIndex)
        return 1;
    if (mDATA[tArrayIndex].mIndex < 1 || mDATA[tArrayIndex].mIndex > 10000)
        return 0;
    if (mDATA[tArrayIndex].mIndex != tArrayIndex + 1)
        return 0;
    for (i = 0; i < 25 && mDATA[tArrayIndex].mName[i]; ++i)
        ;
    if (i == 25)
        return 0;
    for (j = 0; j < 2; ++j)
    {
        for (k = 0; k < 101 && mDATA[tArrayIndex].mChatInfo[j][k]; ++k)
            ;
        if (k == 101)
            return 0;
    }
    if (mDATA[tArrayIndex].mType < 1 || mDATA[tArrayIndex].mType > 15)
        return 0;
    if (mDATA[tArrayIndex].mSpecialType < 1 || mDATA[tArrayIndex].mSpecialType > 51)
        return 0;
    if (mDATA[tArrayIndex].mDamageType < 1 || mDATA[tArrayIndex].mDamageType > 2)
        return 0;
    if (mDATA[tArrayIndex].mDataSortNumber < 1 || mDATA[tArrayIndex].mDataSortNumber > 10000)
        return 0;
    for (l = 0; l < 3; ++l)
    {
        if (mDATA[tArrayIndex].mSize[l] < 1 || mDATA[tArrayIndex].mSize[l] > 1000)
            return 0;
    }
    if (mDATA[tArrayIndex].mSize[3] < 0 || mDATA[tArrayIndex].mSize[3] > 1000)
        return 0;
    if (mDATA[tArrayIndex].mSizeCategory < 1 || mDATA[tArrayIndex].mSizeCategory > 4)
        return 0;
    if (mDATA[tArrayIndex].mCheckCollision < 1 || mDATA[tArrayIndex].mCheckCollision > 2)
        return 0;
    for (m = 0; m < 6; ++m)
    {
        if (mDATA[tArrayIndex].mFrameInfo[m] < 1 || mDATA[tArrayIndex].mFrameInfo[m] > 10000)
            return 0;
    }
    if (mDATA[tArrayIndex].mTotalHitNum < 0 || mDATA[tArrayIndex].mTotalHitNum > 3)
        return 0;
    for (n = 0; n < 3; ++n)
    {
        if (mDATA[tArrayIndex].mHitFrame[n] < 0 || mDATA[tArrayIndex].mHitFrame[n] > 10000)
            return 0;
    }
    if (mDATA[tArrayIndex].mTotalSkillHitNum < 0 || mDATA[tArrayIndex].mTotalSkillHitNum > 3)
        return 0;
    for (ii = 0; ii < 3; ++ii)
    {
        if (mDATA[tArrayIndex].mSkillHitFrame[ii] < 0 || mDATA[tArrayIndex].mSkillHitFrame[ii] > 10000)
            return 0;
    }
    if (mDATA[tArrayIndex].mBulletInfo[0] < 1 || mDATA[tArrayIndex].mBulletInfo[0] > 10000)
        return 0;
    if (mDATA[tArrayIndex].mBulletInfo[1] < 1 || mDATA[tArrayIndex].mBulletInfo[1] > 10000)
        return 0;
    if (mDATA[tArrayIndex].mSummonTime[0] < 1 || mDATA[tArrayIndex].mSummonTime[0] > 1000000)
        return 0;
    if (mDATA[tArrayIndex].mSummonTime[1] < 1 || mDATA[tArrayIndex].mSummonTime[1] > 1000000)
        return 0;
    if (mDATA[tArrayIndex].mSummonTime[0] > mDATA[tArrayIndex].mSummonTime[1])
        return 0;
    if (mDATA[tArrayIndex].mItemLevel < 1 || mDATA[tArrayIndex].mItemLevel > 145)
        return 0;
    if (mDATA[tArrayIndex].mMartialItemLevel < 0 || mDATA[tArrayIndex].mMartialItemLevel > 12)
        return 0;
    if (mDATA[tArrayIndex].mRealLevel < 1 || mDATA[tArrayIndex].mRealLevel > 1000)
        return 0;
    if (mDATA[tArrayIndex].mMartialRealLevel < 0 || mDATA[tArrayIndex].mMartialRealLevel > 1000)
        return 0;
    if (mDATA[tArrayIndex].mGeneralExperience < 0 || mDATA[tArrayIndex].mGeneralExperience > 100000000)
        return 0;
    if (mDATA[tArrayIndex].mPatExperience < 0 || mDATA[tArrayIndex].mPatExperience > 100000000)
        return 0;
    if (mDATA[tArrayIndex].mLife < 1 || mDATA[tArrayIndex].mLife > 2000000000)
        return 0;
    if (mDATA[tArrayIndex].mAttackType < 1 || mDATA[tArrayIndex].mAttackType > 6)
        return 0;
    if (mDATA[tArrayIndex].mRadiusInfo[0] < 0 || mDATA[tArrayIndex].mRadiusInfo[0] > 10000)
        return 0;
    if (mDATA[tArrayIndex].mRadiusInfo[1] < 0 || mDATA[tArrayIndex].mRadiusInfo[1] > 10000)
        return 0;
    if (mDATA[tArrayIndex].mRadiusInfo[0] > mDATA[tArrayIndex].mRadiusInfo[1])
        return 0;
    if (mDATA[tArrayIndex].mWalkSpeed < 0 || mDATA[tArrayIndex].mWalkSpeed > 1000)
        return 0;
    if (mDATA[tArrayIndex].mRunSpeed < 0 || mDATA[tArrayIndex].mRunSpeed > 1000)
        return 0;
    if (mDATA[tArrayIndex].mDeathSpeed < 0 || mDATA[tArrayIndex].mDeathSpeed > 1000)
        return 0;
    if (mDATA[tArrayIndex].mAttackPower < 0 || mDATA[tArrayIndex].mAttackPower > 300000)
        return 0;
    if (mDATA[tArrayIndex].mDefensePower < 0 || mDATA[tArrayIndex].mDefensePower > 100000)
        return 0;
    if (mDATA[tArrayIndex].mAttackSuccess < 0 || mDATA[tArrayIndex].mAttackSuccess > 100000)
        return 0;
    if (mDATA[tArrayIndex].mAttackBlock < 0 || mDATA[tArrayIndex].mAttackBlock > 100000)
        return 0;
    if (mDATA[tArrayIndex].mElementAttackPower < 0 || mDATA[tArrayIndex].mElementAttackPower > 100000)
        return 0;
    if (mDATA[tArrayIndex].mElementDefensePower < 0 || mDATA[tArrayIndex].mElementDefensePower > 100000)
        return 0;
    if (mDATA[tArrayIndex].mCritical < 0 || mDATA[tArrayIndex].mCritical > 100)
        return 0;
    if (mDATA[tArrayIndex].mFollowInfo[0] < 0 || mDATA[tArrayIndex].mFollowInfo[0] > 100)
        return 0;
    if (mDATA[tArrayIndex].mFollowInfo[1] < 0 || mDATA[tArrayIndex].mFollowInfo[1] > 100)
        return 0;
    if (mDATA[tArrayIndex].mFollowInfo[0] > mDATA[tArrayIndex].mFollowInfo[1])
        return 0;
    //
    //if (mDATA[tArrayIndex].mValue432 < 0)
    //    return 0;
    //if (mDATA[tArrayIndex].mValue432 / 100 != 2 && mDATA[tArrayIndex].mValue432 / 100 != 3 && mDATA[tArrayIndex].mValue432 / 100 != 4 && mDATA[tArrayIndex].mValue432 / 100 != 5 && mDATA[tArrayIndex].mValue432)
    //    return 0;
    //if (mDATA[tArrayIndex].mValue432 / 100 > 15)
    //    return 0;
    //
    if (mDATA[tArrayIndex].mDropMoneyInfo[0] < 0 || mDATA[tArrayIndex].mDropMoneyInfo[0] > 1000000)
        return 0;
    if (mDATA[tArrayIndex].mDropMoneyInfo[1] < 0 || mDATA[tArrayIndex].mDropMoneyInfo[1] > 100000000)
        return 0;
    if (mDATA[tArrayIndex].mDropMoneyInfo[2] < 0 || mDATA[tArrayIndex].mDropMoneyInfo[2] > 100000000)
        return 0;
    if (mDATA[tArrayIndex].mDropMoneyInfo[1] > mDATA[tArrayIndex].mDropMoneyInfo[2])
        return 0;
    for (jj = 0; jj < 5; ++jj)
    {
        if (mDATA[tArrayIndex].mDropPotionInfo[jj][0] < 0 || mDATA[tArrayIndex].mDropPotionInfo[jj][0] > 1000000)
            return 0;
        if (mDATA[tArrayIndex].mDropPotionInfo[jj][1] < 0 || mDATA[tArrayIndex].mDropPotionInfo[jj][1] > 99999)
            return 0;
    }
    for (kk = 0; kk < 12; ++kk)
    {
        if (mDATA[tArrayIndex].mDropItemInfo[kk] < 0 || mDATA[tArrayIndex].mDropItemInfo[kk] > 1000000)
            return 0;
    }
    if (mDATA[tArrayIndex].mDropQuestItemInfo[0] < 0 || mDATA[tArrayIndex].mDropQuestItemInfo[0] > 1000000)
        return 0;
    if (mDATA[tArrayIndex].mDropQuestItemInfo[1] < 0 || mDATA[tArrayIndex].mDropQuestItemInfo[1] > 99999)
        return 0;
    for (ll = 0; ll < 50; ++ll)
    {
        if (mDATA[tArrayIndex].mDropExtraItemInfo[ll][0] < 0 || mDATA[tArrayIndex].mDropExtraItemInfo[ll][0] > 1000000)
            return 0;
        if (mDATA[tArrayIndex].mDropExtraItemInfo[ll][1] < 0 || mDATA[tArrayIndex].mDropExtraItemInfo[ll][1] > 99999)
            return 0;
    }
    return 1;
}

BOOL MONSTER::Init( void )
{
    BOOL result = FALSE;
    int tArrayIndex;

    char* img = ImgHelper(5, 4);

    if (!zMONSTER.Unpack005(img, &mDataNum, 10000, 0xC71, 64, &mDATA))
        goto RET;

    for (tArrayIndex = 0; tArrayIndex < mDataNum; tArrayIndex++)
    {
        if (!CheckValidElement(tArrayIndex))
            goto RET;
    }

    result = TRUE;

RET:


    free(img);

    return result;
}

void MONSTER::Free( void )
{
    mDataNum = 0;
    //GlobalFree(mDATA);
    zMONSTER.Free();
}

MONSTER_INFO* MONSTER::Search(int mIndex)
{
    if (mIndex < 1 || mIndex > mDataNum)
        return 0;
    if (mDATA[mIndex - 1].mIndex)
        return &mDATA[mIndex - 1];
    return 0;
}
